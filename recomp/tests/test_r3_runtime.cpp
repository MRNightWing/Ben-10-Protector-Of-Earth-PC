#include "psp_cpu.h"
#include "psp_hle.h"
#include "recomp_functions.h"

#include <cassert>
#include <cstdint>
#include <iostream>

int main() {
    psp::PspCpuContext ctx;
    psp::PspHleState hle;

    const bool loaded = psp::init_hle_from_elf(ctx, hle, "game_files/EBOOT.ELF");
    assert(loaded);
    assert(hle.entry_point == 0x0953c8u);

    // 1. Verify dispatch tables
    size_t fn_count = 0;
    const auto* fn_table = psp_recomp::get_function_table(fn_count);
    assert(fn_table != nullptr && fn_count == 3781);

    size_t stub_count = 0;
    const auto* stub_table = psp_recomp::get_stub_table(stub_count);
    assert(stub_table != nullptr && stub_count == 196);

    auto entry_fn = psp_recomp::lookup_function(hle.entry_point);
    assert(entry_fn != nullptr);

    // 2. Verify ELF sections were loaded into guest RAM (check first word of .text != 0)
    assert(psp::mem_r32(ctx, 0x00000000u) != 0u);

    // 3. Test SysMemUserForUser HLE stubs via stub_handler
    // Find sceKernelAllocPartitionMemory & sceKernelGetBlockHeadAddr in stub table
    uint32_t alloc_stub = 0, head_stub = 0, edram_stub = 0;
    for (size_t i = 0; i < stub_count; ++i) {
        if (std::string_view(stub_table[i].name) == "sceKernelAllocPartitionMemory") {
            alloc_stub = stub_table[i].addr;
        } else if (std::string_view(stub_table[i].name) == "sceKernelGetBlockHeadAddr") {
            head_stub = stub_table[i].addr;
        } else if (std::string_view(stub_table[i].name) == "sceGeEdramGetAddr") {
            edram_stub = stub_table[i].addr;
        }
    }
    assert(alloc_stub != 0 && head_stub != 0 && edram_stub != 0);

    ctx.r[7] = 4096u; // $a3 = size
    psp::call_stub(ctx, alloc_stub);
    uint32_t uid = ctx.r[2];
    assert(uid >= 1u);

    ctx.r[4] = uid;
    psp::call_stub(ctx, head_stub);
    uint32_t block_addr = ctx.r[2];
    assert(block_addr >= psp::PspHleState::kHeapStart && block_addr < psp::PspHleState::kHeapEnd);
    psp::mem_w32(ctx, block_addr, 0xDEADBEEFu);
    assert(psp::mem_r32(ctx, block_addr) == 0xDEADBEEFu);

    psp::call_stub(ctx, edram_stub);
    assert(ctx.r[2] == psp::PspHleState::kEdramBase);

    // 4. Test indirect call dispatch to Engine_GetConfigParam
    // Engine_GetConfigParam(cfg_ptr, key_ptr, default_val)
    psp::mem_w16(ctx, block_addr + 2052u, 0u);
    ctx.r[4] = block_addr;
    ctx.r[5] = block_addr + 256u;
    ctx.r[6] = 0x13572468u;
    uint32_t cfg_param_addr = 0;
    for (size_t i = 0; i < fn_count; ++i) {
        if (std::string_view(fn_table[i].name) == "Engine_GetConfigParam") {
            cfg_param_addr = fn_table[i].addr;
            break;
        }
    }
    assert(cfg_param_addr != 0);
    assert(psp_recomp::lookup_function(cfg_param_addr) == &psp_recomp::Engine_GetConfigParam);
    psp::call_indirect(ctx, cfg_param_addr);
    assert(ctx.r[2] == 0x13572468u);

    std::cout << "[PASS] Faz R3 full-image runtime: " << fn_count << " functions, "
              << stub_count << " stubs, ELF entry=0x" << std::hex << hle.entry_point
              << ", heap_block=0x" << block_addr << ", indirect_calls=" << std::dec
              << hle.indirect_call_count << ", stub_calls=" << hle.stub_call_count << "\n";
    return 0;
}
