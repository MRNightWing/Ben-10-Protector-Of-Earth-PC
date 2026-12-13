#pragma once
#include "psp_cpu.h"

namespace psp_recomp {
void Engine_GetConfigParam(psp::PspCpuContext& ctx);
void Engine_MemAlloc(psp::PspCpuContext& ctx);
void Engine_WaitVblank(psp::PspCpuContext& ctx);
void Engine_LoadStartLevel(psp::PspCpuContext& ctx);
void Anim_SetSpeed(psp::PspCpuContext& ctx);
void Bone_FindByName(psp::PspCpuContext& ctx);
} // namespace psp_recomp
