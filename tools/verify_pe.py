"""Reject non-ARM, non-CE, or unexpected dependent executable from native build."""
import re
import struct
import sys
from pathlib import Path

def check(binary: bytes, dump: str) -> None:
    if len(binary) < 64 or binary[:2] != b"MZ":
        raise ValueError("Not a DOS/PE executable")
    pe = struct.unpack_from("<I", binary, 60)[0]
    if pe + 24 + 70 > len(binary) or binary[pe:pe+4] != b"PE\0\0":
        raise ValueError("Missing or truncated PE header")
    machine = struct.unpack_from("<H", binary, pe + 4)[0]
    optional_size = struct.unpack_from("<H", binary, pe + 20)[0]
    opt = pe + 24
    if optional_size < 70 or opt + optional_size > len(binary):
        raise ValueError("Truncated optional header")
    if machine not in (0x1C0, 0x1C2, 0x1C4):
        raise ValueError(f"Unexpected machine 0x{machine:04x}")
    if struct.unpack_from("<H", binary, opt)[0] != 0x10B:
        raise ValueError("Not a 32-bit PE")
    if struct.unpack_from("<H", binary, opt + 68)[0] != 9:
        raise ValueError("Not a Windows CE GUI executable")
    imports = {s.lower() for s in re.findall(r"DLL Name:\s*([^\s]+)", dump, re.I)}
    if imports != {"coredll.dll"}:
        raise ValueError(f"Unexpected import DLLs: {sorted(imports)}")

if __name__ == "__main__":
    if len(sys.argv) != 3:
        raise SystemExit("usage: verify_pe.py file.exe objdump.txt")
    check(Path(sys.argv[1]).read_bytes(), Path(sys.argv[2]).read_text())
    print("PASS: ARM PE32 / Windows CE GUI / COREDLL only (not proof of on-device compatibility)")
