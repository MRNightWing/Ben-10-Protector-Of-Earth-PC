#include "psp_cpu.h"
#include <algorithm>
#include <bit>
#include <cmath>

namespace psp_recomp {

void Engine_GetConfigParam(psp::PspCpuContext& ctx);
void Engine_MemAlloc(psp::PspCpuContext& ctx);
void Engine_WaitVblank(psp::PspCpuContext& ctx);
void Engine_LoadStartLevel(psp::PspCpuContext& ctx);
void Anim_SetSpeed(psp::PspCpuContext& ctx);
void Bone_FindByName(psp::PspCpuContext& ctx);
void sub_0x006bf0(psp::PspCpuContext& ctx);
void sub_0x006c68(psp::PspCpuContext& ctx);
void sub_0x006cb0(psp::PspCpuContext& ctx);
void sub_0x006d4c(psp::PspCpuContext& ctx);
void sub_0x006df4(psp::PspCpuContext& ctx);
void sub_0x006f4c(psp::PspCpuContext& ctx);
void sub_0x007014(psp::PspCpuContext& ctx);
void sub_0x0572d4(psp::PspCpuContext& ctx);
void sub_0x06641c(psp::PspCpuContext& ctx);
void sub_0x066468(psp::PspCpuContext& ctx);
void sub_0x06b414(psp::PspCpuContext& ctx);
void sub_0x06b640(psp::PspCpuContext& ctx);
void sub_0x06b6ac(psp::PspCpuContext& ctx);
void sub_0x06b780(psp::PspCpuContext& ctx);
void sub_0x06b788(psp::PspCpuContext& ctx);
void sub_0x06c630(psp::PspCpuContext& ctx);
void Engine_UMDCheckState(psp::PspCpuContext& ctx);
void PSPFile_Open(psp::PspCpuContext& ctx);
void PSPFile_Close(psp::PspCpuContext& ctx);
void sub_0x070ff0(psp::PspCpuContext& ctx);
void Debug_TakeScreenshotTGA(psp::PspCpuContext& ctx);
void sub_0x07f7e0(psp::PspCpuContext& ctx);
void sub_0x0800c4(psp::PspCpuContext& ctx);
void sub_0x080994(psp::PspCpuContext& ctx);
void sub_0x08d4d0(psp::PspCpuContext& ctx);
void sub_0x08d86c(psp::PspCpuContext& ctx);
void sub_0x08ddcc(psp::PspCpuContext& ctx);
void sub_0x08de44(psp::PspCpuContext& ctx);
void sub_0x08dea4(psp::PspCpuContext& ctx);
void sub_0x08e1f0(psp::PspCpuContext& ctx);
void sub_0x09232c(psp::PspCpuContext& ctx);
void sub_0x0923a0(psp::PspCpuContext& ctx);
void sub_0x0923d4(psp::PspCpuContext& ctx);
void sub_0x0c9fe4(psp::PspCpuContext& ctx);
void sub_0x0ca0ec(psp::PspCpuContext& ctx);
void sub_0x0cb174(psp::PspCpuContext& ctx);
void sub_0x0cc674(psp::PspCpuContext& ctx);

// 0x006e94 (184 bytes)
void Engine_GetConfigParam(psp::PspCpuContext& ctx) {
    ctx.r[29] = (ctx.r[29] + static_cast<uint32_t>(-48));
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(16)), ctx.r[16]);
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(20)), ctx.r[17]);
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(24)), ctx.r[18]);
    ctx.r[18] = (ctx.r[4] | 0u);
    ctx.r[17] = (ctx.r[5] | 0u);
    ctx.r[16] = (ctx.r[6] | 0u);
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(28)), ctx.r[19]);
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(32)), ctx.r[20]);
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(36)), ctx.r[31]);
    ctx.r[4] = static_cast<uint32_t>(psp::mem_r16(ctx, (ctx.r[18] + static_cast<uint32_t>(2052))));
    ctx.r[20] = (0u | 0x0000u);
    ctx.r[4] = (ctx.r[20] < ctx.r[4] ? 1u : 0u);
    { bool cond = (ctx.r[4] == 0u); ctx.r[19] = (ctx.r[18] + static_cast<uint32_t>(1028)); if (cond) { goto L_006f28; } }
L_006ed0:;
    ctx.r[5] = psp::mem_r32(ctx, (ctx.r[19] + static_cast<uint32_t>(0)));
    ctx.r[4] = (ctx.r[17] | 0u);
    ctx.r[31] = 0x00006edcu;
    sub_0x0cc674(ctx);
    { bool cond = (ctx.r[2] != 0u); /* nop */ if (cond) { goto L_006f14; } }
    ctx.r[5] = 0x000e0000u;
    ctx.r[4] = psp::mem_r32(ctx, (ctx.r[19] + static_cast<uint32_t>(4)));
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29240));
    ctx.r[31] = 0x00006ef4u;
    sub_0x0cc674(ctx);
    { bool cond = (ctx.r[2] != 0u); /* nop */ if (cond) { goto L_006f04; } }
    { bool cond = (0u == 0u); ctx.r[2] = (0u | 0x0001u); if (cond) { goto L_006f2c; } }
L_006f04:;
    ctx.r[4] = psp::mem_r32(ctx, (ctx.r[19] + static_cast<uint32_t>(4)));
    ctx.r[31] = 0x00006f0cu;
    sub_0x0cb174(ctx);
    { bool cond = (0u == 0u); /* nop */ if (cond) { goto L_006f2c; } }
L_006f14:;
    ctx.r[4] = static_cast<uint32_t>(psp::mem_r16(ctx, (ctx.r[18] + static_cast<uint32_t>(2052))));
    ctx.r[20] = (ctx.r[20] + static_cast<uint32_t>(1));
    ctx.r[4] = (ctx.r[20] < ctx.r[4] ? 1u : 0u);
    { bool cond = (ctx.r[4] != 0u); ctx.r[19] = (ctx.r[19] + static_cast<uint32_t>(8)); if (cond) { goto L_006ed0; } }
L_006f28:;
    ctx.r[2] = (ctx.r[16] | 0u);
L_006f2c:;
    ctx.r[16] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(16)));
    ctx.r[17] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(20)));
    ctx.r[18] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(24)));
    ctx.r[19] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(28)));
    ctx.r[20] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(32)));
    ctx.r[31] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(36)));
    ctx.r[29] = (ctx.r[29] + static_cast<uint32_t>(48));
    return;
}

// 0x0573c8 (272 bytes)
void Engine_MemAlloc(psp::PspCpuContext& ctx) {
    ctx.r[29] = (ctx.r[29] + static_cast<uint32_t>(-128));
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(96)), ctx.r[16]);
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(100)), ctx.r[17]);
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(108)), ctx.r[19]);
    ctx.r[17] = (ctx.r[5] | 0u);
    ctx.r[7] = (0u | 0x0002u);
    ctx.r[16] = (ctx.r[4] | 0u);
    ctx.r[19] = (ctx.r[5] | 0u);
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(104)), ctx.r[18]);
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(112)), ctx.r[20]);
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(116)), ctx.r[31]);
    { bool cond = (ctx.r[6] != ctx.r[7]); ctx.r[18] = (ctx.r[6] | 0u); if (cond) { goto L_057400; } }
    ctx.r[18] = psp::mem_r32(ctx, (ctx.r[16] + static_cast<uint32_t>(16)));
L_057400:;
    ctx.r[17] = (ctx.r[17] + static_cast<uint32_t>(15));
    ctx.r[4] = (0u + static_cast<uint32_t>(-16));
    ctx.r[20] = psp::mem_r32(ctx, (ctx.r[16] + static_cast<uint32_t>(12)));
    ctx.r[17] = (ctx.r[17] & ctx.r[4]);
    ctx.r[4] = psp::mem_r32(ctx, (ctx.r[16] + static_cast<uint32_t>(4)));
    ctx.r[5] = static_cast<uint32_t>(static_cast<int32_t>(ctx.r[17]) >> 10);
    ctx.r[20] = (ctx.r[20] - ctx.r[4]);
    ctx.r[4] = 0x000f0000u;
    ctx.r[6] = static_cast<uint32_t>(static_cast<int32_t>(ctx.r[20]) >> 10);
    ctx.r[4] = (ctx.r[4] + static_cast<uint32_t>(18184));
    ctx.r[31] = 0x0005742cu;
    sub_0x0572d4(ctx);
    ctx.r[4] = (static_cast<int32_t>(ctx.r[20]) < static_cast<int32_t>(ctx.r[17]) ? 1u : 0u);
    { bool cond = (ctx.r[4] == 0u); /* nop */ if (cond) { goto L_057490; } }
    ctx.r[4] = 0x000f0000u;
    ctx.r[5] = (ctx.r[19] | 0u);
    ctx.r[6] = (ctx.r[18] | 0u);
    ctx.r[4] = (ctx.r[4] + static_cast<uint32_t>(18216));
    ctx.r[31] = 0x0005744cu;
    sub_0x0572d4(ctx);
    ctx.r[16] = static_cast<uint32_t>(static_cast<int32_t>(ctx.r[17]) >> 10);
    ctx.r[17] = static_cast<uint32_t>(static_cast<int32_t>(ctx.r[20]) >> 10);
    ctx.r[4] = 0x000f0000u;
    ctx.r[5] = (ctx.r[16] | 0u);
    ctx.r[6] = (ctx.r[17] | 0u);
    ctx.r[4] = (ctx.r[4] + static_cast<uint32_t>(18268));
    ctx.r[31] = 0x00057468u;
    sub_0x0572d4(ctx);
    ctx.r[5] = 0x000f0000u;
    ctx.r[4] = (ctx.r[29] + static_cast<uint32_t>(16));
    ctx.r[6] = (ctx.r[16] | 0u);
    ctx.r[7] = (ctx.r[17] | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(18316));
    ctx.r[31] = 0x00057480u;
    sub_0x0ca0ec(ctx);
