#!/usr/bin/env python3
"""
Static MIPS Allegrex -> C++20 lifter for Ben 10: Protector of Earth (PSP).
Consumes recomp/ben10_psp_manifest.toml and game_files/EBOOT.ELF using Python stdlib only.
"""

from __future__ import annotations

import argparse
import re
import struct
import tomllib
from pathlib import Path

GPR_NAMES = [
    "zero", "at", "v0", "v1", "a0", "a1", "a2", "a3",
    "t0", "t1", "t2", "t3", "t4", "t5", "t6", "t7",
    "s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7",
    "t8", "t9", "k0", "k1", "gp", "sp", "fp", "ra",
]


def s16(imm: int) -> int:
    return imm - 0x10000 if (imm & 0x8000) else imm


def sanitize_ident(name: str) -> str:
    clean = re.sub(r"[^0-9A-Za-z_]", "_", name)
    if not clean or clean[0].isdigit():
        clean = "fn_" + clean
    return clean


def r_read(reg: int) -> str:
    return "0u" if reg == 0 else f"ctx.r[{reg}]"


def r_read_s(reg: int) -> str:
    return "0" if reg == 0 else f"static_cast<int32_t>(ctx.r[{reg}])"


def r_write(reg: int, expr: str) -> str:
    if reg == 0:
        return f"(void)({expr});"
    return f"ctx.r[{reg}] = {expr};"


def f_read(reg: int) -> str:
    return f"ctx.f[{reg}]"


def f_write(reg: int, expr: str) -> str:
    return f"ctx.f[{reg}] = {expr};"


class Manifest:
    def __init__(self, manifest_path: Path):
        with manifest_path.open("rb") as f:
            self.raw = tomllib.load(f)

        self.elf_path = Path(self.raw["binary"]["path"])
        if not self.elf_path.is_absolute():
            # Resolve relative to repo root if manifest is in recomp/
            candidate = manifest_path.parent.parent / self.elf_path
            if candidate.exists():
                self.elf_path = candidate

        self.text_vaddr = 0
        self.text_offset = 0
        self.text_size = 0
        for sec in self.raw["sections"]:
            if sec["name"] == ".text":
                self.text_vaddr = int(sec["vaddr"], 16)
                self.text_offset = int(sec["file_offset"], 16)
                self.text_size = int(sec["size"], 16)
                break

        self.elf_bytes = self.elf_path.read_bytes()
        self.text_bytes = self.elf_bytes[self.text_offset : self.text_offset + self.text_size]

        self.functions: dict[int, tuple[str, int]] = {}
        self.name_to_addr: dict[str, int] = {}
        for addr_hex, info in self.raw["functions"].items():
            addr = int(addr_hex, 16)
            name = sanitize_ident(info["name"])
            size = int(info["size"])
            self.functions[addr] = (name, size)
            self.name_to_addr[info["name"]] = addr
            self.name_to_addr[name] = addr

        self.stubs: dict[int, tuple[str, str]] = {}
        self.stub_nids: dict[int, int] = {}
        for lib_name, entries in self.raw.get("stubs", {}).items():
            for addr_hex, info in entries.items():
                addr = int(addr_hex, 16)
                self.stubs[addr] = (lib_name, info.get("name", f"stub_{addr:06x}"))
                nid_str = info.get("nid", "0x0")
                self.stub_nids[addr] = int(nid_str, 16) if isinstance(nid_str, str) else int(nid_str)

    def read_word(self, addr: int) -> int:
        off = addr - self.text_vaddr
        if off < 0 or off + 4 > len(self.text_bytes):
            return 0
        return struct.unpack_from("<I", self.text_bytes, off)[0]

    def resolve_func_arg(self, arg: str) -> int:
        if arg in self.name_to_addr:
            return self.name_to_addr[arg]
        addr = int(arg, 16) if arg.startswith("0x") else int(arg)
        if addr not in self.functions:
            raise KeyError(f"Function not found in manifest: {arg}")
        return addr


