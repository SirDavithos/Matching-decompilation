#!/usr/bin/env python3
"""Verify the project against the original pkon.elf.

  G1  container  rebuild the ELF from config/sections.json, compare sha256
  G2  .text      reassemble asm/text.s, compare every byte

    python tools/verify.py            # both gates
    python tools/verify.py --split    # regenerate asm/ first

The assembler is psp-as.  On Windows it is taken from the WSL install;
anywhere else it is taken from PATH.  Override the WSL target with
PSP_WSL_DISTRO / PSP_WSL_USER / PSP_AS.
"""
from __future__ import annotations

import hashlib
import os
import pathlib
import shutil
import subprocess
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))

import check
import prx
import split

ROOT = pathlib.Path(__file__).resolve().parent.parent
ELF = ROOT / "pkon.elf"
MODEL = ROOT / "config" / "sections.json"
ASM = ROOT / "asm" / "text.s"
BUILD = ROOT / "build"


def wsl_path(path):
    path = pathlib.Path(path).resolve()
    drive = path.drive.rstrip(":").lower()
    rest = str(path)[len(path.drive):].replace("\\", "/")
    return "/mnt/%s%s" % (drive, rest)


def assemble(source, out_obj, out_bin):
    """Assemble one .s file and extract its .text bytes."""
    source, out_obj, out_bin = map(str, (source, out_obj, out_bin))
    local = shutil.which("psp-as")
    if local:
        objcopy = shutil.which("psp-objcopy")
        run = lambda *a: subprocess.run(a, check=True)
        run(local, "-EL", "-o", out_obj, source)
        run(objcopy, "-O", "binary", "-j", ".text", out_obj, out_bin)
        return

    distro = os.environ.get("PSP_WSL_DISTRO", "Ubuntu-24.04")
    user = os.environ.get("PSP_WSL_USER", "root")
    as_bin = os.environ.get("PSP_AS", "/root/pspdev/bin/psp-as")
    objcopy = os.environ.get("PSP_OBJCOPY", "/root/pspdev/bin/psp-objcopy")
    if not shutil.which("wsl"):
        raise SystemExit("psp-as not found: install pspdev or run inside WSL")

    script = "cd '%s' && '%s' -EL -o '%s' '%s' && '%s' -O binary -j .text '%s' '%s'" % (
        wsl_path(ROOT), as_bin, wsl_path(out_obj), wsl_path(source),
        objcopy, wsl_path(out_obj), wsl_path(out_bin))
    subprocess.run(["wsl", "-d", distro, "-u", user, "--", "bash", "-lc", script],
                   check=True)


def main(argv):
    if not ELF.exists():
        raise SystemExit("%s is missing: copy the decrypted EBOOT here" % ELF.name)
    if "--split" in argv or not ASM.exists():
        split.main(["split.py", str(ELF), str(ASM), str(ROOT / "asm" / "symbols.txt")])

    BUILD.mkdir(exist_ok=True)
    elf = prx.read(ELF)

    # G1: the container is fully described by its own tables.
    model = __import__("json").loads(MODEL.read_text(encoding="utf-8"))
    elf["ehdr"].update(model["ehdr"])
    elf["phdrs"] = model["phdrs"]
    elf["shdrs"] = model["shdrs"]
    rebuilt = BUILD / "pkon.rebuilt.elf"
    digest = prx.rebuild(elf, rebuilt)
    g1 = digest == elf["sha256"]
    print("G1 container  %s  %s" % ("PASS" if g1 else "FAIL", digest))
    if not g1:
        print("              expected %s" % elf["sha256"])

    # G2: the disassembly reassembles to the original bytes.
    elf = prx.read(ELF)
    text = elf["shdrs"][1]
    expected = BUILD / "text.expected.bin"
    actual = BUILD / "text.bin"
    expected.write_bytes(elf["_data"][text["offset"]:text["offset"] + text["size"]])
    assemble(ASM, BUILD / "text.o", actual)
    got = hashlib.sha256(actual.read_bytes()).hexdigest()
    g2 = check.main(["check.py", str(expected), str(actual)]) == 0
    print("G2 .text      %s  %d bytes  %s" %
          ("PASS" if g2 else "FAIL", text["size"], got))

    return 0 if g1 and g2 else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv))
