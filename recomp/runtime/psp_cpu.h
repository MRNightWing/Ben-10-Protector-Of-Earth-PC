#pragma once

#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <stdexcept>

namespace psp {

struct PspCpuContext {
    uint32_t r[32]{};
    uint32_t hi = 0;
    uint32_t lo = 0;
    uint32_t pc = 0;

    float f[32]{};
    uint32_t fcr31 = 0;

    uint8_t* mem = nullptr;
    uint32_t mem_base = 0;
    uint32_t mem_size = 0;

    void (*stub_handler)(PspCpuContext& ctx, uint32_t stub_addr) = nullptr;
    void (*indirect_call_handler)(PspCpuContext& ctx, uint32_t target_addr) = nullptr;
    void (*unhandled_insn_handler)(PspCpuContext& ctx, uint32_t pc, uint32_t word) = nullptr;

    bool fp_cond() const { return ((fcr31 >> 23) & 1u) != 0; }
    void set_fp_cond(bool c) {
        if (c) fcr31 |= (1u << 23);
        else   fcr31 &= ~(1u << 23);
    }

    uint32_t translate(uint32_t addr, uint32_t access_size) const {
        uint32_t off = (addr >= mem_base) ? (addr - mem_base) : (addr & 0x1FFFFFFFu);
        if (!mem || off > mem_size || access_size > (mem_size - off)) {
            throw std::out_of_range("PSP guest memory access out of bounds");
        }
        return off;
    }
};

// --- Scalar Memory Helpers (Little-Endian) ---

inline uint8_t mem_r8(const PspCpuContext& ctx, uint32_t addr) {
    return ctx.mem[ctx.translate(addr, 1)];
}

inline int32_t mem_r8s(const PspCpuContext& ctx, uint32_t addr) {
    return static_cast<int32_t>(static_cast<int8_t>(mem_r8(ctx, addr)));
}

inline uint16_t mem_r16(const PspCpuContext& ctx, uint32_t addr) {
    uint16_t v = 0;
    std::memcpy(&v, ctx.mem + ctx.translate(addr, 2), sizeof(v));
    return v;
}

inline int32_t mem_r16s(const PspCpuContext& ctx, uint32_t addr) {
    return static_cast<int32_t>(static_cast<int16_t>(mem_r16(ctx, addr)));
}

inline uint32_t mem_r32(const PspCpuContext& ctx, uint32_t addr) {
    uint32_t v = 0;
    std::memcpy(&v, ctx.mem + ctx.translate(addr, 4), sizeof(v));
    return v;
}

inline float mem_rf32(const PspCpuContext& ctx, uint32_t addr) {
    return std::bit_cast<float>(mem_r32(ctx, addr));
}

inline void mem_w8(PspCpuContext& ctx, uint32_t addr, uint32_t val) {
    ctx.mem[ctx.translate(addr, 1)] = static_cast<uint8_t>(val);
}

inline void mem_w16(PspCpuContext& ctx, uint32_t addr, uint32_t val) {
    uint16_t v = static_cast<uint16_t>(val);
    std::memcpy(ctx.mem + ctx.translate(addr, 2), &v, sizeof(v));
}

inline void mem_w32(PspCpuContext& ctx, uint32_t addr, uint32_t val) {
    std::memcpy(ctx.mem + ctx.translate(addr, 4), &val, sizeof(val));
}

inline void mem_wf32(PspCpuContext& ctx, uint32_t addr, float val) {
    mem_w32(ctx, addr, std::bit_cast<uint32_t>(val));
}

// --- Unaligned MIPS Load/Store Helpers (Little-Endian) ---

inline uint32_t mem_lwl(const PspCpuContext& ctx, uint32_t addr, uint32_t reg_val) {
    uint32_t aligned = addr & ~3u;
    uint32_t mem_val = mem_r32(ctx, aligned);
    switch (addr & 3u) {
        case 0: return (reg_val & 0x00FFFFFFu) | (mem_val << 24);
        case 1: return (reg_val & 0x0000FFFFu) | (mem_val << 16);
        case 2: return (reg_val & 0x000000FFu) | (mem_val << 8);
        case 3: return mem_val;
    }
    return reg_val;
}

inline uint32_t mem_lwr(const PspCpuContext& ctx, uint32_t addr, uint32_t reg_val) {
    uint32_t aligned = addr & ~3u;
    uint32_t mem_val = mem_r32(ctx, aligned);
    switch (addr & 3u) {
        case 0: return mem_val;
        case 1: return (reg_val & 0xFF000000u) | (mem_val >> 8);
        case 2: return (reg_val & 0xFFFF0000u) | (mem_val >> 16);
        case 3: return (reg_val & 0xFFFFFF00u) | (mem_val >> 24);
    }
    return reg_val;
}

inline void mem_swl(PspCpuContext& ctx, uint32_t addr, uint32_t reg_val) {
    uint32_t aligned = addr & ~3u;
    uint32_t cur = mem_r32(ctx, aligned);
    switch (addr & 3u) {
        case 0: mem_w32(ctx, aligned, (cur & 0xFFFFFF00u) | (reg_val >> 24)); break;
        case 1: mem_w32(ctx, aligned, (cur & 0xFFFF0000u) | (reg_val >> 16)); break;
        case 2: mem_w32(ctx, aligned, (cur & 0xFF000000u) | (reg_val >> 8));  break;
        case 3: mem_w32(ctx, aligned, reg_val); break;
    }
}

inline void mem_swr(PspCpuContext& ctx, uint32_t addr, uint32_t reg_val) {
    uint32_t aligned = addr & ~3u;
    uint32_t cur = mem_r32(ctx, aligned);
    switch (addr & 3u) {
        case 0: mem_w32(ctx, aligned, reg_val); break;
        case 1: mem_w32(ctx, aligned, (cur & 0x000000FFu) | (reg_val << 8));  break;
        case 2: mem_w32(ctx, aligned, (cur & 0x0000FFFFu) | (reg_val << 16)); break;
        case 3: mem_w32(ctx, aligned, (cur & 0x00FFFFFFu) | (reg_val << 24)); break;
    }
}

// --- Arithmetic & Bit Manipulation Helpers ---

inline void mul_s32(PspCpuContext& ctx, uint32_t a, uint32_t b) {
    int64_t prod = static_cast<int64_t>(static_cast<int32_t>(a)) *
                   static_cast<int64_t>(static_cast<int32_t>(b));
    ctx.lo = static_cast<uint32_t>(prod & 0xFFFFFFFFull);
    ctx.hi = static_cast<uint32_t>((static_cast<uint64_t>(prod) >> 32) & 0xFFFFFFFFull);
}

inline void mul_u32(PspCpuContext& ctx, uint32_t a, uint32_t b) {
    uint64_t prod = static_cast<uint64_t>(a) * static_cast<uint64_t>(b);
    ctx.lo = static_cast<uint32_t>(prod & 0xFFFFFFFFull);
    ctx.hi = static_cast<uint32_t>((prod >> 32) & 0xFFFFFFFFull);
}

inline void div_s32(PspCpuContext& ctx, uint32_t a, uint32_t b) {
    int32_t sa = static_cast<int32_t>(a);
    int32_t sb = static_cast<int32_t>(b);
    if (sb == 0) return;
    if (sa == INT32_MIN && sb == -1) {
        ctx.lo = static_cast<uint32_t>(INT32_MIN);
        ctx.hi = 0;
        return;
    }
    ctx.lo = static_cast<uint32_t>(sa / sb);
    ctx.hi = static_cast<uint32_t>(sa % sb);
}

inline void div_u32(PspCpuContext& ctx, uint32_t a, uint32_t b) {
    if (b == 0) return;
    ctx.lo = a / b;
    ctx.hi = a % b;
}

inline uint32_t clz32(uint32_t v) {
    return static_cast<uint32_t>(std::countl_zero(v));
}

inline uint32_t rotr32(uint32_t v, uint32_t sa) {
    return std::rotr(v, static_cast<int>(sa & 31u));
}

inline uint32_t bit_extract(uint32_t v, uint32_t pos, uint32_t size) {
    uint32_t mask = (size >= 32) ? 0xFFFFFFFFu : ((1u << size) - 1u);
    return (v >> pos) & mask;
}

inline uint32_t bit_insert(uint32_t dst, uint32_t src, uint32_t pos, uint32_t size) {
    uint32_t mask = (size >= 32) ? 0xFFFFFFFFu : ((1u << size) - 1u);
    return (dst & ~(mask << pos)) | ((src & mask) << pos);
}

inline uint32_t f32_to_bits(float v) { return std::bit_cast<uint32_t>(v); }
inline float bits_to_f32(uint32_t v) { return std::bit_cast<float>(v); }

// --- Control Flow / Runtime Hooks ---

inline void call_stub(PspCpuContext& ctx, uint32_t stub_addr) {
    if (ctx.stub_handler) {
        ctx.stub_handler(ctx, stub_addr);
    }
}

inline void call_indirect(PspCpuContext& ctx, uint32_t target_addr) {
    if (ctx.indirect_call_handler) {
        ctx.indirect_call_handler(ctx, target_addr);
    }
}

inline void unhandled_insn(PspCpuContext& ctx, uint32_t pc, uint32_t word) {
    if (ctx.unhandled_insn_handler) {
        ctx.unhandled_insn_handler(ctx, pc, word);
    }
}

} // namespace psp