def decode_simple_insn(pc: int, word: int) -> tuple[str | None, str]:
    """
    Decode non-branch/non-jump MIPS Allegrex instructions into a C++ statement.
    Returns (cpp_stmt, mnemonic) or (None, reason) if unhandled or control-flow.
    """
    if word == 0:
        return "/* nop */", "nop"

    op = (word >> 26) & 0x3F
    rs = (word >> 21) & 0x1F
    rt = (word >> 16) & 0x1F
    rd = (word >> 11) & 0x1F
    sa = (word >> 6) & 0x1F
    funct = word & 0x3F
    imm = word & 0xFFFF
    simm = s16(imm)

    if op == 0:  # SPECIAL
        if funct == 0x00:  # sll
            return r_write(rd, f"({r_read(rt)} << {sa})"), "sll"
        if funct == 0x02:  # srl / rotr
            if rs & 1:
                return r_write(rd, f"psp::rotr32({r_read(rt)}, {sa}u)"), "rotr"
            return r_write(rd, f"({r_read(rt)} >> {sa})"), "srl"
        if funct == 0x03:  # sra
            return r_write(rd, f"static_cast<uint32_t>({r_read_s(rt)} >> {sa})"), "sra"
        if funct == 0x04:  # sllv
            return r_write(rd, f"({r_read(rt)} << ({r_read(rs)} & 31u))"), "sllv"
        if funct == 0x06:  # srlv / rotrv
            if sa & 1:
                return r_write(rd, f"psp::rotr32({r_read(rt)}, {r_read(rs)})"), "rotrv"
            return r_write(rd, f"({r_read(rt)} >> ({r_read(rs)} & 31u))"), "srlv"
        if funct == 0x07:  # srav
            return r_write(rd, f"static_cast<uint32_t>({r_read_s(rt)} >> ({r_read(rs)} & 31u))"), "srav"
        if funct == 0x0A:  # movz
            return f"if ({r_read(rt)} == 0u) {{ {r_write(rd, r_read(rs))} }}", "movz"
        if funct == 0x0B:  # movn
            return f"if ({r_read(rt)} != 0u) {{ {r_write(rd, r_read(rs))} }}", "movn"
        if funct == 0x0D:  # break
            return f"psp::unhandled_insn(ctx, 0x{pc:06x}u, 0x{word:08x}u); /* break */", "break"
        if funct == 0x0F:  # sync
            return "/* sync */", "sync"
        if funct == 0x10:  # mfhi
            return r_write(rd, "ctx.hi"), "mfhi"
        if funct == 0x11:  # mthi
            return f"ctx.hi = {r_read(rs)};", "mthi"
        if funct == 0x12:  # mflo
            return r_write(rd, "ctx.lo"), "mflo"
        if funct == 0x13:  # mtlo
            return f"ctx.lo = {r_read(rs)};", "mtlo"
        if funct == 0x16:  # clz (Allegrex)
            return r_write(rd, f"psp::clz32({r_read(rs)})"), "clz"
        if funct == 0x17:  # clo (Allegrex)
            return r_write(rd, f"psp::clz32(~{r_read(rs)})"), "clo"
        if funct == 0x18:  # mult
            return f"psp::mul_s32(ctx, {r_read(rs)}, {r_read(rt)});", "mult"
        if funct == 0x19:  # multu
            return f"psp::mul_u32(ctx, {r_read(rs)}, {r_read(rt)});", "multu"
        if funct == 0x1A:  # div
            return f"psp::div_s32(ctx, {r_read(rs)}, {r_read(rt)});", "div"
        if funct == 0x1B:  # divu
            return f"psp::div_u32(ctx, {r_read(rs)}, {r_read(rt)});", "divu"
        if funct in (0x20, 0x21):  # add / addu
            return r_write(rd, f"({r_read(rs)} + {r_read(rt)})"), "addu"
        if funct in (0x22, 0x23):  # sub / subu
            return r_write(rd, f"({r_read(rs)} - {r_read(rt)})"), "subu"
        if funct == 0x24:  # and
            return r_write(rd, f"({r_read(rs)} & {r_read(rt)})"), "and"
        if funct == 0x25:  # or
            return r_write(rd, f"({r_read(rs)} | {r_read(rt)})"), "or"
        if funct == 0x26:  # xor
            return r_write(rd, f"({r_read(rs)} ^ {r_read(rt)})"), "xor"
        if funct == 0x27:  # nor
            return r_write(rd, f"(~({r_read(rs)} | {r_read(rt)}))"), "nor"
        if funct == 0x2A:  # slt
            return r_write(rd, f"({r_read_s(rs)} < {r_read_s(rt)} ? 1u : 0u)"), "slt"
        if funct == 0x2B:  # sltu
            return r_write(rd, f"({r_read(rs)} < {r_read(rt)} ? 1u : 0u)"), "sltu"
        if funct == 0x2C:  # max (Allegrex)
            return r_write(rd, f"static_cast<uint32_t>(std::max({r_read_s(rs)}, {r_read_s(rt)}))"), "max"
        if funct == 0x2D:  # min (Allegrex)
            return r_write(rd, f"static_cast<uint32_t>(std::min({r_read_s(rs)}, {r_read_s(rt)}))"), "min"
        return None, f"special_{funct:02x}"

    if op in (0x08, 0x09):  # addi / addiu
        return r_write(rt, f"({r_read(rs)} + static_cast<uint32_t>({simm}))"), "addiu"
    if op == 0x0A:  # slti
        return r_write(rt, f"({r_read_s(rs)} < {simm} ? 1u : 0u)"), "slti"
    if op == 0x0B:  # sltiu
        return r_write(rt, f"({r_read(rs)} < static_cast<uint32_t>({simm}) ? 1u : 0u)"), "sltiu"
    if op == 0x0C:  # andi
        return r_write(rt, f"({r_read(rs)} & 0x{imm:04x}u)"), "andi"
    if op == 0x0D:  # ori
        return r_write(rt, f"({r_read(rs)} | 0x{imm:04x}u)"), "ori"
    if op == 0x0E:  # xori
        return r_write(rt, f"({r_read(rs)} ^ 0x{imm:04x}u)"), "xori"
    if op == 0x0F:  # lui
        return r_write(rt, f"0x{(imm << 16):08x}u"), "lui"

    if op == 0x1F:  # SPECIAL3
        if funct == 0x00:  # ext
            pos = sa
            size = rd + 1
            return r_write(rt, f"psp::bit_extract({r_read(rs)}, {pos}u, {size}u)"), "ext"
        if funct == 0x04:  # ins
            pos = sa
            size = rd - sa + 1
            return r_write(rt, f"psp::bit_insert({r_read(rt)}, {r_read(rs)}, {pos}u, {size}u)"), "ins"
        if funct == 0x20:  # bshfl
            if sa == 0x10:  # seb
                return r_write(rd, f"static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>({r_read(rt)})))"), "seb"
            if sa == 0x18:  # seh
                return r_write(rd, f"static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>({r_read(rt)})))"), "seh"
            if sa == 0x02:  # wsbh
                return r_write(rd, f"((({r_read(rt)} & 0x00FF00FFu) << 8) | (({r_read(rt)} & 0xFF00FF00u) >> 8))"), "wsbh"
            if sa == 0x03:  # wsbw
                return r_write(rd, f"std::byteswap({r_read(rt)})"), "wsbw"
        return None, f"special3_{funct:02x}"

    # Loads & Stores
    ea = f"({r_read(rs)} + static_cast<uint32_t>({simm}))"
    if op == 0x20:  # lb
        return r_write(rt, f"static_cast<uint32_t>(psp::mem_r8s(ctx, {ea}))"), "lb"
    if op == 0x21:  # lh
        return r_write(rt, f"static_cast<uint32_t>(psp::mem_r16s(ctx, {ea}))"), "lh"
    if op == 0x22:  # lwl
        return r_write(rt, f"psp::mem_lwl(ctx, {ea}, {r_read(rt)})"), "lwl"
    if op == 0x23:  # lw
        return r_write(rt, f"psp::mem_r32(ctx, {ea})"), "lw"
    if op == 0x24:  # lbu
        return r_write(rt, f"static_cast<uint32_t>(psp::mem_r8(ctx, {ea}))"), "lbu"
    if op == 0x25:  # lhu
        return r_write(rt, f"static_cast<uint32_t>(psp::mem_r16(ctx, {ea}))"), "lhu"
    if op == 0x26:  # lwr
        return r_write(rt, f"psp::mem_lwr(ctx, {ea}, {r_read(rt)})"), "lwr"
    if op == 0x28:  # sb
        return f"psp::mem_w8(ctx, {ea}, {r_read(rt)});", "sb"
    if op == 0x29:  # sh
        return f"psp::mem_w16(ctx, {ea}, {r_read(rt)});", "sh"
    if op == 0x2A:  # swl
        return f"psp::mem_swl(ctx, {ea}, {r_read(rt)});", "swl"
    if op == 0x2B:  # sw
        return f"psp::mem_w32(ctx, {ea}, {r_read(rt)});", "sw"
    if op == 0x2E:  # swr
        return f"psp::mem_swr(ctx, {ea}, {r_read(rt)});", "swr"
    if op == 0x2F:  # cache
        return "/* cache */", "cache"
    if op == 0x31:  # lwc1
        return f_write(rt, f"psp::mem_rf32(ctx, {ea})"), "lwc1"
    if op == 0x39:  # swc1
        return f"psp::mem_wf32(ctx, {ea}, {f_read(rt)});", "swc1"

    # COP1 (FPU)
    if op == 0x11:
        fs = rd
        ft = rt
        fd = sa
        if rs == 0x00:  # mfc1
            return r_write(rt, f"psp::f32_to_bits({f_read(fs)})"), "mfc1"
        if rs == 0x02:  # cfc1
            return r_write(rt, "ctx.fcr31" if fs == 31 else "0u"), "cfc1"
        if rs == 0x04:  # mtc1
            return f_write(fs, f"psp::bits_to_f32({r_read(rt)})"), "mtc1"
        if rs == 0x06:  # ctc1
            return f"if ({fs} == 31) ctx.fcr31 = {r_read(rt)};", "ctc1"
        if rs == 0x10:  # fmt.s
            if funct == 0x00: return f_write(fd, f"({f_read(fs)} + {f_read(ft)})"), "add.s"
            if funct == 0x01: return f_write(fd, f"({f_read(fs)} - {f_read(ft)})"), "sub.s"
            if funct == 0x02: return f_write(fd, f"({f_read(fs)} * {f_read(ft)})"), "mul.s"
            if funct == 0x03: return f_write(fd, f"({f_read(fs)} / {f_read(ft)})"), "div.s"
            if funct == 0x04: return f_write(fd, f"std::sqrt({f_read(fs)})"), "sqrt.s"
            if funct == 0x05: return f_write(fd, f"std::fabs({f_read(fs)})"), "abs.s"
            if funct == 0x06: return f_write(fd, f_read(fs)), "mov.s"
            if funct == 0x07: return f_write(fd, f"(-{f_read(fs)})"), "neg.s"
            if funct == 0x0C: return f_write(fd, f"psp::bits_to_f32(static_cast<uint32_t>(static_cast<int32_t>(std::nearbyint({f_read(fs)}))))"), "round.w.s"
            if funct == 0x0D: return f_write(fd, f"psp::bits_to_f32(static_cast<uint32_t>(static_cast<int32_t>(std::trunc({f_read(fs)}))))"), "trunc.w.s"
            if funct == 0x0E: return f_write(fd, f"psp::bits_to_f32(static_cast<uint32_t>(static_cast<int32_t>(std::ceil({f_read(fs)}))))"), "ceil.w.s"
            if funct == 0x0F: return f_write(fd, f"psp::bits_to_f32(static_cast<uint32_t>(static_cast<int32_t>(std::floor({f_read(fs)}))))"), "floor.w.s"
            if funct == 0x24: return f_write(fd, f"psp::bits_to_f32(static_cast<uint32_t>(static_cast<int32_t>({f_read(fs)})))"), "cvt.w.s"
            if funct == 0x32: return f"ctx.set_fp_cond({f_read(fs)} == {f_read(ft)});", "c.eq.s"
            if funct == 0x3C: return f"ctx.set_fp_cond({f_read(fs)} < {f_read(ft)});", "c.lt.s"
            if funct == 0x3E: return f"ctx.set_fp_cond({f_read(fs)} <= {f_read(ft)});", "c.le.s"
            return None, f"cop1_s_{funct:02x}"
        if rs == 0x14:  # fmt.w
            if funct == 0x20:  # cvt.s.w
                return f_write(fd, f"static_cast<float>(static_cast<int32_t>(psp::f32_to_bits({f_read(fs)})))"), "cvt.s.w"
            return None, f"cop1_w_{funct:02x}"
        return None, f"cop1_{rs:02x}"

    return None, f"op_{op:02x}"


