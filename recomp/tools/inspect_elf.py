#!/usr/bin/env python3
"""
Zero-dependency PSP ELF/PRX analyzer and static recompilation manifest generator.

Parses game_files/EBOOT.ELF (ELF32 MIPS Allegrex PRX), extracts:
  - ELF header, program headers, and section headers
  - .rodata.sceModuleInfo and .lib.stub PSP NID imports -> stub addresses
  - Function boundaries from docs/function_map.md, JAL targets, and MIPS prologues
Outputs recomp/ben10_psp_manifest.toml for Faz R2+ static recompilation.
"""

from __future__ import annotations

import argparse
import re
import struct
from dataclasses import dataclass
from pathlib import Path


# Known Sony PSP SDK NID -> symbol name table (grouped by library)
PSP_NIDS: dict[str, dict[int, str]] = {
    "sceDisplay": {
        0x0E20F177: "sceDisplaySetMode",
        0x289D82FE: "sceDisplaySetFrameBuf",
        0x984C27E7: "sceDisplayWaitVblankStart",
        0x46F186C3: "sceDisplayWaitVblankStartCB",
        0x36CDFADE: "sceDisplayWaitVblank",
        0x8EB9EC49: "sceDisplayWaitVblankCB",
        0x9C6EAAD7: "sceDisplayGetVcount",
        0xDEA197D4: "sceDisplayGetMode",
        0xEEDA2E54: "sceDisplayGetFrameBuf",
    },
    "sceCtrl": {
        0x1F4011E6: "sceCtrlSetSamplingMode",
        0x1F803938: "sceCtrlReadBufferPositive",
        0x6A2774F3: "sceCtrlSetSamplingCycle",
        0x3A622550: "sceCtrlPeekBufferPositive",
        0xC152080A: "sceCtrlPeekBufferNegative",
        0x60B81F86: "sceCtrlReadBufferNegative",
        0x687660FA: "sceCtrlGetSamplingMode",
        0x02BAAD91: "sceCtrlGetSamplingCycle",
        0xA7144800: "sceCtrlSetIdleCancelThreshold",
    },
    "sceGe_user": {
        0xE47E40E4: "sceGeEdramGetAddr",
        0x1F6752AD: "sceGeEdramGetSize",
        0xAB49E76A: "sceGeListEnQueue",
        0x1C0D95A6: "sceGeListEnQueueHead",
        0x03444EB4: "sceGeListSync",
        0xB287BD61: "sceGeDrawSync",
        0xE0D68148: "sceGeListUpdateStallAddr",
        0xA4FC06A4: "sceGeSetCallback",
        0x05DB22CE: "sceGeUnsetCallback",
        0xDC93CFEF: "sceGeGetCmd",
        0xB448EC0D: "sceGeBreak",
        0x4C06E472: "sceGeContinue",
    },
    "sceAudio": {
        0x136CAF51: "sceAudioOutputBlocking",
        0x13F592BC: "sceAudioOutputPannedBlocking",
        0x5EC81C55: "sceAudioChReserve",
        0x6FC46853: "sceAudioChRelease",
        0x8C1009B2: "sceAudioOutput",
        0xE2D56B2D: "sceAudioOutputPanned",
        0xCB2E439E: "sceAudioSetChannelDataLen",
        0x95FD0C2D: "sceAudioChangeChannelConfig",
        0xB7E1D8E7: "sceAudioChangeChannelVolume",
        0xE9D97901: "sceAudioGetChannelRestLen",
    },
    "sceAtrac3plus": {
        0x7A20E7AF: "sceAtracSetDataAndGetID",
        0x61EB33F5: "sceAtracReleaseAtracID",
        0x6A8C3CD5: "sceAtracDecodeData",
        0x9AE849A7: "sceAtracGetRemainFrame",
        0x5D268707: "sceAtracGetStreamDataInfo",
        0x83E85EA0: "sceAtracGetSecondBufferInfo",
        0x7DB31251: "sceAtracAddStreamData",
        0xE23E3A35: "sceAtracGetNextDecodePosition",
        0xA554A158: "sceAtracGetBitrate",
        0x31668BAA: "sceAtracGetChannel",
        0xFAA4F89B: "sceAtracGetLoopStatus",
    },
    "sceUmdUser": {
        0x46EBB729: "sceUmdCheckMedium",
        0xC6183D47: "sceUmdActivate",
        0xE83742BA: "sceUmdDeactivate",
        0x8EF08FCE: "sceUmdWaitDriveStat",
        0x56202973: "sceUmdWaitDriveStatWithTimer",
        0x4A9E5E29: "sceUmdWaitDriveStatCB",
        0x6AF9B50A: "sceUmdCancelWaitDriveStat",
        0x6B4A146C: "sceUmdGetDriveStat",
        0x20628E6F: "sceUmdGetErrorStat",
        0xAEE7404D: "sceUmdRegisterUMDCallBack",
        0xBD2BDE07: "sceUmdUnRegisterUMDCallBack",
    },
    "sceRtc": {
        0x3F7AD767: "sceRtcGetCurrentTick",
        0xE7C27D1B: "sceRtcGetCurrentClockLocalTime",
        0xC41C2853: "sceRtcGetTickResolution",
    },
    "scePower": {
        0x04B7766E: "scePowerRegisterCallback",
        0xDFA8BAF8: "scePowerUnregisterCallback",
        0xEBD177D6: "scePowerSetClockFrequency",
        0xFDB5BFE9: "scePowerGetCpuClockFrequencyInt",
        0xEFD3C963: "scePowerTick",
    },
    "sceUtility": {
        0x2A2B3DE0: "sceUtilityLoadModule",
        0xE49BFE92: "sceUtilityUnloadModule",
        0x34B78343: "sceUtilityGetSystemParamString",
        0xA5DA2406: "sceUtilityGetSystemParamInt",
        0x50C4CD57: "sceUtilitySavedataInitStart",
        0x9790B33C: "sceUtilitySavedataShutdownStart",
        0x8874DBE0: "sceUtilitySavedataGetStatus",
        0xD4B95FFB: "sceUtilitySavedataUpdate",
        0x2AD8E239: "sceUtilityMsgDialogInitStart",
        0x95FC253B: "sceUtilityMsgDialogUpdate",
        0x67AF3428: "sceUtilityMsgDialogShutdownStart",
        0x9A1C91D7: "sceUtilityMsgDialogGetStatus",
    },
    "sceImpose": {
        0x36AA6E91: "sceImposeGetLanguageMode",
        0x8C943191: "sceImposeGetBatteryIconStatus",
    },
    "sceDmac": {
        0x617F3FE6: "sceDmacMemcpy",
        0xD97F94D8: "sceDmacTryMemcpy",
    },
    "IoFileMgrForUser": {
        0x109F50BC: "sceIoOpen",
        0x89AA9906: "sceIoOpenAsync",
        0x810C4BC3: "sceIoClose",
        0xFF5940B6: "sceIoCloseAsync",
        0x6A638D83: "sceIoRead",
        0xA0B5A7C2: "sceIoReadAsync",
        0x42EC03AC: "sceIoWrite",
        0x0FACAB19: "sceIoWriteAsync",
        0x27EB27B8: "sceIoLseek",
        0x68963324: "sceIoLseek32",
        0x71B19E77: "sceIoLseekAsync",
        0xACE946E8: "sceIoGetstat",
        0xB29DDF9C: "sceIoDopen",
        0xE3EB004C: "sceIoDread",
        0xEB092469: "sceIoDclose",
        0x54F5FB11: "sceIoDevctl",
        0x3251EA56: "sceIoPollAsync",
        0xE23EEC33: "sceIoWaitAsync",
        0x35DBD746: "sceIoWaitAsyncCB",
        0x55F4717D: "sceIoChdir",
        0x06A70004: "sceIoMkdir",
        0x1117C65F: "sceIoRmdir",
        0xF27A9C51: "sceIoRemove",
    },
    "ThreadManForUser": {
        0x446D8DE6: "sceKernelCreateThread",
        0xF475845D: "sceKernelStartThread",
        0xAA73C935: "sceKernelExitThread",
        0x809CE29B: "sceKernelExitDeleteThread",
        0x9FA03CD3: "sceKernelDeleteThread",
        0x278C0DF5: "sceKernelWaitThreadEnd",
        0xCEADEB47: "sceKernelDelayThread",
        0x68DA9E36: "sceKernelDelayThreadCB",
        0x9ACE131E: "sceKernelSleepThread",
        0x82826F70: "sceKernelSleepThreadCB",
        0xD59EAD2F: "sceKernelWakeupThread",
        0x293B45B8: "sceKernelGetThreadId",
        0x71BC9871: "sceKernelChangeThreadPriority",
        0xD6DA4BA1: "sceKernelCreateSema",
        0x28B6489C: "sceKernelDeleteSema",
        0x3F53E640: "sceKernelSignalSema",
        0x4E3A1105: "sceKernelWaitSema",
        0x6D212BAC: "sceKernelWaitSemaCB",
        0x58B1F937: "sceKernelPollSema",
        0x55C20A00: "sceKernelCreateEventFlag",
        0xEF9E4C70: "sceKernelDeleteEventFlag",
        0x1FB15A32: "sceKernelSetEventFlag",
        0x812346E4: "sceKernelClearEventFlag",
        0x402FCF22: "sceKernelWaitEventFlag",
        0x328C546A: "sceKernelWaitEventFlagCB",
        0x30FD48F0: "sceKernelPollEventFlag",
        0xE81CAF8F: "sceKernelCreateCallback",
        0xEDBA5844: "sceKernelDeleteCallback",
        0x349D6D6C: "sceKernelCheckCallback",
        0x369ED59D: "sceKernelGetSystemTimeLow",
        0x82BC5777: "sceKernelGetSystemTimeWide",
        0xDB738F35: "sceKernelGetSystemTime",
        0xD13BDE95: "sceKernelReferThreadStatus",
    },
    "SysMemUserForUser": {
        0x237DBD4F: "sceKernelAllocPartitionMemory",
        0xB6D61D02: "sceKernelFreePartitionMemory",
        0x9D9A5BA1: "sceKernelGetBlockHeadAddr",
        0xA291F107: "sceKernelMaxFreeMemSize",
        0xF919F628: "sceKernelTotalFreeMemSize",
        0x13A5ABEF: "sceKernelPrintf",
    },
    "UtilsForUser": {
        0x79D1C3FA: "sceKernelDcacheWritebackAll",
        0xB435DEC5: "sceKernelDcacheWritebackInvalidateAll",
        0x3EE30821: "sceKernelDcacheWritebackRange",
        0x34B9FA9E: "sceKernelDcacheWritebackInvalidateRange",
        0x91E4F6A7: "sceKernelLibcClock",
        0x27CC57F0: "sceKernelLibcTime",
        0x71EC4271: "sceKernelLibcGettimeofday",
        0x920F104A: "sceKernelIcacheInvalidateAll",
    },
    "ModuleMgrForUser": {
        0x977DE386: "sceKernelLoadModule",
        0x50F0C1EC: "sceKernelStartModule",
        0xD1FF982A: "sceKernelStopModule",
        0x2E0911AA: "sceKernelUnloadModule",
        0xD8B73127: "sceKernelGetModuleIdByAddress",
        0xF0A26395: "sceKernelGetModuleId",
    },
    "LoadExecForUser": {
        0x05572A5F: "sceKernelExitGame",
        0x4AC57943: "sceKernelRegisterExitCallback",
        0xBD2F1094: "sceKernelLoadExec",
    },
    "Kernel_Library": {
        0x092968F4: "sceKernelCpuSuspendIntr",
        0x5F10D406: "sceKernelCpuResumeIntr",
        0x3B84732D: "sceKernelCpuResumeIntrWithSync",
    },
    "InterruptManager": {
        0xCA04A2B9: "sceKernelRegisterSubIntrHandler",
        0xD61E6961: "sceKernelReleaseSubIntrHandler",
        0xFB8E22EC: "sceKernelEnableSubIntr",
    },
    "StdioForUser": {
        0x172D316E: "sceKernelStdin",
        0xA6BAB2E9: "sceKernelStdout",
        0xF78BA90A: "sceKernelStderr",
    },
    "sceSuspendForUser": {
        0x090CCB3F: "sceKernelPowerLock",
        0x3E0271D3: "sceKernelPowerUnlock",
        0xA14F40B2: "sceKernelVolatileMemLock",
        0xA569E425: "sceKernelVolatileMemUnlock",
    },
}


