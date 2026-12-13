#pragma once

#include "psp_cpu.h"
#include <cstdint>
#include <filesystem>
#include <random>
#include <string>
#include <unordered_map>
#include <vector>

namespace psp {

struct MemBlock {
    uint32_t addr = 0;
    uint32_t size = 0;
    bool freed = false;
};

struct ThreadInfo {
    uint32_t entry = 0;
    uint32_t init_priority = 0;
    uint32_t stack_size = 0;
    uint32_t attr = 0;
    uint32_t arglen = 0;
    uint32_t argp = 0;
    std::string name;
};

struct PspHleState {
    // 64 MB main RAM (0x00000000..0x03FFFFFF) + 2 MB EDRAM (0x04000000..0x041FFFFF)
    static constexpr uint32_t kRamSize = 66u * 1024u * 1024u;
    static constexpr uint32_t kEdramBase = 0x04000000u;
    static constexpr uint32_t kEdramSize = 0x00200000u;
    static constexpr uint32_t kHeapStart = 0x00400000u;
    static constexpr uint32_t kHeapEnd   = 0x03E00000u;
    static constexpr uint32_t kStackTop  = 0x03FF0000u;

    std::vector<uint8_t> ram;
    uint32_t entry_point = 0;
    uint32_t heap_cursor = kHeapStart;
    uint32_t next_uid = 1;
    uint32_t vblank_count = 0;
    uint32_t max_vblanks = 0;
    uint64_t stub_call_count = 0;
    uint64_t max_stub_calls = 0;
    uint64_t indirect_call_count = 0;
    uint64_t unhandled_insn_count = 0;
    bool exit_requested = false;
    bool trace_stubs = false;

    std::filesystem::path game_root = "game_files";
    std::unordered_map<uint32_t, MemBlock> mem_blocks;
    std::unordered_map<uint32_t, ThreadInfo> threads;
    std::vector<uint32_t> pending_threads;
    std::unordered_map<uint32_t, int32_t> semas;
    std::unordered_map<int32_t, std::FILE*> files;
    int32_t next_fd = 3;
    std::mt19937 rng{0x12345678u};
};

// Initializes PspHleState RAM, loads SHF_ALLOC sections from EBOOT.ELF, and wires ctx handlers.
bool init_hle_from_elf(PspCpuContext& ctx, PspHleState& hle, const std::filesystem::path& elf_path);

// Dispatch handlers (wired automatically by init_hle_from_elf)
void hle_stub_handler(PspCpuContext& ctx, uint32_t stub_addr);
void hle_indirect_call_handler(PspCpuContext& ctx, uint32_t target_addr);
void hle_unhandled_insn_handler(PspCpuContext& ctx, uint32_t pc, uint32_t word);

} // namespace psp