def is_control_flow(word: int) -> tuple[str, int] | None:
    """
    If word is a branch/jump, return (kind, target_addr_or_reg).
    """
    op = (word >> 26) & 0x3F
    rs = (word >> 21) & 0x1F
    rt = (word >> 16) & 0x1F
    funct = word & 0x3F
    imm = word & 0xFFFF
    simm = s16(imm)

    if op == 0 and funct == 0x08:  # jr
        return ("jr", rs)
    if op == 0 and funct == 0x09:  # jalr
        return ("jalr", rs)
    if op == 0x02:  # j
        return ("j", (word & 0x03FFFFFF) << 2)
    if op == 0x03:  # jal
        return ("jal", (word & 0x03FFFFFF) << 2)
    if op in (0x04, 0x05, 0x06, 0x07, 0x14, 0x15, 0x16, 0x17):
        return ("branch", simm)
    if op == 0x01 and rt in (0, 1, 2, 3, 16, 17):
        return ("branch", simm)
    if op == 0x11 and rs == 0x08:  # bc1*
        return ("branch", simm)
    return None


def branch_condition(word: int) -> tuple[str, bool, str]:
    """Return (cpp_condition_expr, is_likely, mnemonic)."""
    op = (word >> 26) & 0x3F
    rs = (word >> 21) & 0x1F
    rt = (word >> 16) & 0x1F

    if op == 0x04: return (f"{r_read(rs)} == {r_read(rt)}", False, "beq")
    if op == 0x05: return (f"{r_read(rs)} != {r_read(rt)}", False, "bne")
    if op == 0x06: return (f"{r_read_s(rs)} <= 0", False, "blez")
    if op == 0x07: return (f"{r_read_s(rs)} > 0", False, "bgtz")
    if op == 0x14: return (f"{r_read(rs)} == {r_read(rt)}", True, "beql")
    if op == 0x15: return (f"{r_read(rs)} != {r_read(rt)}", True, "bnel")
    if op == 0x16: return (f"{r_read_s(rs)} <= 0", True, "blezl")
    if op == 0x17: return (f"{r_read_s(rs)} > 0", True, "bgtzl")
    if op == 0x01:
        if rt == 0: return (f"{r_read_s(rs)} < 0", False, "bltz")
        if rt == 1: return (f"{r_read_s(rs)} >= 0", False, "bgez")
        if rt == 2: return (f"{r_read_s(rs)} < 0", True, "bltzl")
        if rt == 3: return (f"{r_read_s(rs)} >= 0", True, "bgezl")
    if op == 0x11 and rs == 0x08:
        cc = rt & 3
        if cc == 0: return ("!ctx.fp_cond()", False, "bc1f")
        if cc == 1: return ("ctx.fp_cond()", False, "bc1t")
        if cc == 2: return ("!ctx.fp_cond()", True, "bc1fl")
        if cc == 3: return ("ctx.fp_cond()", True, "bc1tl")
    return ("false", False, "unknown_br")