@dataclass
class ElfSection:
    index: int
    name: str
    sh_type: int
    sh_flags: int
    sh_addr: int
    sh_offset: int
    sh_size: int


@dataclass
class StubImport:
    lib: str
    nid: int
    name: str
    stub_addr: int


def read_cstr(data: bytes, offset: int) -> str:
    end = data.find(b"\x00", offset)
    if end < 0:
        return data[offset:].decode("ascii", errors="replace")
    return data[offset:end].decode("ascii", errors="replace")


def parse_elf(data: bytes) -> tuple[dict, list[dict], list[ElfSection]]:
    if data[:4] != b"\x7fELF":
        raise ValueError("Not a valid ELF file")
    ei_class, ei_data = data[4], data[5]
    if ei_class != 1 or ei_data != 1:
        raise ValueError(f"Expected ELF32 LSB, got class={ei_class} data={ei_data}")

    e_type, e_machine, e_version, e_entry, e_phoff, e_shoff, e_flags = struct.unpack_from(
        "<HHIIIII", data, 16
    )
    e_ehsize, e_phentsize, e_phnum, e_shentsize, e_shnum, e_shstrndx = struct.unpack_from(
        "<HHHHHH", data, 40
    )

    phdrs = []
    for i in range(e_phnum):
        p_type, p_offset, p_vaddr, p_paddr, p_filesz, p_memsz, p_flags, p_align = struct.unpack_from(
            "<8I", data, e_phoff + i * e_phentsize
        )
        phdrs.append(
            {
                "index": i,
                "type": p_type,
                "offset": p_offset,
                "vaddr": p_vaddr,
                "filesz": p_filesz,
                "memsz": p_memsz,
                "flags": p_flags,
            }
        )

    raw_shdrs = [
        struct.unpack_from("<10I", data, e_shoff + i * e_shentsize) for i in range(e_shnum)
    ]
    shstr_off = raw_shdrs[e_shstrndx][4]
    shstr_sz = raw_shdrs[e_shstrndx][5]
    shstr = data[shstr_off : shstr_off + shstr_sz]

    sections: list[ElfSection] = []
    for i, s in enumerate(raw_shdrs):
        sh_name, sh_type, sh_flags, sh_addr, sh_offset, sh_size = s[:6]
        sections.append(
            ElfSection(
                index=i,
                name=read_cstr(shstr, sh_name),
                sh_type=sh_type,
                sh_flags=sh_flags,
                sh_addr=sh_addr,
                sh_offset=sh_offset,
                sh_size=sh_size,
            )
        )

    header = {
        "type": e_type,
        "machine": e_machine,
        "entry": e_entry,
        "flags": e_flags,
        "phnum": e_phnum,
        "shnum": e_shnum,
    }
    return header, phdrs, sections