L_057480:;
    ctx.r[4] = (ctx.r[29] + static_cast<uint32_t>(16));
    ctx.r[31] = 0x00057488u;
    sub_0x06c630(ctx);
    { bool cond = (0u == 0u); /* nop */ if (cond) { goto L_057480; } }
L_057490:;
    ctx.r[4] = (0u | 0x0001u);
    { bool cond = (ctx.r[18] != ctx.r[4]); /* nop */ if (cond) { goto L_0574ac; } }
    ctx.r[2] = psp::mem_r32(ctx, (ctx.r[16] + static_cast<uint32_t>(4)));
    ctx.r[4] = (ctx.r[2] + ctx.r[17]);
    { bool cond = (0u == 0u); psp::mem_w32(ctx, (ctx.r[16] + static_cast<uint32_t>(4)), ctx.r[4]); if (cond) { goto L_0574b8; } }
L_0574ac:;
    ctx.r[2] = psp::mem_r32(ctx, (ctx.r[16] + static_cast<uint32_t>(12)));
    ctx.r[2] = (ctx.r[2] - ctx.r[17]);
    psp::mem_w32(ctx, (ctx.r[16] + static_cast<uint32_t>(12)), ctx.r[2]);
L_0574b8:;
    ctx.r[16] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(96)));
    ctx.r[17] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(100)));
    ctx.r[18] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(104)));
    ctx.r[19] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(108)));
    ctx.r[20] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(112)));
    ctx.r[31] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(116)));
    ctx.r[29] = (ctx.r[29] + static_cast<uint32_t>(128));
    return;
}

// 0x08e4d0 (996 bytes)
void Engine_WaitVblank(psp::PspCpuContext& ctx) {
    ctx.r[19] = (0u | 0x0000u);
    ctx.r[31] = 0x0008e4d8u;
    psp::call_stub(ctx, 0x0e6740u); /* sceDisplay::sceDisplayWaitVblankStart */
    /* nop */
    ctx.r[31] = 0x0008e4e0u;
    psp::call_stub(ctx, 0x0e6748u); /* sceDisplay::sceDisplayGetVcount */
    psp::mem_w32(ctx, (ctx.r[17] + static_cast<uint32_t>(148)), ctx.r[2]);
    ctx.r[4] = 0x000a0000u;
    ctx.r[17] = (ctx.r[4] + static_cast<uint32_t>(8104));
    ctx.r[4] = (ctx.r[17] | 0u);
    ctx.r[31] = 0x0008e4f4u;
    sub_0x08ddcc(ctx);
    ctx.r[4] = (ctx.r[17] | 0u);
    ctx.r[31] = 0x0008e4fcu;
    sub_0x08dea4(ctx);
    ctx.r[4] = 0x000a0000u;
    ctx.r[17] = (ctx.r[4] + static_cast<uint32_t>(8128));
    ctx.r[20] = (0u | 0x0000u);
    ctx.r[21] = (0u | 0x0000u);
    ctx.r[4] = (ctx.r[17] | 0u);
    ctx.r[31] = 0x0008e514u;
    sub_0x08ddcc(ctx);
    ctx.r[4] = (ctx.r[17] | 0u);
    ctx.r[31] = 0x0008e51cu;
    sub_0x08dea4(ctx);
L_08e51c:;
    ctx.r[4] = 0x000a0000u;
    ctx.r[4] = (ctx.r[4] + static_cast<uint32_t>(8128));
    ctx.r[31] = 0x0008e528u;
    sub_0x08de44(ctx);
    ctx.r[5] = 0x000f0000u;
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(16960));
    ctx.r[4] = (ctx.r[2] | 0u);
    ctx.r[5] = (ctx.r[20] + ctx.r[5]);
    ctx.r[5] = (static_cast<int32_t>(ctx.r[4]) < static_cast<int32_t>(ctx.r[5]) ? 1u : 0u);
    { bool cond = (ctx.r[5] != 0u); ctx.r[5] = (ctx.r[4] - ctx.r[20]); if (cond) { goto L_08e584; } }
    ctx.r[6] = 0x49740000u;
    ctx.f[12] = psp::bits_to_f32(ctx.r[5]);
    ctx.r[5] = (ctx.r[6] | 0x2400u);
    ctx.f[12] = static_cast<float>(static_cast<int32_t>(psp::f32_to_bits(ctx.f[12])));
    ctx.f[13] = psp::bits_to_f32(ctx.r[5]);
    ctx.f[12] = (ctx.f[12] / ctx.f[13]);
    ctx.r[5] = 0x00110000u;
    ctx.r[5] = psp::mem_r32(ctx, (ctx.r[5] + static_cast<uint32_t>(-29808)));
    ctx.r[6] = (ctx.r[5] - ctx.r[21]);
    ctx.r[7] = 0x00110000u;
    ctx.r[20] = (ctx.r[4] | 0u);
    ctx.r[21] = (ctx.r[5] | 0u);
    ctx.f[13] = psp::bits_to_f32(ctx.r[6]);
    ctx.f[13] = static_cast<float>(static_cast<int32_t>(psp::f32_to_bits(ctx.f[13])));
    ctx.f[12] = (ctx.f[13] / ctx.f[12]);
    psp::mem_wf32(ctx, (ctx.r[7] + static_cast<uint32_t>(-29804)), ctx.f[12]);
L_08e584:;
    ctx.r[4] = 0x00110000u;
    ctx.r[4] = static_cast<uint32_t>(psp::mem_r8(ctx, (ctx.r[4] + static_cast<uint32_t>(-29800))));
    { bool cond = (ctx.r[4] == 0u); /* nop */ if (cond) { goto L_08e5b4; } }
    ctx.r[4] = 0x00110000u;
    psp::mem_w8(ctx, (ctx.r[4] + static_cast<uint32_t>(-29800)), 0u);
    ctx.r[4] = 0x00020000u;
    ctx.r[5] = 0x00090000u;
    ctx.r[4] = (ctx.r[4] + static_cast<uint32_t>(-31072));
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(2232));
    { bool cond = (0u == 0u); psp::mem_w32(ctx, (ctx.r[5] + static_cast<uint32_t>(144)), ctx.r[4]); if (cond) { goto L_08e5cc; } }
L_08e5b4:;
    ctx.r[4] = 0x000a0000u;
    ctx.r[4] = (ctx.r[4] + static_cast<uint32_t>(8104));
    ctx.r[31] = 0x0008e5c0u;
    sub_0x08de44(ctx);
    ctx.r[4] = 0x00090000u;
    ctx.r[4] = (ctx.r[4] + static_cast<uint32_t>(2232));
    psp::mem_w32(ctx, (ctx.r[4] + static_cast<uint32_t>(144)), ctx.r[2]);
L_08e5cc:;
    ctx.r[5] = 0x00090000u;
    ctx.r[22] = (ctx.r[5] + static_cast<uint32_t>(2232));
    ctx.r[4] = 0x000a0000u;
    ctx.r[5] = psp::mem_r32(ctx, (ctx.r[22] + static_cast<uint32_t>(144)));
    ctx.r[17] = (ctx.r[4] + static_cast<uint32_t>(8104));
    ctx.r[4] = (ctx.r[17] | 0u);
    psp::mem_w32(ctx, (ctx.r[22] + static_cast<uint32_t>(688)), ctx.r[5]);
    ctx.r[31] = 0x0008e5ecu;
    sub_0x08dea4(ctx);
    /* nop */
    ctx.r[31] = 0x0008e5f4u;
    sub_0x08e1f0(ctx);
    ctx.r[5] = psp::mem_r32(ctx, (ctx.r[22] + static_cast<uint32_t>(692)));
    ctx.r[6] = psp::mem_r32(ctx, (ctx.r[22] + static_cast<uint32_t>(144)));
    ctx.r[4] = (ctx.r[17] | 0u);
    ctx.r[5] = (ctx.r[5] + ctx.r[6]);
    psp::mem_w32(ctx, (ctx.r[22] + static_cast<uint32_t>(692)), ctx.r[5]);
    ctx.r[31] = 0x0008e60cu;
    sub_0x08de44(ctx);
    ctx.r[22] = (ctx.r[2] | 0u);
    ctx.r[4] = (0u | 0x0001u);
    ctx.r[31] = 0x0008e618u;
    Engine_UMDCheckState(ctx);
    /* nop */
    ctx.r[31] = 0x0008e620u;
    psp::call_stub(ctx, 0x0e6518u); /* ThreadManForUser::sceKernelCheckCallback */
    ctx.r[4] = 0x00100000u;
    ctx.r[4] = static_cast<uint32_t>(psp::mem_r8(ctx, (ctx.r[4] + static_cast<uint32_t>(17076))));
    { bool cond = (ctx.r[4] == 0u); /* nop */ if (cond) { goto L_08e660; } }
    ctx.r[4] = 0x00090000u;
    ctx.r[4] = (ctx.r[4] + static_cast<uint32_t>(2232));
    ctx.r[4] = psp::mem_r32(ctx, (ctx.r[4] + static_cast<uint32_t>(24)));
    ctx.r[31] = 0x0008e640u;
    sub_0x08d86c(ctx);
    ctx.r[5] = 0x00110000u;
    ctx.r[6] = psp::mem_r32(ctx, (ctx.r[5] + static_cast<uint32_t>(-29620)));
    ctx.r[4] = (0u | 0x7d00u);
    ctx.r[6] = (ctx.r[6] + static_cast<uint32_t>(1));
    psp::mem_w32(ctx, (ctx.r[5] + static_cast<uint32_t>(-29620)), ctx.r[6]);
    ctx.r[31] = 0x0008e658u;
    psp::call_stub(ctx, 0x0e64a8u); /* ThreadManForUser::sceKernelDelayThread */
    { bool cond = (0u == 0u); /* nop */ if (cond) { goto L_08e87c; } }