def lift_function(manifest: Manifest, func_addr: int) -> tuple[str, set[int], set[int]]:
    """
    Lift one function to C++20.
    Returns (cpp_body, called_funcs, called_stubs).
    """
    name, size = manifest.functions[func_addr]
    end_addr = func_addr + size
    called_funcs: set[int] = set()
    called_stubs: set[int] = set()

    # Pass 1: collect local labels
    labels: set[int] = set()
    for pc in range(func_addr, end_addr, 4):
        w = manifest.read_word(pc)
        cf = is_control_flow(w)
        if not cf:
            continue
        kind, val = cf
        if kind == "branch":
            target = (pc + 4 + (val << 2)) & 0xFFFFFFFF
            if func_addr <= target < end_addr:
                labels.add(target)
        elif kind == "j":
            target = (pc & 0xF0000000) | val
            if func_addr <= target < end_addr:
                labels.add(target)

    lines: list[str] = [
        f"// 0x{func_addr:06x} ({size} bytes)",
        f"void {name}(psp::PspCpuContext& ctx) {{",
    ]

    pc = func_addr
    while pc < end_addr:
        if pc in labels:
            lines.append(f"L_{pc:06x}:;")

        w = manifest.read_word(pc)
        cf = is_control_flow(w)

        if not cf:
            stmt, _ = decode_simple_insn(pc, w)
            if stmt is None:
                lines.append(f"    psp::unhandled_insn(ctx, 0x{pc:06x}u, 0x{w:08x}u);")
            else:
                lines.append(f"    {stmt}")
            pc += 4
            continue

        # Control-flow instruction with delay slot at pc + 4
        delay_pc = pc + 4
        delay_w = manifest.read_word(delay_pc) if delay_pc < end_addr else 0
        delay_stmt, _ = decode_simple_insn(delay_pc, delay_w)
        if delay_stmt is None:
            delay_stmt = f"psp::unhandled_insn(ctx, 0x{delay_pc:06x}u, 0x{delay_w:08x}u);"

        kind, val = cf
        if kind == "branch":
            target = (pc + 4 + (val << 2)) & 0xFFFFFFFF
            cond_expr, likely, _ = branch_condition(w)
            jump_stmt = f"goto L_{target:06x};" if (func_addr <= target < end_addr) else f"psp::call_indirect(ctx, 0x{target:08x}u); return;"
            if likely:
                lines.append(f"    if ({cond_expr}) {{ {delay_stmt} {jump_stmt} }}")
            else:
                lines.append(f"    {{ bool cond = ({cond_expr}); {delay_stmt} if (cond) {{ {jump_stmt} }} }}")
            pc += 8
        if delay_pc in labels:
            lines.append(f"    goto L_after_{delay_pc:06x};")
            lines.append(f"L_{delay_pc:06x}:;")
            lines.append(f"    {delay_stmt}")
            lines.append(f"L_after_{delay_pc:06x}:;")
            continue

        if kind == "j":
            target = (pc & 0xF0000000) | val
            lines.append(f"    {delay_stmt}")
            if func_addr <= target < end_addr:
                lines.append(f"    goto L_{target:06x};")
            elif target in manifest.functions:
                called_funcs.add(target)
                callee_name, _ = manifest.functions[target]
                lines.append(f"    {callee_name}(ctx); return;")
            elif target in manifest.stubs:
                called_stubs.add(target)
                lib, sname = manifest.stubs[target]
                lines.append(f"    psp::call_stub(ctx, 0x{target:06x}u); /* {lib}::{sname} */ return;")
            else:
                lines.append(f"    psp::call_indirect(ctx, 0x{target:08x}u); return;")
            pc += 8
        if delay_pc in labels:
            lines.append(f"    goto L_after_{delay_pc:06x};")
            lines.append(f"L_{delay_pc:06x}:;")
            lines.append(f"    {delay_stmt}")
            lines.append(f"L_after_{delay_pc:06x}:;")
            continue

        if kind == "jal":
            target = (pc & 0xF0000000) | val
            lines.append(f"    {delay_stmt}")
            lines.append(f"    ctx.r[31] = 0x{(pc + 8):08x}u;")
            if target in manifest.functions:
                called_funcs.add(target)
                callee_name, _ = manifest.functions[target]
                lines.append(f"    {callee_name}(ctx);")
            elif target in manifest.stubs:
                called_stubs.add(target)
                lib, sname = manifest.stubs[target]
                lines.append(f"    psp::call_stub(ctx, 0x{target:06x}u); /* {lib}::{sname} */")
            else:
                lines.append(f"    psp::call_indirect(ctx, 0x{target:08x}u);")
            pc += 8
        if delay_pc in labels:
            lines.append(f"    goto L_after_{delay_pc:06x};")
            lines.append(f"L_{delay_pc:06x}:;")
            lines.append(f"    {delay_stmt}")
            lines.append(f"L_after_{delay_pc:06x}:;")
            continue

        if kind == "jr":
            rs = val
            if rs == 31:
                lines.append(f"    {delay_stmt}")
                lines.append("    return;")
            else:
                lines.append(f"    {{ uint32_t target = {r_read(rs)}; {delay_stmt} psp::call_indirect(ctx, target); return; }}")
            pc += 8
        if delay_pc in labels:
            lines.append(f"    goto L_after_{delay_pc:06x};")
            lines.append(f"L_{delay_pc:06x}:;")
            lines.append(f"    {delay_stmt}")
            lines.append(f"L_after_{delay_pc:06x}:;")
            continue

        if kind == "jalr":
            rs = val
            rd = (w >> 11) & 0x1F
            lines.append(f"    {{ uint32_t target = {r_read(rs)}; {delay_stmt} {r_write(rd, f'0x{(pc + 8):08x}u')} psp::call_indirect(ctx, target); }}")
            pc += 8
        if delay_pc in labels:
            lines.append(f"    goto L_after_{delay_pc:06x};")
            lines.append(f"L_{delay_pc:06x}:;")
            lines.append(f"    {delay_stmt}")
            lines.append(f"L_after_{delay_pc:06x}:;")
            continue

    lines.append("}")
    return "\n".join(lines), called_funcs, called_stubs