def vaddr_to_offset(phdrs: list[dict], vaddr: int) -> int:
    for p in phdrs:
        if p["type"] == 1 and p["vaddr"] <= vaddr < p["vaddr"] + p["filesz"]:
            return p["offset"] + (vaddr - p["vaddr"])
    raise ValueError(f"vaddr {hex(vaddr)} not inside any PT_LOAD segment")


def parse_psp_module_and_stubs(
    data: bytes, phdrs: list[dict], sections: list[ElfSection]
) -> tuple[dict, list[StubImport]]:
    by_name = {s.name: s for s in sections}
    mod_sec = by_name[".rodata.sceModuleInfo"]
    modattr, modver, modname_raw, gp, ent_top, ent_end, stub_top, stub_end = struct.unpack_from(
        "<HH28sIIIII", data, mod_sec.sh_offset
    )
    module_info = {
        "name": modname_raw.split(b"\x00", 1)[0].decode("ascii", errors="replace"),
        "attribute": modattr,
        "version": modver,
        "gp": gp,
        "ent_top": ent_top,
        "ent_end": ent_end,
        "stub_top": stub_top,
        "stub_end": stub_end,
    }

    stub_sec = by_name[".lib.stub"]
    imports: list[StubImport] = []
    count = stub_sec.sh_size // 20
    for i in range(count):
        name_va, _ver, _flags, _len_w, _vstub_cnt, stub_cnt, nid_va, stub_va = struct.unpack_from(
            "<IHBBHHII", data, stub_sec.sh_offset + i * 20
        )
        lib_name = read_cstr(data, vaddr_to_offset(phdrs, name_va))
        nid_off = vaddr_to_offset(phdrs, nid_va)
        nids = struct.unpack_from(f"<{stub_cnt}I", data, nid_off)
        lib_table = PSP_NIDS.get(lib_name, {})
        for idx, nid in enumerate(nids):
            addr = stub_va + idx * 8
            sym = lib_table.get(nid, f"nid_{lib_name}_0x{nid:08x}")
            imports.append(StubImport(lib=lib_name, nid=nid, name=sym, stub_addr=addr))

    return module_info, imports


