#include "lifted_sample.h"
#include "psp_cpu.h"

#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>

static int g_stub_calls = 0;
static uint32_t g_last_stub = 0;

static void test_stub_handler(psp::PspCpuContext& ctx, uint32_t stub_addr) {
    ++g_stub_calls;
    g_last_stub = stub_addr;
    ctx.r[2] = 0; // $v0 = SCE_OK
}

// Minimal stub definitions for external callees referenced by lifted_sample.cpp
namespace psp_recomp {
void sub_0x006bf0(psp::PspCpuContext&) {}
void sub_0x006c68(psp::PspCpuContext&) {}
void sub_0x006cb0(psp::PspCpuContext&) {}
void sub_0x006d4c(psp::PspCpuContext&) {}
void sub_0x006df4(psp::PspCpuContext&) {}
void sub_0x006f4c(psp::PspCpuContext&) {}
void sub_0x007014(psp::PspCpuContext&) {}
void sub_0x0572d4(psp::PspCpuContext&) {}
void sub_0x06641c(psp::PspCpuContext&) {}
void sub_0x066468(psp::PspCpuContext& ctx) { ctx.r[2] = 0x00036000u; }
void sub_0x06b414(psp::PspCpuContext&) {}
void sub_0x06b640(psp::PspCpuContext&) {}
void sub_0x06b6ac(psp::PspCpuContext&) {}
void sub_0x06b780(psp::PspCpuContext&) {}
void sub_0x06b788(psp::PspCpuContext&) {}
void sub_0x06c630(psp::PspCpuContext&) {}
void Engine_UMDCheckState(psp::PspCpuContext&) {}
void PSPFile_Open(psp::PspCpuContext&) {}
void PSPFile_Close(psp::PspCpuContext&) {}
void sub_0x070ff0(psp::PspCpuContext&) {}
void Debug_TakeScreenshotTGA(psp::PspCpuContext&) {}
void sub_0x07f7e0(psp::PspCpuContext&) {}
void sub_0x0800c4(psp::PspCpuContext&) {}
void sub_0x080994(psp::PspCpuContext&) {}
void sub_0x08d4d0(psp::PspCpuContext&) {}
void sub_0x08d86c(psp::PspCpuContext&) {}
void sub_0x08ddcc(psp::PspCpuContext&) {}
void sub_0x08de44(psp::PspCpuContext&) {}
void sub_0x08dea4(psp::PspCpuContext&) {}
void sub_0x08e1f0(psp::PspCpuContext&) {}
void sub_0x09232c(psp::PspCpuContext&) {}
void sub_0x0923a0(psp::PspCpuContext&) {}
void sub_0x0923d4(psp::PspCpuContext&) {}
void sub_0x0c9fe4(psp::PspCpuContext&) {}
void sub_0x0ca0ec(psp::PspCpuContext&) {}
void sub_0x0cb174(psp::PspCpuContext&) {}
void sub_0x0cc674(psp::PspCpuContext&) {}
} // namespace psp_recomp

int main() {
    std::vector<uint8_t> ram(4 * 1024 * 1024, 0);

    psp::PspCpuContext ctx;
    ctx.mem = ram.data();
    ctx.mem_base = 0;
    ctx.mem_size = static_cast<uint32_t>(ram.size());
    ctx.stub_handler = &test_stub_handler;
    ctx.r[29] = 0x00100000u; // $sp

    // 1. Test runtime memory + Allegrex helpers
    psp::mem_w32(ctx, 0x1000u, 0x12345678u);
    assert(psp::mem_r32(ctx, 0x1000u) == 0x12345678u);
    assert(psp::clz32(0x00010000u) == 15u);
    assert(psp::rotr32(0x00000001u, 1u) == 0x80000000u);
    assert(psp::bit_extract(0xABCD1234u, 8u, 8u) == 0x12u);
    assert(psp::bit_insert(0x00000000u, 0x5Au, 4u, 8u) == 0x000005A0u);

    // 2. Test lifted Engine_GetConfigParam(cfg_struct, key_ptr, default_val)
    //    When *(uint16_t*)(cfg_struct + 2052) == 0, it returns default_val ($a2) in $v0.
    const uint32_t cfg_addr = 0x00020000u;
    psp::mem_w16(ctx, cfg_addr + 2052u, 0u);
    ctx.r[4] = cfg_addr;     // $a0
    ctx.r[5] = 0x00021000u;  // $a1
    ctx.r[6] = 0xCAFEBABEu;  // $a2 (default_val)
    const uint32_t sp_before = ctx.r[29];

    psp_recomp::Engine_GetConfigParam(ctx);

    assert(ctx.r[2] == 0xCAFEBABEu);
    assert(ctx.r[29] == sp_before);

    // 3. Test lifted Anim_SetSpeed($a0=obj, $a1=params) with float register f[20]
    const uint32_t g_engine_ptr = 0x00090000u + 2232u;
    const uint32_t sub_obj_ptr = 0x00030000u;
    const uint32_t anim_obj_ptr = 0x00032000u;
    const uint32_t params_ptr = 0x00033000u;
    psp::mem_w32(ctx, g_engine_ptr + 136u, sub_obj_ptr);
    psp::mem_w8(ctx, sub_obj_ptr + 2152u, 0u); // flag == 0 -> skips check
    psp::mem_w32(ctx, anim_obj_ptr + 456u, 0x00034000u);
    psp::mem_w32(ctx, anim_obj_ptr + 660u, 0x00035000u);
    psp::mem_w32(ctx, params_ptr + 0u, 42u);
    psp::mem_wf32(ctx, params_ptr + 4u, 2.5f);
    ctx.r[4] = anim_obj_ptr;
    ctx.r[5] = params_ptr;
    psp_recomp::Anim_SetSpeed(ctx);
    assert(psp::mem_rf32(ctx, 0x00036000u + 36u) == 2.5f);
    assert(ctx.r[29] == sp_before);

    std::cout << "[PASS] psp_cpu.h + lifted_sample.cpp (Engine_GetConfigParam returned 0x"
              << std::hex << ctx.r[2] << ", Anim_SetSpeed OK)\n";
    return 0;
}
