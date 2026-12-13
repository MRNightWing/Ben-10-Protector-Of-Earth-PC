#include "psp_hle.h"
#include "recomp_functions.h"

#include <algorithm>
#include <chrono>
#include <cstring>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <unordered_set>

namespace psp {

namespace {

thread_local PspHleState* g_active_hle = nullptr;

struct Elf32_Ehdr {
    uint8_t e_ident[16];
    uint16_t e_type;
    uint16_t e_machine;
    uint32_t e_version;
    uint32_t e_entry;
    uint32_t e_phoff;
    uint32_t e_shoff;
    uint32_t e_flags;
    uint16_t e_ehsize;
    uint16_t e_phentsize;
    uint16_t e_phnum;
    uint16_t e_shentsize;
    uint16_t e_shnum;
    uint16_t e_shstrndx;
};

struct Elf32_Shdr {
    uint32_t sh_name;
    uint32_t sh_type;
    uint32_t sh_flags;
    uint32_t sh_addr;
    uint32_t sh_offset;
    uint32_t sh_size;
    uint32_t sh_link;
    uint32_t sh_info;
    uint32_t sh_addralign;
    uint32_t sh_entsize;
};

constexpr uint32_t SHT_NOBITS = 8;
constexpr uint32_t SHF_ALLOC = 0x2;

std::string read_guest_cstr(const PspCpuContext& ctx, uint32_t addr, size_t max_len = 256) {
    if (addr == 0) return {};
    std::string s;
    for (size_t i = 0; i < max_len; ++i) {
        uint8_t ch = mem_r8(ctx, addr + static_cast<uint32_t>(i));
        if (ch == 0) break;
        s.push_back(static_cast<char>(ch));
    }
    return s;
}

uint32_t align_up(uint32_t v, uint32_t align) {
    return (v + align - 1u) & ~(align - 1u);
}

std::filesystem::path resolve_psp_path(const PspHleState& hle, const std::string& psp_path) {
    std::string rel = psp_path;
    const char* prefixes[] = { "disc0:/", "umd0:/", "ms0:/", "host0:/" };
    for (const char* p : prefixes) {
        size_t len = std::strlen(p);
        if (rel.rfind(p, 0) == 0) {
            rel = rel.substr(len);
            break;
        }
    }
    while (!rel.empty() && (rel.front() == '/' || rel.front() == '\\')) {
        rel.erase(rel.begin());
    }
    return hle.game_root / std::filesystem::path(rel);
}

} // namespace

bool init_hle_from_elf(PspCpuContext& ctx, PspHleState& hle, const std::filesystem::path& elf_path) {
    std::ifstream ifs(elf_path, std::ios::binary);
    if (!ifs) {
        std::cerr << "[HLE] Failed to open ELF: " << elf_path << "\n";
        return false;
    }
    std::vector<uint8_t> elf((std::istreambuf_iterator<char>(ifs)), std::istreambuf_iterator<char>());
    if (elf.size() < sizeof(Elf32_Ehdr)) {
        std::cerr << "[HLE] ELF too small\n";
        return false;
    }

    Elf32_Ehdr ehdr{};
    std::memcpy(&ehdr, elf.data(), sizeof(ehdr));
    if (ehdr.e_ident[0] != 0x7F || ehdr.e_ident[1] != 'E' || ehdr.e_ident[2] != 'L' || ehdr.e_ident[3] != 'F') {
        std::cerr << "[HLE] Invalid ELF magic\n";
        return false;
    }

    hle.ram.assign(PspHleState::kRamSize, 0u);
    hle.entry_point = ehdr.e_entry;
    hle.heap_cursor = PspHleState::kHeapStart;
    hle.next_uid = 1;
    hle.vblank_count = 0;
    hle.stub_call_count = 0;
    hle.indirect_call_count = 0;
    hle.unhandled_insn_count = 0;
    hle.exit_requested = false;
    hle.mem_blocks.clear();
    hle.threads.clear();
    hle.semas.clear();

    for (uint16_t i = 0; i < ehdr.e_shnum; ++i) {
        size_t off = static_cast<size_t>(ehdr.e_shoff) + static_cast<size_t>(i) * ehdr.e_shentsize;
        if (off + sizeof(Elf32_Shdr) > elf.size()) break;
        Elf32_Shdr sh{};
        std::memcpy(&sh, elf.data() + off, sizeof(sh));
        if ((sh.sh_flags & SHF_ALLOC) == 0 || sh.sh_size == 0) continue;
        if (static_cast<uint64_t>(sh.sh_addr) + sh.sh_size > hle.ram.size()) continue;

        if (sh.sh_type == SHT_NOBITS) {
            std::memset(hle.ram.data() + sh.sh_addr, 0, sh.sh_size);
        } else if (static_cast<uint64_t>(sh.sh_offset) + sh.sh_size <= elf.size()) {
            std::memcpy(hle.ram.data() + sh.sh_addr, elf.data() + sh.sh_offset, sh.sh_size);
        }
    }

    std::memset(&ctx, 0, sizeof(ctx));
    ctx.mem = hle.ram.data();
    ctx.mem_base = 0;
    ctx.mem_size = static_cast<uint32_t>(hle.ram.size());
    ctx.pc = ehdr.e_entry;
    ctx.r[29] = PspHleState::kStackTop;
    ctx.r[31] = 0xFFFFFFFFu;
    ctx.stub_handler = &hle_stub_handler;
    ctx.indirect_call_handler = &hle_indirect_call_handler;
    ctx.unhandled_insn_handler = &hle_unhandled_insn_handler;

    g_active_hle = &hle;
    return true;
}

void hle_stub_handler(PspCpuContext& ctx, uint32_t stub_addr) {
    PspHleState* hle = g_active_hle;
    if (!hle) {
        ctx.r[2] = 0;
        return;
    }
    ++hle->stub_call_count;
    if (hle->max_stub_calls > 0 && hle->stub_call_count > hle->max_stub_calls) {
        throw std::runtime_error("max_stub_calls reached");
    }

    const psp_recomp::StubEntry* stub = psp_recomp::lookup_stub(stub_addr);
    if (!stub) {
        ctx.r[2] = 0;
        return;
    }

    const std::string_view lib(stub->lib);
    const std::string_view name(stub->name);

    if (hle->trace_stubs) {
        std::cout << "[STUB] " << lib << "::" << name << " (0x" << std::hex << stub_addr << ")\n" << std::dec;
    }

    // --- SysMemUserForUser ---
    if (lib == "SysMemUserForUser") {
        if (name == "sceKernelAllocPartitionMemory") {
            uint32_t size = ctx.r[7]; // $a3
            uint32_t aligned = align_up(std::max<uint32_t>(size, 64u), 64u);
            if (hle->heap_cursor + aligned > PspHleState::kHeapEnd) {
                ctx.r[2] = 0x800200D9u; // SCE_KERNEL_ERROR_NO_MEMORY
                return;
            }
            uint32_t uid = hle->next_uid++;
            hle->mem_blocks[uid] = MemBlock{ hle->heap_cursor, aligned, false };
            hle->heap_cursor += aligned;
            ctx.r[2] = uid;
            return;
        }
        if (name == "sceKernelGetBlockHeadAddr") {
            auto it = hle->mem_blocks.find(ctx.r[4]);
            ctx.r[2] = (it != hle->mem_blocks.end() && !it->second.freed) ? it->second.addr : 0u;
            return;
        }
        if (name == "sceKernelFreePartitionMemory") {
            auto it = hle->mem_blocks.find(ctx.r[4]);
            if (it != hle->mem_blocks.end()) it->second.freed = true;
            ctx.r[2] = 0;
            return;
        }
        if (name == "sceKernelMaxFreeMemSize" || name == "sceKernelTotalFreeMemSize") {
            ctx.r[2] = PspHleState::kHeapEnd - hle->heap_cursor;
            return;
        }
        if (name == "nid_SysMemUserForUser_0x7591c7db" || name == "nid_SysMemUserForUser_0xf77d77cb") {
            // sceKernelSetCompiledSdkVersion / sceKernelSetCompilerVersion
            ctx.r[2] = 0;
            return;
        }
    }

    // --- ThreadManForUser ---
    if (lib == "ThreadManForUser") {
        if (name == "sceKernelCreateThread") {
            uint32_t uid = hle->next_uid++;
            ThreadInfo t;
            t.name = read_guest_cstr(ctx, ctx.r[4]);
            t.entry = ctx.r[5];
            t.init_priority = ctx.r[6];
            t.stack_size = ctx.r[7];
            hle->threads[uid] = std::move(t);
            ctx.r[2] = uid;
            return;
        }
        if (name == "sceKernelStartThread") {
            uint32_t thid = ctx.r[4];
            auto it = hle->threads.find(thid);
            if (it != hle->threads.end()) {
                it->second.arglen = ctx.r[5];
                it->second.argp = ctx.r[6];
                hle->pending_threads.push_back(thid);
                if (hle->trace_stubs) {
                    std::cout << "[HLE] Queued thread uid=" << thid
                              << " name='" << it->second.name
                              << "' entry=0x" << std::hex << it->second.entry
                              << " stack=0x" << it->second.stack_size << std::dec << "\n";
                }
            }
            ctx.r[2] = 0;
            return;
        }
        if (name == "sceKernelExitThread" || name == "sceKernelExitDeleteThread") {
            hle->exit_requested = true;
            ctx.r[2] = 0;
            return;
        }
        if (name == "sceKernelCreateSema") {
            uint32_t uid = hle->next_uid++;
            hle->semas[uid] = static_cast<int32_t>(ctx.r[6]); // initVal
            ctx.r[2] = uid;
            return;
        }
        if (name == "sceKernelSignalSema") {
            auto it = hle->semas.find(ctx.r[4]);
            if (it != hle->semas.end()) it->second += static_cast<int32_t>(ctx.r[5]);
            ctx.r[2] = 0;
            return;
        }
        if (name == "sceKernelWaitSema" || name == "sceKernelWaitSemaCB" || name == "sceKernelPollSema") {
            auto it = hle->semas.find(ctx.r[4]);
            if (it != hle->semas.end()) it->second -= static_cast<int32_t>(ctx.r[5]);
            ctx.r[2] = 0;
            return;
        }
        if (name == "sceKernelCreateCallback") {
            ctx.r[2] = hle->next_uid++;
            return;
        }
        if (name == "sceKernelGetSystemTimeLow") {
            auto now = std::chrono::steady_clock::now().time_since_epoch();
            uint64_t us = static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::microseconds>(now).count());
            ctx.r[2] = static_cast<uint32_t>(us & 0xFFFFFFFFu);
            return;
        }
        if (name == "sceKernelGetSystemTimeWide") {
            auto now = std::chrono::steady_clock::now().time_since_epoch();
            uint64_t us = static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::microseconds>(now).count());
            ctx.r[2] = static_cast<uint32_t>(us & 0xFFFFFFFFu);
            ctx.r[3] = static_cast<uint32_t>((us >> 32) & 0xFFFFFFFFu);
            return;
        }
    }

    // --- LoadExecForUser ---
    if (lib == "LoadExecForUser") {
        if (name == "sceKernelExitGame") {
            hle->exit_requested = true;
            ctx.r[2] = 0;
            return;
        }
    }

    // --- sceDisplay ---
    if (lib == "sceDisplay") {
        if (name == "sceDisplayWaitVblankStart" || name == "sceDisplayWaitVblankStartCB") {
            ++hle->vblank_count;
            if (hle->max_vblanks > 0 && hle->vblank_count >= hle->max_vblanks) {
                throw std::runtime_error("max_vblanks reached");
            }
            ctx.r[2] = 0;
            return;
        }
        if (name == "sceDisplayGetVcount") {
            ctx.r[2] = hle->vblank_count;
            return;
        }
    }

    // --- sceCtrl ---
    if (lib == "sceCtrl") {
        if (name == "sceCtrlReadBufferPositive" || name == "sceCtrlPeekBufferPositive") {
            uint32_t buf = ctx.r[4];
            uint32_t count = ctx.r[5];
            for (uint32_t i = 0; i < count; ++i) {
                uint32_t base = buf + i * 16u;
                mem_w32(ctx, base + 0u, hle->vblank_count * 16667u); // TimeStamp
                mem_w32(ctx, base + 4u, 0u);                          // Buttons
                mem_w8(ctx, base + 8u, 128u);                         // Lx
                mem_w8(ctx, base + 9u, 128u);                         // Ly
            }
            ctx.r[2] = count;
            return;
        }
    }

    // --- sceGe_user ---
    if (lib == "sceGe_user") {
        if (name == "sceGeEdramGetAddr") {
            ctx.r[2] = PspHleState::kEdramBase;
            return;
        }
        if (name == "sceGeEdramGetSize") {
            ctx.r[2] = PspHleState::kEdramSize;
            return;
        }
    }

    // --- IoFileMgrForUser ---
    if (lib == "IoFileMgrForUser") {
        if (name == "sceIoOpen") {
            std::string psp_path = read_guest_cstr(ctx, ctx.r[4]);
            auto host_path = resolve_psp_path(*hle, psp_path);
            std::FILE* fp = std::fopen(host_path.string().c_str(), "rb");
            if (!fp) {
                ctx.r[2] = 0x80010002u; // ENOENT
                return;
            }
            int32_t fd = hle->next_fd++;
            hle->files[fd] = fp;
            ctx.r[2] = static_cast<uint32_t>(fd);
            return;
        }
        if (name == "sceIoClose") {
            int32_t fd = static_cast<int32_t>(ctx.r[4]);
            auto it = hle->files.find(fd);
            if (it != hle->files.end()) {
                std::fclose(it->second);
                hle->files.erase(it);
                ctx.r[2] = 0;
            } else {
                ctx.r[2] = 0x80010009u;
            }
            return;
        }
        if (name == "sceIoRead") {
            int32_t fd = static_cast<int32_t>(ctx.r[4]);
            uint32_t dst = ctx.r[5];
            uint32_t size = ctx.r[6];
            auto it = hle->files.find(fd);
            if (it == hle->files.end()) {
                ctx.r[2] = 0x80010009u;
                return;
            }
            uint32_t off = ctx.translate(dst, size);
            size_t n = std::fread(ctx.mem + off, 1, size, it->second);
            ctx.r[2] = static_cast<uint32_t>(n);
            return;
        }
        if (name == "sceIoLseek" || name == "sceIoLseek32") {
            int32_t fd = static_cast<int32_t>(ctx.r[4]);
            int32_t offset = static_cast<int32_t>(ctx.r[5]);
            int32_t whence = static_cast<int32_t>(ctx.r[6]);
            auto it = hle->files.find(fd);
            if (it == hle->files.end()) {
                ctx.r[2] = 0x80010009u;
                return;
            }
            std::fseek(it->second, offset, whence);
            ctx.r[2] = static_cast<uint32_t>(std::ftell(it->second));
            return;
        }
    }

    // --- UtilsForUser ---
    if (lib == "UtilsForUser") {
        if (name == "sceKernelUtilsMt19937Init") {
            hle->rng.seed(ctx.r[5]);
            ctx.r[2] = 0;
            return;
        }
        if (name == "sceKernelUtilsMt19937UInt") {
            ctx.r[2] = hle->rng();
            return;
        }
    }

    // Default: SCE_OK (0)
    ctx.r[2] = 0;
}