def parse_function_map(map_path: Path | None) -> dict[int, str]:
    known: dict[int, str] = {}
    if not map_path or not map_path.exists():
        return known
    pattern = re.compile(r"`0x([0-9a-fA-F]+)`\s*[—-]+\s*\**`([A-Za-z0-9_]+)`\**")
    for line in map_path.read_text(encoding="utf-8", errors="replace").splitlines():
        m = pattern.search(line)
        if m:
            addr = int(m.group(1), 16)
            name = m.group(2)
            known[addr] = name
    return known


def discover_text_functions(
    text_bytes: bytes,
    entry: int,
    known_map: dict[int, str],
) -> list[tuple[int, int, str, str]]:
    text_size = len(text_bytes)
    starts: dict[int, str] = {}

    def add_start(addr: int, source: str) -> None:
        if 0 <= addr < text_size and (addr & 3) == 0:
            if addr not in starts:
                starts[addr] = source

    add_start(0, "text_base")
    add_start(entry, "entry")
    for addr in known_map:
        if addr < text_size:
            add_start(addr, "function_map")

    for off in range(0, text_size, 4):
        word = struct.unpack_from("<I", text_bytes, off)[0]
        op = word >> 26
        # JAL target (opcode 0x03)
        if op == 0x03:
            target = (word & 0x03FFFFFF) << 2
            if target < text_size:
                add_start(target, "jal")
        # MIPS stack-frame prologue: addiu $sp, $sp, -N (0x27BDxxxx with bit 15 == 1)
        elif (word >> 16) == 0x27BD:
            imm = word & 0xFFFF
            if imm >= 0x8000:
                add_start(off, "prologue")

    sorted_addrs = sorted(starts.keys())
    functions: list[tuple[int, int, str, str]] = []
    for i, addr in enumerate(sorted_addrs):
        next_addr = sorted_addrs[i + 1] if i + 1 < len(sorted_addrs) else text_size
        size = next_addr - addr
        if addr in known_map:
            name = known_map[addr]
        elif addr == entry:
            name = "_start"
        else:
            name = f"sub_0x{addr:06x}"
        functions.append((addr, size, name, starts[addr]))
    return functions