L_08e660:;
    ctx.r[4] = 0x00090000u;
    ctx.r[4] = (ctx.r[4] + static_cast<uint32_t>(2232));
    ctx.r[4] = static_cast<uint32_t>(psp::mem_r8(ctx, (ctx.r[4] + static_cast<uint32_t>(245))));
    { bool cond = (ctx.r[4] == 0u); ctx.r[4] = 0x00090000u; if (cond) { goto L_08e6a4; } }
    ctx.r[4] = (ctx.r[4] + static_cast<uint32_t>(2232));
    ctx.r[4] = psp::mem_r32(ctx, (ctx.r[4] + static_cast<uint32_t>(24)));
    ctx.r[31] = 0x0008e680u;
    sub_0x08d4d0(ctx);
    { bool cond = (ctx.r[2] != 0u); /* nop */ if (cond) { goto L_08e6a4; } }
    ctx.r[4] = 0x00090000u;
    ctx.r[17] = (ctx.r[4] + static_cast<uint32_t>(2232));
    ctx.r[4] = psp::mem_r32(ctx, (ctx.r[17] + static_cast<uint32_t>(20)));
    psp::mem_w8(ctx, (ctx.r[17] + static_cast<uint32_t>(245)), 0u);
    ctx.r[31] = 0x0008e69cu;
    sub_0x080994(ctx);
    { bool cond = (0u == 0u); psp::mem_w8(ctx, (ctx.r[17] + static_cast<uint32_t>(246)), 0u); if (cond) { goto L_08e87c; } }
L_08e6a4:;
    ctx.r[4] = 0x00110000u;
    ctx.r[17] = (ctx.r[22] | 0u);
    ctx.r[4] = static_cast<uint32_t>(psp::mem_r8(ctx, (ctx.r[4] + static_cast<uint32_t>(-29624))));
    { bool cond = (ctx.r[4] == 0u); ctx.r[23] = (ctx.r[17] | 0u); if (cond) { goto L_08e6e4; } }
    ctx.r[4] = 0x00090000u;
    ctx.r[4] = (ctx.r[4] + static_cast<uint32_t>(2232));
    ctx.r[5] = psp::mem_r32(ctx, (ctx.r[4] + static_cast<uint32_t>(144)));
    ctx.r[4] = (ctx.r[16] | 0u);
    ctx.r[31] = 0x0008e6ccu;
    sub_0x06b6ac(ctx);
    ctx.r[4] = 0x000a0000u;
    ctx.r[4] = (ctx.r[4] + static_cast<uint32_t>(8104));
    ctx.r[31] = 0x0008e6d8u;
    sub_0x08de44(ctx);
    ctx.r[23] = (ctx.r[2] | 0u);
    ctx.r[18] = (0u | 0x0001u);
    ctx.r[19] = (ctx.r[19] + static_cast<uint32_t>(1));
L_08e6e4:;
    /* nop */
    ctx.r[31] = 0x0008e6ecu;
    sub_0x09232c(ctx);
    { bool cond = (ctx.r[2] == 0u); /* nop */ if (cond) { goto L_08e734; } }
    /* nop */
    ctx.r[31] = 0x0008e6fcu;
    sub_0x0923a0(ctx);
    /* nop */
    ctx.r[31] = 0x0008e704u;
    sub_0x0923d4(ctx);
    { bool cond = (ctx.r[2] != 0u); /* nop */ if (cond) { goto L_08e724; } }
    { bool cond = (static_cast<int32_t>(ctx.r[18]) <= 0); /* nop */ if (cond) { goto L_08e724; } }
    ctx.r[4] = (ctx.r[16] | 0u);
    ctx.r[31] = 0x0008e71cu;
    sub_0x06b788(ctx);
    { bool cond = (0u == 0u); /* nop */ if (cond) { goto L_08e754; } }
L_08e724:;
    ctx.r[4] = (ctx.r[16] | 0u);
    ctx.r[31] = 0x0008e72cu;
    sub_0x06b640(ctx);
    { bool cond = (0u == 0u); /* nop */ if (cond) { goto L_08e754; } }
L_08e734:;
    { bool cond = (static_cast<int32_t>(ctx.r[18]) <= 0); /* nop */ if (cond) { goto L_08e74c; } }
    ctx.r[4] = (ctx.r[16] | 0u);
    ctx.r[31] = 0x0008e744u;
    sub_0x06b788(ctx);
    { bool cond = (0u == 0u); /* nop */ if (cond) { goto L_08e754; } }
L_08e74c:;
    ctx.r[4] = (ctx.r[16] | 0u);
    ctx.r[31] = 0x0008e754u;
    sub_0x06b414(ctx);
L_08e754:;
    ctx.r[4] = 0x000a0000u;
    ctx.r[4] = (ctx.r[4] + static_cast<uint32_t>(8104));
    ctx.r[31] = 0x0008e760u;
    sub_0x08de44(ctx);
    ctx.r[4] = 0x00110000u;
    ctx.r[4] = static_cast<uint32_t>(psp::mem_r8(ctx, (ctx.r[4] + static_cast<uint32_t>(-29824))));
    { bool cond = (ctx.r[4] == 0u); ctx.r[30] = (ctx.r[2] | 0u); if (cond) { goto L_08e788; } }
    ctx.r[4] = 0x00090000u;
    ctx.r[4] = (ctx.r[4] + static_cast<uint32_t>(2232));
    ctx.r[4] = psp::mem_r32(ctx, (ctx.r[4] + static_cast<uint32_t>(176)));
    ctx.r[31] = 0x0008e780u;
    Debug_TakeScreenshotTGA(ctx);
    ctx.r[4] = 0x00110000u;
    psp::mem_w8(ctx, (ctx.r[4] + static_cast<uint32_t>(-29824)), 0u);
L_08e788:;
    ctx.r[4] = (0u | 0x0001u);
    ctx.r[31] = 0x0008e790u;
    Engine_UMDCheckState(ctx);
    ctx.r[4] = 0x00110000u;
    ctx.r[4] = static_cast<uint32_t>(psp::mem_r8(ctx, (ctx.r[4] + static_cast<uint32_t>(-29623))));
    { bool cond = (ctx.r[4] == 0u); /* nop */ if (cond) { goto L_08e7c8; } }
    ctx.r[4] = 0x00090000u;
    ctx.r[4] = (ctx.r[4] + static_cast<uint32_t>(2232));
    ctx.r[4] = psp::mem_r32(ctx, (ctx.r[4] + static_cast<uint32_t>(20)));
    ctx.r[31] = 0x0008e7b0u;
    sub_0x0800c4(ctx);
    { bool cond = (ctx.r[2] != 0u); /* nop */ if (cond) { goto L_08e7c8; } }
    ctx.r[4] = 0x00090000u;
    ctx.r[4] = (ctx.r[4] + static_cast<uint32_t>(2232));
    ctx.r[4] = psp::mem_r32(ctx, (ctx.r[4] + static_cast<uint32_t>(20)));
    ctx.r[31] = 0x0008e7c8u;
    sub_0x07f7e0(ctx);
L_08e7c8:;
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(28)), ctx.r[18]);
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(24)), ctx.r[16]);
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(20)), ctx.r[20]);
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(16)), ctx.r[21]);
    ctx.r[4] = 0x000a0000u;
    ctx.r[21] = (ctx.r[4] + static_cast<uint32_t>(8104));
    ctx.r[4] = (ctx.r[21] | 0u);
    ctx.r[31] = 0x0008e7e8u;
    sub_0x08de44(ctx);
    ctx.r[20] = (ctx.r[2] | 0u);
    ctx.r[31] = 0x0008e7f0u;
    sub_0x06b780(ctx);
    ctx.r[4] = (ctx.r[21] | 0u);
    ctx.r[31] = 0x0008e7f8u;
    sub_0x08de44(ctx);
    ctx.r[4] = (ctx.r[21] | 0u);
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(32)), ctx.r[2]);
    ctx.r[31] = 0x0008e804u;
    sub_0x08de44(ctx);
    ctx.r[4] = 0x00090000u;
    ctx.r[16] = (ctx.r[4] + static_cast<uint32_t>(2232));
    ctx.r[18] = (ctx.r[2] | 0u);
    psp::mem_w32(ctx, (ctx.r[16] + static_cast<uint32_t>(284)), ctx.r[19]);
    ctx.r[4] = (ctx.r[21] | 0u);
    ctx.r[31] = 0x0008e81cu;
    sub_0x08de44(ctx);
    ctx.r[4] = (ctx.r[2] - ctx.r[18]);
    psp::mem_w32(ctx, (ctx.r[16] + static_cast<uint32_t>(248)), ctx.r[4]);
    ctx.r[4] = (ctx.r[17] - ctx.r[22]);
    psp::mem_w32(ctx, (ctx.r[16] + static_cast<uint32_t>(252)), ctx.r[4]);
    ctx.r[4] = (ctx.r[23] - ctx.r[17]);
    psp::mem_w32(ctx, (ctx.r[16] + static_cast<uint32_t>(256)), ctx.r[4]);
    ctx.r[4] = (ctx.r[30] - ctx.r[23]);
    psp::mem_w32(ctx, (ctx.r[16] + static_cast<uint32_t>(260)), ctx.r[4]);
    ctx.r[4] = (ctx.r[20] - ctx.r[30]);
    psp::mem_w32(ctx, (ctx.r[16] + static_cast<uint32_t>(264)), ctx.r[4]);
    ctx.r[4] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(32)));
    ctx.r[5] = (ctx.r[4] - ctx.r[20]);
    psp::mem_w32(ctx, (ctx.r[16] + static_cast<uint32_t>(268)), ctx.r[5]);
    ctx.r[4] = (ctx.r[18] - ctx.r[4]);
    psp::mem_w32(ctx, (ctx.r[16] + static_cast<uint32_t>(272)), ctx.r[4]);
    ctx.r[18] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(28)));
    ctx.r[4] = (0u | 0x0000u);
    psp::mem_w32(ctx, (ctx.r[16] + static_cast<uint32_t>(276)), ctx.r[18]);
    psp::mem_w8(ctx, (ctx.r[16] + static_cast<uint32_t>(280)), ctx.r[4]);
    ctx.r[4] = (0u | 0x0000u);
    psp::mem_w8(ctx, (ctx.r[16] + static_cast<uint32_t>(281)), ctx.r[4]);
    ctx.r[21] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(16)));
    ctx.r[20] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(20)));
    ctx.r[16] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(24)));
