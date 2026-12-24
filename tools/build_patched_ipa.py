#!/usr/bin/env python3
"""Extract client and stios.dylib from the original All-Yours IPA, apply patches,
inject @executable_path/0xposeidon.dylib, and build the patched IPA."""

from pathlib import Path
import struct
import zipfile

from patch_allyours import apply_patches

LC_LOAD_DYLIB = 0xC
LC_LOAD_WEAK_DYLIB = 0x80000018
LC_REEXPORT_DYLIB = 0x8000001F
LC_SEGMENT_64 = 0x19
MH_MAGIC_64 = 0xFEEDFACF

DYLIB_INSTALL_NAME = b"@executable_path/0xposeidon.dylib"


def inject_load_dylib(client_path: Path, dylib_install_name: bytes) -> None:
    data = bytearray(client_path.read_bytes())
    magic, cputype, cpusubtype, filetype, ncmds, sizeofcmds, flags, reserved = struct.unpack_from("<8I", data, 0)
    if magic != MH_MAGIC_64:
        raise ValueError(f"Unsupported Mach-O magic: 0x{magic:08x}")

    off = 32
    first_sect_off = 0xFFFFFFFF
    for _ in range(ncmds):
        cmd, cmdsize = struct.unpack_from("<2I", data, off)
        if cmd in (LC_LOAD_DYLIB, 0x18, LC_LOAD_WEAK_DYLIB, LC_REEXPORT_DYLIB):
            stroff = struct.unpack_from("<I", data, off + 8)[0]
            existing = data[off + stroff : off + cmdsize].split(b"\x00", 1)[0]
            if existing == dylib_install_name:
                print(f"[SKIP] {dylib_install_name.decode()} already present in client")
                return
        elif cmd == LC_SEGMENT_64:
            nsects = struct.unpack_from("<I", data, off + 64)[0]
            soff = off + 72
            for _ in range(nsects):
                foff = struct.unpack_from("<I", data, soff + 48)[0]
                if 0 < foff < first_sect_off:
                    first_sect_off = foff
                soff += 80
        off += cmdsize

    name_padded_len = (len(dylib_install_name) + 1 + 7) & ~7
    cmdsize = 24 + name_padded_len
    insert_at = 32 + sizeofcmds
    if insert_at + cmdsize > first_sect_off:
        raise RuntimeError(f"Not enough header space: need {cmdsize}, have {first_sect_off - insert_at}")
    if any(b != 0 for b in data[insert_at : insert_at + cmdsize]):
        raise RuntimeError("Header padding region is non-zero")

    lc = struct.pack("<6I", LC_LOAD_DYLIB, cmdsize, 24, 2, 0x10000, 0x10000)
    lc += dylib_install_name + b"\x00" * (name_padded_len - len(dylib_install_name))
    data[insert_at : insert_at + cmdsize] = lc

    struct.pack_into("<2I", data, 16, ncmds + 1, sizeofcmds + cmdsize)
    client_path.write_bytes(data)
    print(f"[OK] Injected {dylib_install_name.decode()} into client (ncmds={ncmds + 1}, sizeofcmds={sizeofcmds + cmdsize})")


def build_ipa(root: Path) -> Path:
    src_ipa = root / "original_ipa" / "All-Yours-1.2026.1219.1-1797915434.ipa"
    poseidon_src = root / "0xposeidon.dylib"
    out_ipa = root / "All-Yours-1.2026.1219.1-PATCHED-0xposeidon.ipa"

    if not src_ipa.exists():
        raise FileNotFoundError(f"Missing source IPA: {src_ipa}")
    if not poseidon_src.exists():
        raise FileNotFoundError(f"Missing dylib to inject: {poseidon_src}")

    extracted = root / "extracted"
    extracted.mkdir(parents=True, exist_ok=True)

    replacements = {
        "Payload/client.app/client": extracted / "client",
        "Payload/client.app/stios.dylib": extracted / "stios.dylib",
    }

    with zipfile.ZipFile(src_ipa, "r") as zin:
        for arcname, dest in replacements.items():
            dest.write_bytes(zin.read(arcname))
            print(f"[OK] Extracted clean {arcname}")

    apply_patches(extracted)
    inject_load_dylib(extracted / "client", DYLIB_INSTALL_NAME)

    poseidon_bytes = poseidon_src.read_bytes()
    with zipfile.ZipFile(src_ipa, "r") as zin, zipfile.ZipFile(out_ipa, "w") as zout:
        for info in zin.infolist():
            if info.filename in replacements:
                zinfo = zipfile.ZipInfo(info.filename, date_time=info.date_time)
                zinfo.compress_type = zipfile.ZIP_DEFLATED
                zinfo.external_attr = info.external_attr
                zout.writestr(zinfo, replacements[info.filename].read_bytes())
            elif info.filename == "Payload/client.app/0xposeidon.dylib":
                continue
            else:
                zout.writestr(info, zin.read(info.filename))

        pinfo = zipfile.ZipInfo("Payload/client.app/0xposeidon.dylib")
        pinfo.compress_type = zipfile.ZIP_DEFLATED
        pinfo.external_attr = 0o100755 << 16
        zout.writestr(pinfo, poseidon_bytes)

    print(f"[OK] Wrote {out_ipa} ({out_ipa.stat().st_size} bytes)")
    return out_ipa


if __name__ == "__main__":
    build_ipa(Path(__file__).resolve().parent)