def write_manifest(
    out_path: Path,
    elf_rel: str,
    header: dict,
    module_info: dict,
    sections: list[ElfSection],
    imports: list[StubImport],
    functions: list[tuple[int, int, str, str]],
) -> None:
    out_path.parent.mkdir(parents=True, exist_ok=True)
    lines: list[str] = []
    lines.append("# Auto-generated by recomp/tools/inspect_elf.py (Faz R1)")
    lines.append("# Ben 10: Protector of Earth (PSP ULES00906) static recompilation manifest")
    lines.append("")
    lines.append("[project]")
    lines.append('name = "ben10_poe_psp"')
    lines.append('disc_id = "ULES00906"')
    lines.append('arch = "mips_allegrex_le"')
    lines.append(f'module_name = "{module_info["name"]}"')
    lines.append("")
    lines.append("[binary]")
    lines.append(f'path = "{elf_rel}"')
    lines.append(f'elf_type = "0x{header["type"]:04x}"')
    lines.append(f'entrypoint = "0x{header["entry"]:06x}"')
    lines.append(f"section_count = {len(sections)}")
    lines.append(f"import_stub_count = {len(imports)}")
    lines.append(f"function_count = {len(functions)}")
    lines.append("")

    for s in sections:
        if not s.name or s.sh_size == 0:
            continue
        lines.append("[[sections]]")
        lines.append(f'name = "{s.name}"')
        lines.append(f'vaddr = "0x{s.sh_addr:06x}"')
        lines.append(f'file_offset = "0x{s.sh_offset:06x}"')
        lines.append(f'size = "0x{s.sh_size:06x}"')
        lines.append(f'type = "0x{s.sh_type:x}"')
        lines.append("")

    libs_seen: dict[str, list[StubImport]] = {}
    for imp in imports:
        libs_seen.setdefault(imp.lib, []).append(imp)

    lines.append("[stubs]")
    for lib, entries in libs_seen.items():
        lines.append(f"[stubs.{lib}]")
        for imp in entries:
            lines.append(
                f'"0x{imp.stub_addr:06x}" = {{ nid = "0x{imp.nid:08x}", name = "{imp.name}" }}'
            )
        lines.append("")

    lines.append("[functions]")
    for addr, size, name, source in functions:
        lines.append(
            f'"0x{addr:06x}" = {{ size = {size}, name = "{name}", source = "{source}" }}'
        )
    lines.append("")

    out_path.write_text("\n".join(lines), encoding="utf-8")