L_08e87c:;
    { bool cond = (0u == 0u); /* nop */ if (cond) { goto L_08e51c; } }
    ctx.r[16] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(36)));
    ctx.r[17] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(40)));
    ctx.r[18] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(44)));
    ctx.r[19] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(48)));
    ctx.r[20] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(52)));
    ctx.r[21] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(56)));
    ctx.r[22] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(60)));
    ctx.r[23] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(64)));
    ctx.r[30] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(68)));
    ctx.r[31] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(72)));
    ctx.r[29] = (ctx.r[29] + static_cast<uint32_t>(80));
    return;
}

// 0x0070ac (2712 bytes)
void Engine_LoadStartLevel(psp::PspCpuContext& ctx) {
    ctx.r[29] = (ctx.r[29] + static_cast<uint32_t>(-896));
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(856)), ctx.r[19]);
    ctx.r[19] = (ctx.r[4] | 0u);
    psp::mem_w32(ctx, (ctx.r[19] + static_cast<uint32_t>(1024)), ctx.r[19]);
    ctx.r[4] = (ctx.r[5] | 0u);
    psp::mem_w16(ctx, (ctx.r[19] + static_cast<uint32_t>(2052)), 0u);
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(844)), ctx.r[16]);
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(848)), ctx.r[17]);
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(852)), ctx.r[18]);
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(860)), ctx.r[20]);
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(864)), ctx.r[21]);
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(868)), ctx.r[22]);
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(872)), ctx.r[23]);
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(876)), ctx.r[30]);
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(880)), ctx.r[31]);
    ctx.r[5] = (0u | 0u);
    ctx.r[31] = 0x000070f0u;
    PSPFile_Open(ctx);
    ctx.r[4] = 0x000e0000u;
    ctx.r[4] = (ctx.r[4] + static_cast<uint32_t>(29244));
    ctx.r[5] = 0x000e0000u;
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(832)), ctx.r[4]);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29268));
    ctx.r[4] = 0x000e0000u;
    ctx.r[4] = (ctx.r[4] + static_cast<uint32_t>(29304));
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(828)), ctx.r[5]);
    ctx.r[5] = 0x000e0000u;
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(824)), ctx.r[4]);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29344));
    ctx.r[4] = 0x000e0000u;
    ctx.r[4] = (ctx.r[4] + static_cast<uint32_t>(29356));
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(820)), ctx.r[5]);
    ctx.r[5] = 0x000e0000u;
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(816)), ctx.r[4]);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29380));
    ctx.r[4] = 0x000e0000u;
    ctx.r[4] = (ctx.r[4] + static_cast<uint32_t>(29568));
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(812)), ctx.r[5]);
    { bool cond = (static_cast<int32_t>(ctx.r[2]) < 0); psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(836)), ctx.r[4]); if (cond) { goto L_007390; } }
    ctx.r[4] = 0x000e0000u;
    ctx.r[4] = (ctx.r[4] + static_cast<uint32_t>(29280));
    ctx.r[5] = 0x000e0000u;
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29320));
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(808)), ctx.r[4]);
    ctx.r[4] = 0x000e0000u;
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(804)), ctx.r[5]);
    ctx.r[4] = (ctx.r[4] + static_cast<uint32_t>(29340));
    ctx.r[5] = 0x000e0000u;
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29368));
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(800)), ctx.r[4]);
    ctx.r[20] = 0x000e0000u;
    ctx.r[22] = (ctx.r[29] + static_cast<uint32_t>(16));
    ctx.r[16] = (ctx.r[29] + static_cast<uint32_t>(272));
    ctx.r[18] = (ctx.r[29] + static_cast<uint32_t>(528));
    ctx.r[30] = (ctx.r[29] + static_cast<uint32_t>(788));
    ctx.r[23] = (ctx.r[29] + static_cast<uint32_t>(792));
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(796)), ctx.r[5]);
    ctx.r[20] = (ctx.r[20] + static_cast<uint32_t>(29264));
    ctx.r[4] = (ctx.r[22] | 0u);
L_007198:;
    ctx.r[5] = (0u | 0x00ffu);
    ctx.r[31] = 0x000071a0u;
    sub_0x070ff0(ctx);
    { bool cond = (ctx.r[2] == 0u); /* nop */ if (cond) { goto L_007390; } }
    ctx.r[4] = (ctx.r[16] | 0u);
    ctx.r[5] = (ctx.r[22] | 0u);
    ctx.r[31] = 0x000071b4u;
    sub_0x006bf0(ctx);
    ctx.r[21] = (ctx.r[2] | 0u);
    ctx.r[4] = (ctx.r[18] | 0u);
    ctx.r[5] = (ctx.r[21] | 0u);
    ctx.r[31] = 0x000071c4u;
    sub_0x006bf0(ctx);
    ctx.r[4] = static_cast<uint32_t>(psp::mem_r8s(ctx, (ctx.r[29] + static_cast<uint32_t>(272))));
    { bool cond = (ctx.r[4] != 0u); ctx.r[17] = (ctx.r[2] | 0u); if (cond) { goto L_0071d8; } }
    { bool cond = (0u == 0u); /* nop */ if (cond) { goto L_007388; } }
L_0071d8:;
    ctx.r[5] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(832)));
    ctx.r[4] = (ctx.r[16] | 0u);
    ctx.r[31] = 0x000071e4u;
    sub_0x0cc674(ctx);
    { bool cond = (ctx.r[2] != 0u); /* nop */ if (cond) { goto L_0071f8; } }
    ctx.r[4] = (ctx.r[18] | 0u);
    ctx.r[5] = (ctx.r[20] | 0u);
    ctx.r[31] = 0x000071f8u;
    sub_0x0ca0ec(ctx);
L_0071f8:;
    ctx.r[5] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(828)));
    ctx.r[4] = (ctx.r[16] | 0u);
    ctx.r[31] = 0x00007204u;
    sub_0x0cc674(ctx);
    { bool cond = (ctx.r[2] != 0u); /* nop */ if (cond) { goto L_007218; } }
    ctx.r[4] = (ctx.r[18] | 0u);
    ctx.r[5] = (ctx.r[20] | 0u);
    ctx.r[31] = 0x00007218u;
    sub_0x0ca0ec(ctx);
L_007218:;
    ctx.r[5] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(808)));
    ctx.r[4] = (ctx.r[16] | 0u);
    ctx.r[31] = 0x00007224u;
    sub_0x0cc674(ctx);
    { bool cond = (ctx.r[2] != 0u); /* nop */ if (cond) { goto L_007238; } }
    ctx.r[4] = (ctx.r[18] | 0u);
    ctx.r[5] = (ctx.r[20] | 0u);
    ctx.r[31] = 0x00007238u;
    sub_0x0ca0ec(ctx);
L_007238:;
    ctx.r[5] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(824)));
    ctx.r[4] = (ctx.r[16] | 0u);
    ctx.r[31] = 0x00007244u;
    sub_0x0cc674(ctx);
    { bool cond = (ctx.r[2] != 0u); /* nop */ if (cond) { goto L_007258; } }
    ctx.r[4] = (ctx.r[18] | 0u);
    ctx.r[5] = (ctx.r[20] | 0u);
    ctx.r[31] = 0x00007258u;
    sub_0x0ca0ec(ctx);
L_007258:;
    ctx.r[5] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(804)));
    ctx.r[4] = (ctx.r[16] | 0u);
    ctx.r[31] = 0x00007264u;
    sub_0x0cc674(ctx);
    { bool cond = (ctx.r[2] != 0u); /* nop */ if (cond) { goto L_007278; } }
    ctx.r[5] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(800)));
    ctx.r[4] = (ctx.r[18] | 0u);
    ctx.r[31] = 0x00007278u;
    sub_0x0ca0ec(ctx);
L_007278:;
    ctx.r[5] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(820)));
    ctx.r[4] = (ctx.r[16] | 0u);
    ctx.r[31] = 0x00007284u;
    sub_0x0cc674(ctx);
    { bool cond = (ctx.r[2] != 0u); /* nop */ if (cond) { goto L_007298; } }
    ctx.r[4] = (ctx.r[18] | 0u);
    ctx.r[5] = (ctx.r[20] | 0u);
    ctx.r[31] = 0x00007298u;
    sub_0x0ca0ec(ctx);
L_007298:;
    ctx.r[5] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(816)));
    ctx.r[4] = (ctx.r[16] | 0u);
    ctx.r[31] = 0x000072a4u;
    sub_0x0cc674(ctx);
    { bool cond = (ctx.r[2] != 0u); /* nop */ if (cond) { goto L_0072b8; } }
    ctx.r[4] = (ctx.r[18] | 0u);
    ctx.r[5] = (ctx.r[20] | 0u);
    ctx.r[31] = 0x000072b8u;
    sub_0x0ca0ec(ctx);