def run_coverage(manifest: Manifest) -> None:
    total = 0
    decoded = 0
    unhandled: dict[str, int] = {}

    for func_addr, (_, size) in manifest.functions.items():
        for pc in range(func_addr, func_addr + size, 4):
            total += 1
            w = manifest.read_word(pc)
            if is_control_flow(w) is not None:
                decoded += 1
            else:
                stmt, tag = decode_simple_insn(pc, w)
                if stmt is not None:
                    decoded += 1
                else:
                    unhandled[tag] = unhandled.get(tag, 0) + 1

    pct = (decoded / total * 100.0) if total else 0.0
    print(f"Total instructions across {len(manifest.functions)} functions: {total}")
    print(f"Decoded instructions: {decoded} ({pct:.2f}%)")
    if unhandled:
        top = sorted(unhandled.items(), key=lambda kv: -kv[1])[:12]
        print("Top unhandled opcodes/tags:", ", ".join(f"{k}:{v}" for k, v in top))


def lift_all_sharded(manifest: Manifest, out_dir: Path, shards: int) -> None:
    out_dir.mkdir(parents=True, exist_ok=True)
    sorted_addrs = sorted(manifest.functions.keys())
    total_funcs = len(sorted_addrs)

    # 1. Header: forward-declare all functions + dispatch structs
    h_lines: list[str] = [
        "#pragma once",
        '#include "psp_cpu.h"',
        "#include <cstddef>",
        "#include <cstdint>",
        "",
        "namespace psp_recomp {",
        "",
        "using RecompFn = void (*)(psp::PspCpuContext&);",
        "",
        "struct FunctionEntry {",
        "    uint32_t addr;",
        "    RecompFn fn;",
        "    const char* name;",
        "};",
        "",
        "struct StubEntry {",
        "    uint32_t addr;",
        "    const char* lib;",
        "    const char* name;",
        "    uint32_t nid;",
        "};",
        "",
        "const FunctionEntry* get_function_table(size_t& count);",
        "RecompFn lookup_function(uint32_t addr);",
        "const StubEntry* get_stub_table(size_t& count);",
        "const StubEntry* lookup_stub(uint32_t addr);",
        "",
    ]
    for addr in sorted_addrs:
        name, _ = manifest.functions[addr]
        h_lines.append(f"void {name}(psp::PspCpuContext& ctx);")
    h_lines.extend(["", "} // namespace psp_recomp", ""])
    (out_dir / "recomp_functions.h").write_text("\n".join(h_lines), encoding="utf-8")

    # 2. Shards
    shards = max(1, shards)
    chunk_size = (total_funcs + shards - 1) // shards
    shard_dir = out_dir / "shards"
    shard_dir.mkdir(parents=True, exist_ok=True)

    for shard_idx in range(shards):
        chunk = sorted_addrs[shard_idx * chunk_size : (shard_idx + 1) * chunk_size]
        if not chunk:
            continue
        blocks = [lift_function(manifest, addr)[0] for addr in chunk]
        shard_lines = [
            '#include "recomp_functions.h"',
            '#include "psp_cpu.h"',
            "#include <algorithm>",
            "#include <bit>",
            "#include <cmath>",
            "",
            "namespace psp_recomp {",
            "",
            "\n\n".join(blocks),
            "",
            "} // namespace psp_recomp",
            "",
        ]
        (shard_dir / f"recomp_shard_{shard_idx:02d}.cpp").write_text("\n".join(shard_lines), encoding="utf-8")

    # 3. Dispatch tables
    d_lines: list[str] = [
        '#include "recomp_functions.h"',
        "#include <algorithm>",
        "",
        "namespace psp_recomp {",
        "",
        "static const FunctionEntry kFunctionTable[] = {",
    ]
    for addr in sorted_addrs:
        name, _ = manifest.functions[addr]
        d_lines.append(f'    {{ 0x{addr:08x}u, &{name}, "{name}" }},')
    d_lines.extend([
        "};",
        "",
        "const FunctionEntry* get_function_table(size_t& count) {",
        "    count = sizeof(kFunctionTable) / sizeof(kFunctionTable[0]);",
        "    return kFunctionTable;",
        "}",
        "",
        "RecompFn lookup_function(uint32_t addr) {",
        "    const uint32_t key = addr & 0x1FFFFFFFu;",
        "    constexpr size_t n = sizeof(kFunctionTable) / sizeof(kFunctionTable[0]);",
        "    const FunctionEntry* end = kFunctionTable + n;",
        "    auto it = std::lower_bound(kFunctionTable, end, key,",
        "        [](const FunctionEntry& e, uint32_t k) { return e.addr < k; });",
        "    if (it != end && it->addr == key) {",
        "        return it->fn;",
        "    }",
        "    return nullptr;",
        "}",
        "",
        "static const StubEntry kStubTable[] = {",
    ])
    for addr in sorted(manifest.stubs.keys()):
        lib, sname = manifest.stubs[addr]
        nid = manifest.stub_nids.get(addr, 0)
        d_lines.append(f'    {{ 0x{addr:08x}u, "{lib}", "{sname}", 0x{nid:08x}u }},')
    d_lines.extend([
        "};",
        "",
        "const StubEntry* get_stub_table(size_t& count) {",
        "    count = sizeof(kStubTable) / sizeof(kStubTable[0]);",
        "    return kStubTable;",
        "}",
        "",
        "const StubEntry* lookup_stub(uint32_t addr) {",
        "    const uint32_t key = addr & 0x1FFFFFFFu;",
        "    constexpr size_t n = sizeof(kStubTable) / sizeof(kStubTable[0]);",
        "    const StubEntry* end = kStubTable + n;",
        "    auto it = std::lower_bound(kStubTable, end, key,",
        "        [](const StubEntry& e, uint32_t k) { return e.addr < k; });",
        "    if (it != end && it->addr == key) {",
        "        return it;",
        "    }",
        "    return nullptr;",
        "}",
        "",
        "} // namespace psp_recomp",
        "",
    ])
    (out_dir / "recomp_dispatch.cpp").write_text("\n".join(d_lines), encoding="utf-8")
    print(f"Lifted all {total_funcs} functions into {shards} shards + dispatch in {out_dir}")