void hle_indirect_call_handler(PspCpuContext& ctx, uint32_t target_addr) {
    if (g_active_hle) {
        ++g_active_hle->indirect_call_count;
    }
    if (auto fn = psp_recomp::lookup_function(target_addr)) {
        fn(ctx);
        return;
    }
    if (psp_recomp::lookup_stub(target_addr)) {
        hle_stub_handler(ctx, target_addr);
        return;
    }
    static uint32_t unresolved_count = 0;
    ++unresolved_count;
    if (unresolved_count <= 20) {
        std::cerr << "[HLE] Unresolved indirect call to 0x" << std::hex << target_addr
                  << " (from ra=0x" << ctx.r[31] << ")" << std::dec << "\n";
    }
    if (unresolved_count >= 25) {
        throw std::runtime_error("too many unresolved indirect calls");
    }
}

void hle_unhandled_insn_handler(PspCpuContext& ctx, uint32_t pc, uint32_t word) {
    (void)ctx;
    if (g_active_hle) {
        ++g_active_hle->unhandled_insn_count;
    }
    static std::unordered_set<uint32_t> seen;
    if (seen.insert(pc).second && seen.size() <= 16) {
        std::cerr << "[HLE] Unhandled insn at 0x" << std::hex << pc << ": 0x" << word << std::dec << "\n";
    }
}

} // namespace psp