L_0072b8:;
    ctx.r[5] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(796)));
    ctx.r[4] = (ctx.r[16] | 0u);
    ctx.r[31] = 0x000072c4u;
    sub_0x0cc674(ctx);
    { bool cond = (ctx.r[2] != 0u); /* nop */ if (cond) { goto L_0072f8; } }
    ctx.r[4] = (ctx.r[29] + static_cast<uint32_t>(784));
    ctx.r[5] = (ctx.r[17] | 0u);
    ctx.r[31] = 0x000072d8u;
    sub_0x006c68(ctx);
    ctx.r[4] = (ctx.r[30] | 0u);
    ctx.r[5] = (ctx.r[2] | 0u);
    ctx.r[31] = 0x000072e4u;
    sub_0x006c68(ctx);
    ctx.r[4] = (ctx.r[23] | 0u);
    ctx.r[5] = (ctx.r[2] | 0u);
    ctx.r[31] = 0x000072f0u;
    sub_0x006c68(ctx);
    { bool cond = (0u == 0u); /* nop */ if (cond) { goto L_007388; } }
L_0072f8:;
    ctx.r[5] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(812)));
    ctx.r[4] = (ctx.r[16] | 0u);
    ctx.r[31] = 0x00007304u;
    sub_0x0cc674(ctx);
    ctx.r[4] = static_cast<uint32_t>(psp::mem_r16(ctx, (ctx.r[19] + static_cast<uint32_t>(2052))));
    ctx.r[4] = (ctx.r[4] << 3);
    ctx.r[4] = (ctx.r[19] + ctx.r[4]);
    { bool cond = (ctx.r[2] != 0u); ctx.r[4] = (ctx.r[4] + static_cast<uint32_t>(1028)); if (cond) { goto L_007354; } }
    ctx.r[17] = (ctx.r[4] | 0u);
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(840)), ctx.r[23]);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[5] = (ctx.r[16] | 0u);
    ctx.r[31] = 0x0000732cu;
    sub_0x006d4c(ctx);
    ctx.r[23] = (ctx.r[2] | 0u);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[5] = (ctx.r[21] | 0u);
    ctx.r[31] = 0x0000733cu;
    sub_0x006d4c(ctx);
    psp::mem_w32(ctx, (ctx.r[17] + static_cast<uint32_t>(0)), ctx.r[23]);
    psp::mem_w32(ctx, (ctx.r[17] + static_cast<uint32_t>(4)), ctx.r[2]);
    ctx.r[21] = static_cast<uint32_t>(psp::mem_r16(ctx, (ctx.r[19] + static_cast<uint32_t>(2052))));
    ctx.r[23] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(840)));
    { bool cond = (0u == 0u); ctx.r[21] = (ctx.r[21] + static_cast<uint32_t>(1)); if (cond) { goto L_007384; } }
L_007354:;
    ctx.r[17] = (ctx.r[4] | 0u);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[5] = (ctx.r[16] | 0u);
    ctx.r[31] = 0x00007364u;
    sub_0x006d4c(ctx);
    ctx.r[21] = (ctx.r[2] | 0u);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[5] = (ctx.r[18] | 0u);
    ctx.r[31] = 0x00007374u;
    sub_0x006d4c(ctx);
    psp::mem_w32(ctx, (ctx.r[17] + static_cast<uint32_t>(0)), ctx.r[21]);
    psp::mem_w32(ctx, (ctx.r[17] + static_cast<uint32_t>(4)), ctx.r[2]);
    ctx.r[21] = static_cast<uint32_t>(psp::mem_r16(ctx, (ctx.r[19] + static_cast<uint32_t>(2052))));
    ctx.r[21] = (ctx.r[21] + static_cast<uint32_t>(1));
L_007384:;
    psp::mem_w16(ctx, (ctx.r[19] + static_cast<uint32_t>(2052)), ctx.r[21]);
L_007388:;
    { bool cond = (0u == 0u); ctx.r[4] = (ctx.r[22] | 0u); if (cond) { goto L_007198; } }
L_007390:;
    ctx.r[5] = 0x000e0000u;
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (0u | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29388));
    ctx.r[31] = 0x000073a4u;
    sub_0x006df4(ctx);
    ctx.r[5] = (ctx.r[2] & 0x00ffu);
    { bool cond = (ctx.r[5] == 0u); ctx.r[4] = static_cast<uint32_t>(psp::mem_r16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)))); if (cond) { goto L_0073bc; } }
    ctx.r[4] = (ctx.r[4] | 0x0001u);
    { bool cond = (0u == 0u); psp::mem_w16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)), ctx.r[4]); if (cond) { goto L_0073c8; } }
L_0073bc:;
    ctx.r[5] = (0u + static_cast<uint32_t>(-2));
    ctx.r[4] = (ctx.r[4] & ctx.r[5]);
    psp::mem_w16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)), ctx.r[4]);
L_0073c8:;
    ctx.r[5] = 0x000e0000u;
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (0u | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29404));
    ctx.r[31] = 0x000073dcu;
    sub_0x006df4(ctx);
    ctx.r[5] = (ctx.r[2] & 0x00ffu);
    { bool cond = (ctx.r[5] == 0u); ctx.r[4] = static_cast<uint32_t>(psp::mem_r16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)))); if (cond) { goto L_0073f4; } }
    ctx.r[4] = (ctx.r[4] | 0x0002u);
    { bool cond = (0u == 0u); psp::mem_w16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)), ctx.r[4]); if (cond) { goto L_007400; } }
L_0073f4:;
    ctx.r[5] = (0u + static_cast<uint32_t>(-3));
    ctx.r[4] = (ctx.r[4] & ctx.r[5]);
    psp::mem_w16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)), ctx.r[4]);
L_007400:;
    ctx.r[5] = 0x000e0000u;
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (0u | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29424));
    ctx.r[31] = 0x00007414u;
    sub_0x006df4(ctx);
    ctx.r[5] = (ctx.r[2] & 0x00ffu);
    { bool cond = (ctx.r[5] == 0u); ctx.r[4] = static_cast<uint32_t>(psp::mem_r16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)))); if (cond) { goto L_00742c; } }
    ctx.r[4] = (ctx.r[4] | 0x0004u);
    { bool cond = (0u == 0u); psp::mem_w16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)), ctx.r[4]); if (cond) { goto L_007438; } }
L_00742c:;
    ctx.r[5] = (0u + static_cast<uint32_t>(-5));
    ctx.r[4] = (ctx.r[4] & ctx.r[5]);
    psp::mem_w16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)), ctx.r[4]);
L_007438:;
    ctx.r[5] = 0x000e0000u;
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (0u | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29432));
    ctx.r[31] = 0x0000744cu;
    sub_0x006df4(ctx);
    ctx.r[5] = (ctx.r[2] & 0x00ffu);
    { bool cond = (ctx.r[5] == 0u); ctx.r[4] = static_cast<uint32_t>(psp::mem_r16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)))); if (cond) { goto L_007464; } }
    ctx.r[4] = (ctx.r[4] | 0x0008u);
    { bool cond = (0u == 0u); psp::mem_w16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)), ctx.r[4]); if (cond) { goto L_007470; } }
L_007464:;
    ctx.r[5] = (0u + static_cast<uint32_t>(-9));
    ctx.r[4] = (ctx.r[4] & ctx.r[5]);
    psp::mem_w16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)), ctx.r[4]);
L_007470:;
    ctx.r[5] = 0x000e0000u;
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (0u | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29436));
    ctx.r[31] = 0x00007484u;
    sub_0x006df4(ctx);
    ctx.r[5] = (ctx.r[2] & 0x00ffu);
    { bool cond = (ctx.r[5] == 0u); ctx.r[4] = static_cast<uint32_t>(psp::mem_r16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)))); if (cond) { goto L_00749c; } }
    ctx.r[4] = (ctx.r[4] | 0x0010u);
    { bool cond = (0u == 0u); psp::mem_w16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)), ctx.r[4]); if (cond) { goto L_0074a8; } }
L_00749c:;
    ctx.r[5] = (0u + static_cast<uint32_t>(-17));
    ctx.r[4] = (ctx.r[4] & ctx.r[5]);
    psp::mem_w16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)), ctx.r[4]);
L_0074a8:;
    ctx.r[5] = 0x000e0000u;
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (0u | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29452));
    ctx.r[31] = 0x000074bcu;
    sub_0x006df4(ctx);
    ctx.r[5] = (ctx.r[2] & 0x00ffu);
    { bool cond = (ctx.r[5] == 0u); ctx.r[4] = static_cast<uint32_t>(psp::mem_r16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)))); if (cond) { goto L_0074d4; } }
    ctx.r[4] = (ctx.r[4] | 0x0020u);
    { bool cond = (0u == 0u); psp::mem_w16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)), ctx.r[4]); if (cond) { goto L_0074e0; } }
L_0074d4:;
    ctx.r[5] = (0u + static_cast<uint32_t>(-33));
    ctx.r[4] = (ctx.r[4] & ctx.r[5]);
    psp::mem_w16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)), ctx.r[4]);
L_0074e0:;
    ctx.r[5] = 0x000e0000u;
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (0u | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29464));
    ctx.r[31] = 0x000074f4u;
    sub_0x006df4(ctx);
    ctx.r[5] = (ctx.r[2] & 0x00ffu);
    { bool cond = (ctx.r[5] == 0u); ctx.r[4] = static_cast<uint32_t>(psp::mem_r16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)))); if (cond) { goto L_00750c; } }
    ctx.r[4] = (ctx.r[4] | 0x0040u);
    { bool cond = (0u == 0u); psp::mem_w16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)), ctx.r[4]); if (cond) { goto L_007518; } }
L_00750c:;
    ctx.r[5] = (0u + static_cast<uint32_t>(-65));
    ctx.r[4] = (ctx.r[4] & ctx.r[5]);
    psp::mem_w16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)), ctx.r[4]);
L_007518:;
    ctx.r[5] = 0x000e0000u;
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (0u | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29476));
    ctx.r[31] = 0x0000752cu;
    sub_0x006df4(ctx);
    ctx.r[5] = (ctx.r[2] & 0x00ffu);
    { bool cond = (ctx.r[5] == 0u); ctx.r[4] = static_cast<uint32_t>(psp::mem_r16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)))); if (cond) { goto L_007544; } }
    ctx.r[4] = (ctx.r[4] | 0x0080u);
    { bool cond = (0u == 0u); psp::mem_w16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)), ctx.r[4]); if (cond) { goto L_007550; } }
