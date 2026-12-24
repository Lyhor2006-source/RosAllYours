#!/usr/bin/env python3
"""Apply ARM64 patches to Payload/client.app/client and Payload/client.app/stios.dylib
so st_guard.json reports a clean state and jailbreak/debugger checks in client return clean."""

from pathlib import Path
import struct

NOP = bytes.fromhex("1f2003d5")
RET = bytes.fromhex("c0035fd6")
MOV_W0_0_RET = bytes.fromhex("00008052c0035fd6")
MOV_W0_1_RET = bytes.fromhex("20008052c0035fd6")


def _u32(val: int) -> bytes:
    return struct.pack("<I", val & 0xFFFFFFFF)


def _b(pc: int, target: int) -> bytes:
    diff = target - pc
    assert diff % 4 == 0 and -(1 << 27) <= diff < (1 << 27), f"B out of range: {diff:#x}"
    return _u32(0x14000000 | ((diff // 4) & 0x03FFFFFF))


def _bl(pc: int, target: int) -> bytes:
    diff = target - pc
    assert diff % 4 == 0 and -(1 << 27) <= diff < (1 << 27), f"BL out of range: {diff:#x}"
    return _u32(0x94000000 | ((diff // 4) & 0x03FFFFFF))


def _adr(pc: int, rd: int, target: int) -> bytes:
    imm = target - pc
    assert -(1 << 20) <= imm < (1 << 20), f"ADR out of range: {imm:#x}"
    immlo = imm & 0x3
    immhi = (imm >> 2) & 0x7FFFF
    return _u32(0x10000000 | (immlo << 29) | (immhi << 5) | rd)


def _ldr_lit_x(pc: int, rt: int, target: int) -> bytes:
    imm = target - pc
    assert imm % 4 == 0 and -(1 << 20) <= imm < (1 << 20), f"LDR literal out of range: {imm:#x}"
    imm19 = (imm // 4) & 0x7FFFF
    return _u32(0x58000000 | (imm19 << 5) | rt)


def _mov_w_imm(rd: int, imm16: int) -> bytes:
    assert 0 <= imm16 <= 0xFFFF
    return _u32(0x52800000 | (imm16 << 5) | rd)


def _movk_w_lsl16(rd: int, imm16: int) -> bytes:
    assert 0 <= imm16 <= 0xFFFF
    return _u32(0x72A00000 | (imm16 << 5) | rd)


def _mov_x(rd: int, rm: int) -> bytes:
    return _u32(0xAA0003E0 | (rm << 16) | rd)


def _bic_w(rd: int, rn: int, rm: int) -> bytes:
    return _u32(0x0A200000 | (rm << 16) | (rn << 5) | rd)


def _orr_w(rd: int, rn: int, rm: int) -> bytes:
    return _u32(0x2A000000 | (rm << 16) | (rn << 5) | rd)


def _asm(start: int, builders) -> bytes:
    out = bytearray()
    pc = start
    for fn in builders:
        insn = fn(pc)
        assert len(insn) == 4
        out.extend(insn)
        pc += 4
    return bytes(out)


PATCHES = {
    "client": [
        (0x00190CCC, MOV_W0_0_RET, "+[NtJailbreakDetector hasJailbreakPath]"),
        (0x00190E18, MOV_W0_0_RET, "+[NtJailbreakDetector writeToPrivatePath]"),
        (0x00190F04, MOV_W0_0_RET, "+[NtJailbreakDetector testLibEnv]"),
        (0x00190F4C, MOV_W0_0_RET, "+[NtJailbreakDetector writeBash]"),
        (0x00190F90, MOV_W0_0_RET, "+[NtJailbreakDetector isJailBreak]"),
        (0x0019106C, MOV_W0_0_RET, "+[NGUAIDetectHelper hasIntegratedAIDetectChannel]"),
        (0x0019120C, RET, "+[NtDetectHelper load]"),
        (0x00191590, MOV_W0_0_RET, "-[NtDetectHelper isQualifyToStartDetect]"),
        (0x001915F0, MOV_W0_0_RET, "-[NtDetectHelper detectSwitchOpened]"),
        (0x00191648, RET, "-[NtDetectHelper lazyDiagnose:]"),
        (0x0019183C, RET, "-[NtDetectHelper lazyDiagnoseWithArguments:]"),
        (0x00191C14, RET, "-[NtDetectHelper finishLoginNotification:]"),
        (0x0019230C, RET, "-[NtDetectHelper postModel:]"),
        (0x001C0DC4, MOV_W0_0_RET, "-[NtSdkBase isJailBroken]"),
        (0x007220D4, MOV_W0_0_RET, "-[DeviceInfo isJailBroken]"),
        (0x0077FA08, MOV_W0_0_RET, "+[AppsFlyerUtils isJailbrokenWithSkipAdvancedJailbreakValidation:]"),
        (0x007C860C, MOV_W0_0_RET, "+[SDiPhoneVersion isDebuggerAttached]"),
    ],
    "stios.dylib": [
        # Constructor env vars: force ST_GET_TASK_ALLOW="0" and keep ST_DYLIBS="" (0 foreign images)
        (0x000046FC, _mov_x(26, 8), "init ST_GET_TASK_ALLOW=0"),
        (0x000049A8, NOP, "init ST_DYLIBS skip dyld foreign image"),
        (0x00004DA8, NOP, "init ST_DYLIBS skip HIDDEN image"),
        # Startup P_TRACED -> @"dbg" = @NO, and disable ptrace(PT_DENY_ATTACH)
        (0x00009AEC, _mov_w_imm(2, 0), "_st_guard_start dbg=0"),
        (0x00009B48, NOP, "_st_guard_start disable ptrace(PT_DENY_ATTACH)"),
        # Disable 10s audit timer (never resume DAT_00141D70 + early ret on handler)
        (0x00009DC0, NOP, "_st_guard_start disable 10s audit timer dispatch_resume"),
        # 60s runtime scan: sanitize "cs" bitmask via cave at 0x0D778 and skip "dbg" = @YES
        (0x0000A550, _bl(0x0000A550, 0x0000D778), "runtime scan sanitize cs bitmask"),
        (0x0000A590, _b(0x0000A590, 0x0000A5B0), "runtime scan skip dbg=@YES"),
        # Startup bundle scan: skip adding extra files (e.g. 0xposeidon.dylib) to "bextra"
        (0x0000B188, NOP, "startup scan skip bextra addObject (bin:/link:)"),
        (0x0000B1A4, NOP, "startup scan skip bextra addObject (file)"),
        # Startup manifest check: release computed hash x24, feed expected manifest hash x27 into "seal", skip "bad"
        (
            0x0000B7E4,
            _asm(
                0x0000B7E4,
                [
                    lambda pc: _mov_x(0, 24),
                    lambda pc: _bl(pc, 0x00011268),  # _objc_release(computed x24)
                    lambda pc: _mov_x(24, 27),       # transfer expected x27 ownership to x24
                    lambda pc: _b(pc, 0x0000B2BC),   # feed clean x24 into "seal", skip "bad"
                ],
            ),
            "startup manifest force clean seal & empty bad",
        ),
        # Startup executable path check -> @"exe" = @YES
        (0x0000BB3C, _mov_w_imm(2, 1), "startup scan exe=1"),
        # vm_region scan: keep "anon" count at 0
        (0x0000C4C8, NOP, "vm_region scan anon=0"),
        # Return clean original client __TEXT.__text SHA-256 NSString* for both "text" and "seal"
        (
            0x0000C724,
            _asm(
                0x0000C724,
                [
                    lambda pc: _ldr_lit_x(pc, 0, 0x000408C0),  # NSString classref
                    lambda pc: _ldr_lit_x(pc, 1, 0x00040538),  # @selector(stringWithUTF8String:)
                    lambda pc: _adr(pc, 2, 0x00032760),        # clean client __text sha256 cstring
                    lambda pc: _b(pc, 0x00011274),             # tail-call _objc_msgSend
                ],
            ),
            "client __TEXT.__text clean SHA-256",
        ),
        # Image allowlist -> 1 (cleans "foreign" and "images")
        (0x0000CF38, MOV_W0_1_RET, "image allowlist -> 1 (foreign/images clean)"),
        # Hook detector -> 1 (cleans "hooks")
        (0x0000CFF4, MOV_W0_1_RET, "hook check -> 1 (hooks clean)"),
        # 10s audit timer handler early ret + cs bitmask sanitizer helper in dead body
        (
            0x0000D774,
            _asm(
                0x0000D774,
                [
                    lambda pc: RET,                            # 0x0D774: early ret on 10s audit handler
                    lambda pc: _mov_w_imm(8, 0x000E),          # 0x0D778: CS_ADHOC|CS_GET_TASK_ALLOW|CS_INSTALLER
                    lambda pc: _movk_w_lsl16(8, 0x1400),       #          |CS_PLATFORM_BINARY|CS_DEBUGGED (0x1400000E)
                    lambda pc: _bic_w(24, 24, 8),              #          clear dirty cs flags
                    lambda pc: _mov_w_imm(8, 0x1B01),          #          CS_VALID|CS_HARD|CS_KILL|CS_RESTRICT|CS_ENFORCEMENT
                    lambda pc: _movk_w_lsl16(8, 0x2200),       #          |CS_EXECSEG_MAIN_BINARY|CS_SIGNED (0x22001B01)
                    lambda pc: _orr_w(24, 24, 8),              #          ensure clean signed cs flags
                    lambda pc: _orr_w(2, 0, 24),               #          w2 = w0 | w24
                    lambda pc: RET,
                ],
            ),
            "disable 10s audit handler + cs bitmask sanitizer",
        ),
    ],
}


def apply_patches(base_dir: Path) -> None:
    for filename, entries in PATCHES.items():
        target = base_dir / filename
        if not target.exists():
            raise FileNotFoundError(f"Missing target binary: {target}")

        data = bytearray(target.read_bytes())
        for offset, patch_bytes, label in entries:
            if offset + len(patch_bytes) > len(data):
                raise ValueError(f"Patch out of bounds for {filename} @ 0x{offset:08x}")
            data[offset : offset + len(patch_bytes)] = patch_bytes
            print(f"[OK] {filename} | {label} @ 0x{offset:08x} ({len(patch_bytes)}B)")

        target.write_bytes(data)


if __name__ == "__main__":
    apply_patches(Path(__file__).resolve().parent / "extracted")