def main() -> int:
    parser = argparse.ArgumentParser(description="Inspect PSP EBOOT.ELF and generate manifest TOML.")
    parser.add_argument("--elf", type=Path, default=Path("game_files/EBOOT.ELF"))
    parser.add_argument("--map", type=Path, default=Path("docs/function_map.md"))
    parser.add_argument("--out", type=Path, default=Path("recomp/ben10_psp_manifest.toml"))
    args = parser.parse_args()

    data = args.elf.read_bytes()
    header, phdrs, sections = parse_elf(data)
    module_info, imports = parse_psp_module_and_stubs(data, phdrs, sections)
    known_map = parse_function_map(args.map)

    text_sec = next(s for s in sections if s.name == ".text")
    text_bytes = data[text_sec.sh_offset : text_sec.sh_offset + text_sec.sh_size]
    functions = discover_text_functions(text_bytes, header["entry"], known_map)

    write_manifest(
        out_path=args.out,
        elf_rel=args.elf.as_posix(),
        header=header,
        module_info=module_info,
        sections=sections,
        imports=imports,
        functions=functions,
    )

    mapped_nids = sum(1 for imp in imports if not imp.name.startswith("nid_"))
    named_funcs = sum(1 for _, _, name, _ in functions if not name.startswith("sub_0x"))
    print(f"Module: {module_info['name']} | Entry: 0x{header['entry']:06x} | .text: 0x{text_sec.sh_size:x} bytes")
    print(f"Sections: {len(sections)} | Stubs: {len(imports)} ({mapped_nids} resolved NIDs)")
    print(f"Functions: {len(functions)} ({named_funcs} named from function_map/entry)")
    print(f"Manifest written to: {args.out.as_posix()}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