L_007544:;
    ctx.r[5] = (0u + static_cast<uint32_t>(-129));
    ctx.r[4] = (ctx.r[4] & ctx.r[5]);
    psp::mem_w16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)), ctx.r[4]);
L_007550:;
    ctx.r[5] = 0x000e0000u;
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (0u | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29488));
    ctx.r[31] = 0x00007564u;
    sub_0x006df4(ctx);
    ctx.r[5] = (ctx.r[2] & 0x00ffu);
    { bool cond = (ctx.r[5] == 0u); ctx.r[4] = static_cast<uint32_t>(psp::mem_r16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)))); if (cond) { goto L_00757c; } }
    ctx.r[4] = (ctx.r[4] | 0x0100u);
    { bool cond = (0u == 0u); psp::mem_w16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)), ctx.r[4]); if (cond) { goto L_007588; } }
L_00757c:;
    ctx.r[5] = (0u + static_cast<uint32_t>(-257));
    ctx.r[4] = (ctx.r[4] & ctx.r[5]);
    psp::mem_w16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)), ctx.r[4]);
L_007588:;
    ctx.r[5] = 0x000e0000u;
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (0u | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29504));
    ctx.r[31] = 0x0000759cu;
    sub_0x006df4(ctx);
    ctx.r[5] = (ctx.r[2] & 0x00ffu);
    { bool cond = (ctx.r[5] == 0u); ctx.r[4] = static_cast<uint32_t>(psp::mem_r16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)))); if (cond) { goto L_0075b4; } }
    ctx.r[4] = (ctx.r[4] | 0x0200u);
    { bool cond = (0u == 0u); psp::mem_w16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)), ctx.r[4]); if (cond) { goto L_0075c0; } }
L_0075b4:;
    ctx.r[5] = (0u + static_cast<uint32_t>(-513));
    ctx.r[4] = (ctx.r[4] & ctx.r[5]);
    psp::mem_w16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)), ctx.r[4]);
L_0075c0:;
    ctx.r[5] = 0x000e0000u;
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (0u | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29516));
    ctx.r[31] = 0x000075d4u;
    sub_0x006df4(ctx);
    ctx.r[5] = (ctx.r[2] & 0x00ffu);
    { bool cond = (ctx.r[5] == 0u); ctx.r[4] = static_cast<uint32_t>(psp::mem_r16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)))); if (cond) { goto L_0075ec; } }
    ctx.r[4] = (ctx.r[4] | 0x0400u);
    { bool cond = (0u == 0u); psp::mem_w16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)), ctx.r[4]); if (cond) { goto L_0075f8; } }
L_0075ec:;
    ctx.r[5] = (0u + static_cast<uint32_t>(-1025));
    ctx.r[4] = (ctx.r[4] & ctx.r[5]);
    psp::mem_w16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)), ctx.r[4]);
L_0075f8:;
    ctx.r[5] = 0x000e0000u;
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (0u | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29532));
    ctx.r[31] = 0x0000760cu;
    sub_0x006df4(ctx);
    ctx.r[5] = (ctx.r[2] & 0x00ffu);
    { bool cond = (ctx.r[5] == 0u); ctx.r[4] = static_cast<uint32_t>(psp::mem_r16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)))); if (cond) { goto L_007624; } }
    ctx.r[4] = (ctx.r[4] | 0x0800u);
    { bool cond = (0u == 0u); psp::mem_w16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)), ctx.r[4]); if (cond) { goto L_007630; } }
L_007624:;
    ctx.r[5] = (0u + static_cast<uint32_t>(-2049));
    ctx.r[4] = (ctx.r[4] & ctx.r[5]);
    psp::mem_w16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)), ctx.r[4]);
L_007630:;
    ctx.r[5] = 0x000e0000u;
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (0u | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29544));
    ctx.r[31] = 0x00007644u;
    sub_0x006df4(ctx);
    ctx.r[5] = (ctx.r[2] & 0x00ffu);
    { bool cond = (ctx.r[5] == 0u); ctx.r[4] = static_cast<uint32_t>(psp::mem_r16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)))); if (cond) { goto L_00765c; } }
    ctx.r[4] = (ctx.r[4] | 0x1000u);
    { bool cond = (0u == 0u); psp::mem_w16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)), ctx.r[4]); if (cond) { goto L_007668; } }
L_00765c:;
    ctx.r[5] = (0u + static_cast<uint32_t>(-4097));
    ctx.r[4] = (ctx.r[4] & ctx.r[5]);
    psp::mem_w16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)), ctx.r[4]);
L_007668:;
    ctx.r[5] = 0x000e0000u;
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (0u | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29556));
    ctx.r[31] = 0x0000767cu;
    sub_0x006df4(ctx);
    ctx.r[5] = (ctx.r[2] & 0x00ffu);
    { bool cond = (ctx.r[5] == 0u); ctx.r[4] = static_cast<uint32_t>(psp::mem_r16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)))); if (cond) { goto L_007694; } }
    ctx.r[4] = (ctx.r[4] | 0x4000u);
    { bool cond = (0u == 0u); psp::mem_w16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)), ctx.r[4]); if (cond) { goto L_0076a0; } }
L_007694:;
    ctx.r[5] = (0u + static_cast<uint32_t>(-16385));
    ctx.r[4] = (ctx.r[4] & ctx.r[5]);
    psp::mem_w16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)), ctx.r[4]);
L_0076a0:;
    ctx.r[5] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(812)));
    ctx.r[17] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(836)));
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (ctx.r[17] | 0u);
    ctx.r[31] = 0x000076b4u;
    sub_0x007014(ctx);
    ctx.r[5] = 0x000e0000u;
    ctx.r[6] = 0x000e0000u;
    psp::mem_w32(ctx, (ctx.r[19] + static_cast<uint32_t>(2168)), ctx.r[2]);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29572));
    ctx.r[6] = (ctx.r[6] + static_cast<uint32_t>(29580));
    ctx.r[31] = 0x000076d0u;
    sub_0x007014(ctx);
    ctx.r[4] = (ctx.r[2] | 0u);
    ctx.r[31] = 0x000076d8u;
    sub_0x006cb0(ctx);
    ctx.r[5] = 0x000e0000u;
    ctx.r[6] = 0x000e0000u;
    psp::mem_w32(ctx, (ctx.r[19] + static_cast<uint32_t>(2060)), ctx.r[2]);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29584));
    ctx.r[6] = (ctx.r[6] + static_cast<uint32_t>(29596));
    ctx.r[31] = 0x000076f4u;
    sub_0x007014(ctx);
    ctx.r[4] = (ctx.r[2] | 0u);
    ctx.r[31] = 0x000076fcu;
    sub_0x006cb0(ctx);
    ctx.r[5] = 0x000e0000u;
    ctx.r[6] = 0x000e0000u;
    psp::mem_w32(ctx, (ctx.r[19] + static_cast<uint32_t>(2056)), ctx.r[2]);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29604));
    ctx.r[6] = (ctx.r[6] + static_cast<uint32_t>(29612));
    ctx.r[31] = 0x00007718u;
    sub_0x007014(ctx);
    ctx.r[4] = (ctx.r[2] | 0u);
    ctx.r[31] = 0x00007720u;
    sub_0x006cb0(ctx);
    ctx.r[5] = 0x000e0000u;
    psp::mem_w32(ctx, (ctx.r[19] + static_cast<uint32_t>(2064)), ctx.r[2]);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (0u | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29620));
    ctx.r[31] = 0x00007738u;
    Engine_GetConfigParam(ctx);
    ctx.r[5] = 0x000e0000u;
    psp::mem_w32(ctx, (ctx.r[19] + static_cast<uint32_t>(2076)), ctx.r[2]);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (0u | 0x1000u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29628));
    ctx.r[31] = 0x00007750u;
    Engine_GetConfigParam(ctx);
    ctx.r[5] = 0x000e0000u;
    psp::mem_w32(ctx, (ctx.r[19] + static_cast<uint32_t>(2068)), ctx.r[2]);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (0u | 0x0800u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29640));
    ctx.r[31] = 0x00007768u;
    Engine_GetConfigParam(ctx);
    ctx.r[5] = 0x000e0000u;
    psp::mem_w32(ctx, (ctx.r[19] + static_cast<uint32_t>(2072)), ctx.r[2]);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (ctx.r[17] | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29652));
    ctx.r[31] = 0x00007780u;
    sub_0x007014(ctx);
    ctx.r[5] = 0x000e0000u;
    psp::mem_w32(ctx, (ctx.r[19] + static_cast<uint32_t>(2172)), ctx.r[2]);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (ctx.r[17] | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29660));
    ctx.r[31] = 0x00007798u;
    sub_0x007014(ctx);
    ctx.r[5] = 0x000e0000u;
    psp::mem_w32(ctx, (ctx.r[19] + static_cast<uint32_t>(2176)), ctx.r[2]);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (ctx.r[17] | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29676));
    ctx.r[31] = 0x000077b0u;
    sub_0x007014(ctx);
    ctx.r[5] = 0x000e0000u;
    psp::mem_w32(ctx, (ctx.r[19] + static_cast<uint32_t>(2180)), ctx.r[2]);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (ctx.r[17] | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29688));
    ctx.r[31] = 0x000077c8u;
    sub_0x007014(ctx);
    ctx.r[5] = 0x000e0000u;
    psp::mem_w32(ctx, (ctx.r[19] + static_cast<uint32_t>(2184)), ctx.r[2]);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (0u | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29700));
    ctx.r[31] = 0x000077e0u;
    sub_0x006df4(ctx);
    ctx.r[5] = (ctx.r[2] & 0x00ffu);
    { bool cond = (ctx.r[5] == 0u); ctx.r[4] = static_cast<uint32_t>(psp::mem_r16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)))); if (cond) { goto L_0077f8; } }
    ctx.r[4] = (ctx.r[4] | 0x2000u);
    { bool cond = (0u == 0u); psp::mem_w16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)), ctx.r[4]); if (cond) { goto L_007804; } }