def main() -> None:
    parser = argparse.ArgumentParser(description="PSP MIPS Allegrex -> C++20 static lifter")
    parser.add_argument("--manifest", default="recomp/ben10_psp_manifest.toml")
    parser.add_argument("--func", action="append", default=[], help="Function name or hex address to lift")
    parser.add_argument("--out-cpp", default="", help="Output C++ file path")
    parser.add_argument("--out-h", default="", help="Optional output header path")
    parser.add_argument("--lift-all", action="store_true", help="Lift all manifest functions into shards + dispatch")
    parser.add_argument("--out-dir", default="recomp/generated", help="Output directory for --lift-all")
    parser.add_argument("--shards", type=int, default=8, help="Number of C++ shards for --lift-all")
    parser.add_argument("--coverage", action="store_true", help="Compute decode coverage across all manifest functions")
    args = parser.parse_args()

    manifest = Manifest(Path(args.manifest))

    if args.coverage:
        run_coverage(manifest)

    if args.lift_all:
        lift_all_sharded(manifest, Path(args.out_dir), args.shards)

    if args.func:
        roots = [manifest.resolve_func_arg(f) for f in args.func]
        # Lift requested roots; forward-declare any callees not in roots
        lifted_blocks: list[str] = []
        all_callees: set[int] = set()
        root_set = set(roots)

        for addr in roots:
            body, c_funcs, _ = lift_function(manifest, addr)
            lifted_blocks.append(body)
            all_callees.update(c_funcs)

        ext_decls: list[str] = []
        for c_addr in sorted(all_callees - root_set):
            cname, _ = manifest.functions[c_addr]
            ext_decls.append(f"void {cname}(psp::PspCpuContext& ctx);")

        root_decls: list[str] = []
        for r_addr in roots:
            rname, _ = manifest.functions[r_addr]
            root_decls.append(f"void {rname}(psp::PspCpuContext& ctx);")

        if args.out_h:
            h_path = Path(args.out_h)
            h_path.parent.mkdir(parents=True, exist_ok=True)
            h_lines = [
                "#pragma once",
                '#include "psp_cpu.h"',
                "",
                "namespace psp_recomp {",
                *root_decls,
                "} // namespace psp_recomp",
                "",
            ]
            h_path.write_text("\n".join(h_lines), encoding="utf-8")

        if args.out_cpp:
            cpp_path = Path(args.out_cpp)
            cpp_path.parent.mkdir(parents=True, exist_ok=True)
            cpp_lines = [
                '#include "psp_cpu.h"',
                "#include <algorithm>",
                "#include <bit>",
                "#include <cmath>",
                "",
                "namespace psp_recomp {",
                "",
                *root_decls,
                *ext_decls,
                "",
                "\n\n".join(lifted_blocks),
                "",
                "} // namespace psp_recomp",
                "",
            ]
            cpp_path.write_text("\n".join(cpp_lines), encoding="utf-8")
            print(f"Lifted {len(roots)} function(s) -> {cpp_path}")


if __name__ == "__main__":
    main()
