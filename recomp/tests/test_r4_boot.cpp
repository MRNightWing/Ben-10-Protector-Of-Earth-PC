#include "psp_hle.h"
#include "recomp_functions.h"

#include <cstdio>
#include <exception>
#include <filesystem>

int main() {
    psp::PspCpuContext ctx{};
    psp::PspHleState hle{};
    hle.trace_stubs = true;
    hle.max_vblanks = 5;
    hle.max_stub_calls = 500;

    const std::filesystem::path elf_path = "game_files/EBOOT.ELF";
    if (!psp::init_hle_from_elf(ctx, hle, elf_path)) {
        std::printf("[FAIL] init_hle_from_elf failed\n");
        return 1;
    }

    auto entry_fn = psp_recomp::lookup_function(hle.entry_point);
    if (!entry_fn) {
        std::printf("[FAIL] Entry function 0x%08x not found\n", hle.entry_point);
        return 1;
    }

    // Standard PSP module_start(SceSize args, void *argp)
    ctx.r[4] = 0; // $a0 = args
    ctx.r[5] = 0; // $a1 = argp

    std::printf("[BOOT] Starting ELF entry 0x%08x...\n", hle.entry_point);
    try {
        entry_fn(ctx);
        std::printf("[BOOT] Entry returned $v0=0x%08x\n", ctx.r[2]);

        if (!hle.pending_threads.empty()) {
            uint32_t thid = hle.pending_threads.front();
            hle.pending_threads.erase(hle.pending_threads.begin());
            const auto& t = hle.threads.at(thid);
            auto thread_fn = psp_recomp::lookup_function(t.entry);
            uint32_t resolved_entry = t.entry;
            if (!thread_fn && t.entry == 0x0009549cu) {
                // 0x09549c is `lui $v1, 0` immediately preceding sub_0x0954a0 prologue
                ctx.r[3] = 0;
                resolved_entry = 0x000954a0u;
                thread_fn = psp_recomp::lookup_function(resolved_entry);
            }
            if (!thread_fn) {
                std::printf("[FAIL] Thread '%s' entry 0x%08x not found\n", t.name.c_str(), t.entry);
                return 1;
            }
            ctx.r[4] = t.arglen;
            ctx.r[5] = t.argp;
            ctx.r[29] = psp::PspHleState::kStackTop - 0x1000u;
            ctx.r[31] = 0xFFFFFFFFu;
            std::printf("[BOOT] Launching thread '%s' at 0x%08x (resolved 0x%08x)...\n",
                        t.name.c_str(), t.entry, resolved_entry);
            thread_fn(ctx);
            std::printf("[BOOT] Thread '%s' returned $v0=0x%08x\n", t.name.c_str(), ctx.r[2]);
        }
    } catch (const std::exception& ex) {
        std::printf("[BOOT] Stopped cleanly: %s\n", ex.what());
    }

    std::printf(
        "[SUMMARY] vblanks=%u stub_calls=%llu indirect_calls=%llu unhandled_insns=%llu exit_requested=%d pending_threads=%zu\n",
        hle.vblank_count,
        static_cast<unsigned long long>(hle.stub_call_count),
        static_cast<unsigned long long>(hle.indirect_call_count),
        static_cast<unsigned long long>(hle.unhandled_insn_count),
        hle.exit_requested ? 1 : 0,
        hle.pending_threads.size());

    return 0;
}