L_0077f8:;
    ctx.r[5] = (0u + static_cast<uint32_t>(-8193));
    ctx.r[4] = (ctx.r[4] & ctx.r[5]);
    psp::mem_w16(ctx, (ctx.r[19] + static_cast<uint32_t>(2054)), ctx.r[4]);
L_007804:;
    ctx.r[16] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(828)));
    ctx.r[18] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(824)));
    ctx.r[20] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(820)));
    ctx.r[5] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(832)));
    ctx.r[21] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(816)));
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (0u | 0u);
    ctx.r[31] = 0x00007824u;
    sub_0x006df4(ctx);
    psp::mem_w8(ctx, (ctx.r[19] + static_cast<uint32_t>(2100)), ctx.r[2]);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[5] = (ctx.r[16] | 0u);
    ctx.r[6] = (0u | 0u);
    ctx.r[31] = 0x00007838u;
    sub_0x006df4(ctx);
    psp::mem_w8(ctx, (ctx.r[19] + static_cast<uint32_t>(2101)), ctx.r[2]);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[5] = (ctx.r[18] | 0u);
    ctx.r[6] = (0u | 0u);
    ctx.r[31] = 0x0000784cu;
    sub_0x006df4(ctx);
    ctx.r[5] = 0x000e0000u;
    psp::mem_w8(ctx, (ctx.r[19] + static_cast<uint32_t>(2103)), ctx.r[2]);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (ctx.r[17] | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29720));
    ctx.r[31] = 0x00007864u;
    sub_0x007014(ctx);
    psp::mem_w32(ctx, (ctx.r[19] + static_cast<uint32_t>(2108)), ctx.r[2]);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[5] = (ctx.r[20] | 0u);
    ctx.r[6] = (0u | 0u);
    ctx.r[31] = 0x00007878u;
    sub_0x006df4(ctx);
    ctx.r[5] = 0x000e0000u;
    psp::mem_w8(ctx, (ctx.r[19] + static_cast<uint32_t>(2104)), ctx.r[2]);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (0u | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29732));
    ctx.r[31] = 0x00007890u;
    Engine_GetConfigParam(ctx);
    ctx.r[5] = 0x000e0000u;
    psp::mem_w32(ctx, (ctx.r[19] + static_cast<uint32_t>(2112)), ctx.r[2]);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (0u | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29756));
    ctx.r[31] = 0x000078a8u;
    Engine_GetConfigParam(ctx);
    ctx.r[5] = 0x000e0000u;
    psp::mem_w32(ctx, (ctx.r[19] + static_cast<uint32_t>(2116)), ctx.r[2]);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (0u | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29784));
    ctx.r[31] = 0x000078c0u;
    sub_0x006df4(ctx);
    ctx.r[5] = 0x000e0000u;
    psp::mem_w8(ctx, (ctx.r[19] + static_cast<uint32_t>(2102)), ctx.r[2]);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (0u | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29808));
    ctx.r[31] = 0x000078d8u;
    Engine_GetConfigParam(ctx);
    psp::mem_w32(ctx, (ctx.r[19] + static_cast<uint32_t>(2120)), ctx.r[2]);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[5] = (ctx.r[21] | 0u);
    ctx.r[6] = (0u | 0u);
    ctx.r[31] = 0x000078ecu;
    sub_0x006df4(ctx);
    ctx.r[5] = 0x000e0000u;
    psp::mem_w8(ctx, (ctx.r[19] + static_cast<uint32_t>(2124)), ctx.r[2]);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (0u | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29828));
    ctx.r[31] = 0x00007904u;
    Engine_GetConfigParam(ctx);
    ctx.r[5] = 0x000e0000u;
    ctx.r[6] = 0xbf000000u;
    psp::mem_w32(ctx, (ctx.r[19] + static_cast<uint32_t>(2128)), ctx.r[2]);
    ctx.f[12] = psp::bits_to_f32(ctx.r[6]);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29840));
    ctx.r[31] = 0x00007920u;
    sub_0x006f4c(ctx);
    ctx.r[4] = 0x3d750000u;
    ctx.r[4] = (ctx.r[4] | 0xc28fu);
    ctx.f[12] = psp::bits_to_f32(ctx.r[4]);
    ctx.r[5] = 0x000e0000u;
    psp::mem_wf32(ctx, (ctx.r[19] + static_cast<uint32_t>(2132)), ctx.f[0]);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29852));
    ctx.r[31] = 0x00007940u;
    sub_0x006f4c(ctx);
    ctx.r[16] = 0x00040000u;
    ctx.r[5] = 0x000e0000u;
    psp::mem_wf32(ctx, (ctx.r[19] + static_cast<uint32_t>(2136)), ctx.f[0]);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (ctx.r[16] | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29864));
    ctx.r[31] = 0x0000795cu;
    Engine_GetConfigParam(ctx);
    ctx.r[5] = 0x000e0000u;
    psp::mem_w32(ctx, (ctx.r[19] + static_cast<uint32_t>(2140)), ctx.r[2]);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (ctx.r[16] | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29880));
    ctx.r[31] = 0x00007974u;
    Engine_GetConfigParam(ctx);
    ctx.r[5] = 0x000e0000u;
    psp::mem_w32(ctx, (ctx.r[19] + static_cast<uint32_t>(2144)), ctx.r[2]);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (0u | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29900));
    ctx.r[31] = 0x0000798cu;
    Engine_GetConfigParam(ctx);
    ctx.r[5] = 0x000e0000u;
    psp::mem_w32(ctx, (ctx.r[19] + static_cast<uint32_t>(2148)), ctx.r[2]);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (0u | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29924));
    ctx.r[31] = 0x000079a4u;
    Engine_GetConfigParam(ctx);
    ctx.r[4] = (0u < ctx.r[2] ? 1u : 0u);
    psp::mem_w8(ctx, (ctx.r[19] + static_cast<uint32_t>(2152)), ctx.r[4]);
    ctx.r[5] = 0x000e0000u;
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (0u | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29936));
    ctx.r[31] = 0x000079c0u;
    Engine_GetConfigParam(ctx);
    ctx.r[4] = 0x000e0000u;
    ctx.r[16] = (ctx.r[4] + static_cast<uint32_t>(29964));
    ctx.r[5] = 0x000e0000u;
    psp::mem_w32(ctx, (ctx.r[19] + static_cast<uint32_t>(2156)), ctx.r[2]);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (ctx.r[16] | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29948));
    ctx.r[31] = 0x000079e0u;
    sub_0x007014(ctx);
    ctx.r[5] = 0x000e0000u;
    psp::mem_w32(ctx, (ctx.r[19] + static_cast<uint32_t>(2160)), ctx.r[2]);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (ctx.r[16] | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29972));
    ctx.r[31] = 0x000079f8u;
    sub_0x007014(ctx);
    ctx.r[4] = 0x3f8c0000u;
    ctx.r[4] = (ctx.r[4] | 0xcccdu);
    ctx.f[12] = psp::bits_to_f32(ctx.r[4]);
    ctx.r[5] = 0x000e0000u;
    psp::mem_w32(ctx, (ctx.r[19] + static_cast<uint32_t>(2164)), ctx.r[2]);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29988));
    ctx.r[31] = 0x00007a18u;
    sub_0x006f4c(ctx);
    ctx.r[4] = 0x3fb90000u;
    ctx.r[4] = (ctx.r[4] | 0x999au);
    ctx.f[12] = psp::bits_to_f32(ctx.r[4]);
    ctx.r[5] = 0x000e0000u;
    psp::mem_wf32(ctx, (ctx.r[19] + static_cast<uint32_t>(2088)), ctx.f[0]);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(29996));
    ctx.r[31] = 0x00007a38u;
    sub_0x006f4c(ctx);
    ctx.r[5] = 0x000e0000u;
    ctx.r[6] = 0x3fc00000u;
    psp::mem_wf32(ctx, (ctx.r[19] + static_cast<uint32_t>(2092)), ctx.f[0]);
    ctx.f[12] = psp::bits_to_f32(ctx.r[6]);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(30008));
    ctx.r[31] = 0x00007a54u;
    sub_0x006f4c(ctx);
    ctx.r[5] = 0x000e0000u;
    psp::mem_wf32(ctx, (ctx.r[19] + static_cast<uint32_t>(2096)), ctx.f[0]);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (0u | 0x0080u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(30020));
    ctx.r[31] = 0x00007a6cu;
    Engine_GetConfigParam(ctx);
    ctx.r[5] = 0x000e0000u;
    psp::mem_w16(ctx, (ctx.r[19] + static_cast<uint32_t>(2080)), ctx.r[2]);
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (0u | 0x0001u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(30052));
    ctx.r[31] = 0x00007a84u;
    Engine_GetConfigParam(ctx);
    psp::mem_w8(ctx, (ctx.r[19] + static_cast<uint32_t>(2082)), ctx.r[2]);
    ctx.r[4] = static_cast<uint32_t>(psp::mem_r8(ctx, (ctx.r[19] + static_cast<uint32_t>(2082))));
    { bool cond = (static_cast<int32_t>(ctx.r[4]) <= 0); ctx.r[4] = (static_cast<int32_t>(ctx.r[4]) < 5 ? 1u : 0u); if (cond) { goto L_007a9c; } }
    { bool cond = (ctx.r[4] != 0u); /* nop */ if (cond) { goto L_007aa4; } }
L_007a9c:;
    ctx.r[4] = (0u | 0x0002u);
    psp::mem_w8(ctx, (ctx.r[19] + static_cast<uint32_t>(2082)), ctx.r[4]);
L_007aa4:;
    ctx.r[5] = 0x000e0000u;
    ctx.r[4] = (ctx.r[19] | 0u);
    ctx.r[6] = (ctx.r[17] | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(30084));
    ctx.r[31] = 0x00007ab8u;
    sub_0x007014(ctx);
    ctx.r[16] = (ctx.r[2] | 0u);
    ctx.r[5] = 0x000e0000u;
    ctx.r[4] = (ctx.r[16] | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(30104));
    ctx.r[31] = 0x00007accu;
    sub_0x0cc674(ctx);
    { bool cond = (ctx.r[2] != 0u); /* nop */ if (cond) { goto L_007adc; } }
    { bool cond = (0u == 0u); psp::mem_w8(ctx, (ctx.r[19] + static_cast<uint32_t>(2083)), 0u); if (cond) { goto L_007b08; } }
L_007adc:;
    ctx.r[5] = 0x000e0000u;
    ctx.r[4] = (ctx.r[16] | 0u);
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(30112));
    ctx.r[31] = 0x00007aecu;
    sub_0x0cc674(ctx);
    { bool cond = (ctx.r[2] != 0u); /* nop */ if (cond) { goto L_007b00; } }
    ctx.r[4] = (0u | 0x0001u);
    { bool cond = (0u == 0u); psp::mem_w8(ctx, (ctx.r[19] + static_cast<uint32_t>(2083)), ctx.r[4]); if (cond) { goto L_007b08; } }
L_007b00:;
    ctx.r[4] = (0u | 0x0002u);
    psp::mem_w8(ctx, (ctx.r[19] + static_cast<uint32_t>(2083)), ctx.r[4]);
L_007b08:;
    /* nop */
    ctx.r[31] = 0x00007b10u;
    PSPFile_Close(ctx);
    ctx.r[2] = (ctx.r[19] | 0u);
    ctx.r[16] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(844)));
    ctx.r[17] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(848)));
    ctx.r[18] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(852)));
    ctx.r[19] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(856)));
    ctx.r[20] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(860)));
    ctx.r[21] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(864)));
    ctx.r[22] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(868)));
    ctx.r[23] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(872)));
    ctx.r[30] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(876)));
    ctx.r[31] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(880)));
    ctx.r[29] = (ctx.r[29] + static_cast<uint32_t>(896));
    return;
}

// 0x0203d4 (200 bytes)
void Anim_SetSpeed(psp::PspCpuContext& ctx) {
    ctx.r[29] = (ctx.r[29] + static_cast<uint32_t>(-32));
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(20)), ctx.r[16]);
    ctx.r[16] = (ctx.r[4] | 0u);
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(24)), ctx.r[17]);
    ctx.r[17] = psp::mem_r32(ctx, (ctx.r[5] + static_cast<uint32_t>(0)));
    ctx.r[4] = 0x00090000u;
    psp::mem_wf32(ctx, (ctx.r[29] + static_cast<uint32_t>(16)), ctx.f[20]);
    ctx.f[20] = psp::mem_rf32(ctx, (ctx.r[5] + static_cast<uint32_t>(4)));
    ctx.r[4] = (ctx.r[4] + static_cast<uint32_t>(2232));
    ctx.r[4] = psp::mem_r32(ctx, (ctx.r[4] + static_cast<uint32_t>(136)));
    ctx.r[5] = static_cast<uint32_t>(psp::mem_r8(ctx, (ctx.r[4] + static_cast<uint32_t>(2152))));
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(28)), ctx.r[31]);
    { bool cond = (ctx.r[5] == 0u); /* nop */ if (cond) { goto L_020414; } }
    { bool cond = (ctx.r[17] == 0u); /* nop */ if (cond) { goto L_020484; } }
L_020414:;
    ctx.r[5] = static_cast<uint32_t>(psp::mem_r8(ctx, (ctx.r[4] + static_cast<uint32_t>(2152))));
    { bool cond = (ctx.r[5] == 0u); /* nop */ if (cond) { goto L_02042c; } }
    ctx.r[5] = psp::mem_r32(ctx, (ctx.r[16] + static_cast<uint32_t>(660)));
    { bool cond = (ctx.r[5] == 0u); /* nop */ if (cond) { goto L_020484; } }
L_02042c:;
    ctx.r[4] = static_cast<uint32_t>(psp::mem_r8(ctx, (ctx.r[4] + static_cast<uint32_t>(2152))));
    { bool cond = (ctx.r[4] == 0u); /* nop */ if (cond) { goto L_02044c; } }
    ctx.r[4] = psp::mem_r32(ctx, (ctx.r[16] + static_cast<uint32_t>(660)));
    ctx.r[5] = (ctx.r[17] | 0u);
    ctx.r[31] = 0x00020444u;
    sub_0x06641c(ctx);
    { bool cond = (ctx.r[2] == 0u); /* nop */ if (cond) { goto L_020484; } }
L_02044c:;
    ctx.r[4] = psp::mem_r32(ctx, (ctx.r[16] + static_cast<uint32_t>(660)));
    ctx.r[5] = (ctx.r[17] | 0u);
    ctx.r[31] = 0x00020458u;
    sub_0x066468(ctx);
    ctx.r[4] = (ctx.r[2] | 0u);
    { bool cond = (ctx.r[4] == 0u); /* nop */ if (cond) { goto L_02046c; } }
    { bool cond = (0u == 0u); psp::mem_wf32(ctx, (ctx.r[4] + static_cast<uint32_t>(36)), ctx.f[20]); if (cond) { goto L_020484; } }
L_02046c:;
    ctx.r[4] = psp::mem_r32(ctx, (ctx.r[16] + static_cast<uint32_t>(456)));
    ctx.r[6] = (ctx.r[17] | 0u);
    ctx.r[5] = psp::mem_r32(ctx, (ctx.r[4] + static_cast<uint32_t>(4)));
    ctx.r[4] = 0x000e0000u;
    ctx.r[4] = (ctx.r[4] + static_cast<uint32_t>(30624));
    ctx.r[31] = 0x00020484u;
    sub_0x0c9fe4(ctx);
L_020484:;
    ctx.f[20] = psp::mem_rf32(ctx, (ctx.r[29] + static_cast<uint32_t>(16)));
    ctx.r[16] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(20)));
    ctx.r[17] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(24)));
    ctx.r[31] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(28)));
    ctx.r[29] = (ctx.r[29] + static_cast<uint32_t>(32));
    return;
}

// 0x020e44 (164 bytes)
void Bone_FindByName(psp::PspCpuContext& ctx) {
    ctx.r[29] = (ctx.r[29] + static_cast<uint32_t>(-48));
    ctx.r[5] = 0x00090000u;
    ctx.r[5] = (ctx.r[5] + static_cast<uint32_t>(2232));
    ctx.r[5] = psp::mem_r32(ctx, (ctx.r[5] + static_cast<uint32_t>(136)));
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(24)), ctx.r[18]);
    ctx.r[18] = psp::mem_r32(ctx, (ctx.r[4] + static_cast<uint32_t>(660)));
    ctx.r[5] = static_cast<uint32_t>(psp::mem_r8(ctx, (ctx.r[5] + static_cast<uint32_t>(2152))));
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(16)), ctx.r[16]);
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(20)), ctx.r[17]);
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(28)), ctx.r[19]);
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(32)), ctx.r[20]);
    psp::mem_w32(ctx, (ctx.r[29] + static_cast<uint32_t>(36)), ctx.r[31]);
    { bool cond = (ctx.r[5] == 0u); ctx.r[16] = (ctx.r[4] | 0u); if (cond) { goto L_020e84; } }
    { bool cond = (ctx.r[18] == 0u); /* nop */ if (cond) { goto L_020ec8; } }
L_020e84:;
    ctx.r[18] = psp::mem_r32(ctx, (ctx.r[18] + static_cast<uint32_t>(32)));
    ctx.r[17] = (0u | 0x0000u);
    ctx.r[4] = (ctx.r[17] < ctx.r[18] ? 1u : 0u);
    { bool cond = (ctx.r[4] == 0u); ctx.r[20] = 0x000e0000u; if (cond) { goto L_020ec8; } }
    ctx.r[19] = (0u | 0x0000u);
    ctx.r[20] = (ctx.r[20] + static_cast<uint32_t>(30708));
L_020ea0:;
    ctx.r[4] = psp::mem_r32(ctx, (ctx.r[16] + static_cast<uint32_t>(660)));
    ctx.r[5] = psp::mem_r32(ctx, (ctx.r[4] + static_cast<uint32_t>(4)));
    ctx.r[4] = (ctx.r[20] | 0u);
    ctx.r[5] = psp::mem_r32(ctx, (ctx.r[5] + static_cast<uint32_t>(8)));
    ctx.r[5] = (ctx.r[5] + ctx.r[19]);
    ctx.r[31] = 0x00020eb8u;
    sub_0x0c9fe4(ctx);
    ctx.r[17] = (ctx.r[17] + static_cast<uint32_t>(1));
    ctx.r[4] = (ctx.r[17] < ctx.r[18] ? 1u : 0u);
    { bool cond = (ctx.r[4] != 0u); ctx.r[19] = (ctx.r[19] + static_cast<uint32_t>(64)); if (cond) { goto L_020ea0; } }
L_020ec8:;
    ctx.r[16] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(16)));
    ctx.r[17] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(20)));
    ctx.r[18] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(24)));
    ctx.r[19] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(28)));
    ctx.r[20] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(32)));
    ctx.r[31] = psp::mem_r32(ctx, (ctx.r[29] + static_cast<uint32_t>(36)));
    ctx.r[29] = (ctx.r[29] + static_cast<uint32_t>(48));
    return;
}

} // namespace psp_recomp
