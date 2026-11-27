#!/usr/bin/env python3
"""Container model for pkon.elf, a stripped PSP ET_SCE_PRX.

The shipped executable keeps its section table, its relocation tables and its
module/stub metadata, but every section *name* is gone: the .shstrtab holds a
single NUL.  Everything below is therefore reconstructed from the tables.

    python tools/prx.py info    pkon.elf
    python tools/prx.py dump    pkon.elf config/sections.json
    python tools/prx.py rebuild pkon.elf config/sections.json build/pkon.elf
"""
from __future__ import annotations

import hashlib
import json
import struct
import sys

EHDR = struct.Struct("<16sHHIIIIIHHHHHH")
PHDR = struct.Struct("<IIIIIIII")
SHDR = struct.Struct("<IIIIIIIIII")
# 20-byte SceModuleStub entry: name, version, attribute, ?, ?, num_funcs,
# nid_table, stub_table.  The byte at +8 is 5 for every library in this binary
# and its meaning is unknown, so it is carried through untouched.
STUB = struct.Struct("<IHHBBHII")

SHT_NULL = 0
SHT_PROGBITS = 1
SHT_NOBITS = 8
SHT_PSP_REL = 0x700000A0

ET_SCE_PRX = 0xFFA0

# ModuleStub entry size in this binary (not the 0x1C used by pspsdk).
STUB_SIZE = STUB.size


def read(path):
    data = open(path, "rb").read()
    ident, etype, machine, version, entry, phoff, shoff, flags, ehsize, \
        phentsize, phnum, shentsize, shnum, shstrndx = EHDR.unpack_from(data, 0)
    if etype != ET_SCE_PRX:
        raise SystemExit("%s: not an ET_SCE_PRX (e_type=%#x)" % (path, etype))

    phdrs = [PHDR.unpack_from(data, phoff + i * phentsize) for i in range(phnum)]
    shdrs = [SHDR.unpack_from(data, shoff + i * shentsize) for i in range(shnum)]

    elf = {
        "path": str(path),
        "size": len(data),
        "sha256": hashlib.sha256(data).hexdigest(),
        "ehdr": {
            "ident": ident.hex(),
            "type": etype, "machine": machine, "version": version,
            "entry": entry, "phoff": phoff, "shoff": shoff, "flags": flags,
            "ehsize": ehsize, "phentsize": phentsize, "phnum": phnum,
            "shentsize": shentsize, "shnum": shnum, "shstrndx": shstrndx,
        },
        "phdrs": [
            dict(zip(("type", "offset", "vaddr", "paddr", "filesz", "memsz",
                      "flags", "align"), p)) for p in phdrs
        ],
        "shdrs": [
            dict(zip(("name", "type", "flags", "addr", "offset", "size",
                      "link", "info", "align", "entsize"), s)) for s in shdrs
        ],
        "_data": data,
    }
    elf["module"] = _module(elf)
    elf["libraries"] = _libraries(elf)
    for i, sh in enumerate(elf["shdrs"]):
        sh["index"] = i
        sh["sect_name"] = _name(elf, i)
    return elf


def _section_at(elf, addr):
    for sh in elf["shdrs"]:
        if sh["addr"] <= addr < sh["addr"] + sh["size"] and sh["type"] != SHT_NOBITS:
            return sh
    return None


def _cstr(data, offset):
    end = data.index(b"\0", offset)
    return data[offset:end].decode("latin1")


def _module(elf):
    data = elf["_data"]
    # SceModuleInfo sits 4 bytes after stub_end (the .lib.stub.btm word).
    for sh in elf["shdrs"]:
        if sh["type"] != SHT_PROGBITS or sh["size"] != 0x34:
            continue
        o = sh["offset"]
        attr = struct.unpack_from("<H", data, o)[0]
        name = _cstr(data, o + 4)
        gp, ent_top, ent_end, stub_top, stub_end = struct.unpack_from("<IIIII", data, o + 32)
        if sh["addr"] + 4 + STUB_SIZE * 0 < 0:
            continue
        return {
            "addr": sh["addr"], "attribute": attr, "name": name, "gp": gp,
            "ent_top": ent_top, "ent_end": ent_end,
            "stub_top": stub_top, "stub_end": stub_end,
        }
    raise SystemExit("SceModuleInfo not found")


def _libraries(elf):
    data = elf["_data"]
    mod = elf["module"]
    out = []
    for o in range(mod["stub_top"], mod["stub_end"], STUB_SIZE):
        name, version, attribute, unk08, num_vars, num_funcs, nid_table, stub_table = \
            STUB.unpack_from(data, o + _vaddr_delta(elf))
        nids = [struct.unpack_from("<I", data, nid_table + _vaddr_delta(elf) + 4 * k)[0]
                for k in range(num_funcs)]
        out.append({
            "name": _cstr(data, name + _vaddr_delta(elf)),
            "version": version, "attribute": attribute, "unk08": unk08,
            "num_vars": num_vars, "num_funcs": num_funcs,
            "nid_table": nid_table, "stub_table": stub_table,
            "nids": nids,
        })
    return out


def _vaddr_delta(elf):
    """File offset = vaddr + delta, for the loadable segment that holds .text."""
    for ph in elf["phdrs"]:
        if ph["type"] == 1 and ph["vaddr"] == 0:
            return ph["offset"]
    raise SystemExit("no load segment at vaddr 0")


def _name(elf, i):
    """Rebuild the stripped section names from position and cross-references."""
    sh = elf["shdrs"][i]
    mod = elf["module"]
    libs = elf["libraries"]
    n = len(elf["shdrs"])
    first_stub_section = 3
    last_stub_section = first_stub_section + len(libs) - 1

    if i == 0:
        return ""
    if i == 1:
        return ".text"
    if i == 2:
        return ".rel.text"
    if first_stub_section <= i <= last_stub_section:
        # Stub sections are laid out in reverse library order.
        return ".sceStub.text." + libs[last_stub_section - i]["name"]

    tail = {
        last_stub_section + 1: ".lib.ent.top",
        last_stub_section + 2: ".lib.ent",
        last_stub_section + 3: ".rel.lib.ent",
        last_stub_section + 4: ".lib.ent.btm",
        last_stub_section + 5: ".lib.stub.top",
        last_stub_section + 6: ".lib.stub",
        last_stub_section + 7: ".rel.lib.stub",
        last_stub_section + 8: ".lib.stub.btm",
    }
    if i in tail:
        return tail[i]

    base = last_stub_section + 9
    ordered = [".rodata.sceModuleInfo", ".rel.rodata.sceModuleInfo",
               ".rodata.sceResident", ".rel.rodata.sceResident",
               ".rodata.sceNid", ".rodata", ".rel.rodata",
               ".data", ".rel.data"]
    if base <= i < base + len(ordered):
        return ordered[i - base]

    if sh["type"] == SHT_NOBITS:
        return ".bss"
    if i == n - 1:
        return ".shstrtab"
    if i == n - 2:
        return ".data.%d" % i
    return ".data.%d" % i


def relocs(elf, section_index):
    """Yield (offset, type, symbol_index) for one relocation section."""
    data = elf["_data"]
    sh = elf["shdrs"][section_index]
    if sh["type"] != SHT_PSP_REL:
        raise SystemExit("section %d is not a relocation section" % section_index)
    for k in range(sh["size"] // 8):
        r_offset, r_info = struct.unpack_from("<II", data, sh["offset"] + k * 8)
        yield r_offset, r_info & 0xFF, r_info >> 8


def check_coverage(elf):
    """Every non-zero byte must be owned by the header, a phdr, a shdr or a
    section payload.  Anything else means the model is incomplete."""
    data = elf["_data"]
    covered = bytearray(len(data))
    e = elf["ehdr"]

    def mark(start, length):
        for i in range(start, min(start + length, len(covered))):
            covered[i] = 1

    mark(0, e["ehsize"])
    mark(e["phoff"], e["phnum"] * e["phentsize"])
    mark(e["shoff"], e["shnum"] * e["shentsize"])
    for sh in elf["shdrs"]:
        if sh["type"] not in (SHT_NULL, SHT_NOBITS) and sh["size"]:
            mark(sh["offset"], sh["size"])

    gaps = []
    start = None
    for i, c in enumerate(covered):
        if not c and data[i]:
            if start is None:
                start = i
        elif start is not None:
            gaps.append((start, i - start))
            start = None
    if start is not None:
        gaps.append((start, len(covered) - start))
    return gaps


def rebuild(elf, out_path):
    """Re-emit the ELF from the model, taking payload bytes from the original."""
    data = elf["_data"]
    e = elf["ehdr"]
    out = bytearray(len(data))
    EHDR.pack_into(out, 0, bytes.fromhex(e["ident"]), e["type"], e["machine"],
                   e["version"], e["entry"], e["phoff"], e["shoff"], e["flags"],
                   e["ehsize"], e["phentsize"], e["phnum"], e["shentsize"],
                   e["shnum"], e["shstrndx"])
    for i, ph in enumerate(elf["phdrs"]):
        PHDR.pack_into(out, e["phoff"] + i * e["phentsize"],
                       *[ph[k] for k in ("type", "offset", "vaddr", "paddr",
                                         "filesz", "memsz", "flags", "align")])
    for i, sh in enumerate(elf["shdrs"]):
        SHDR.pack_into(out, e["shoff"] + i * e["shentsize"],
                       *[sh[k] for k in ("name", "type", "flags", "addr",
                                         "offset", "size", "link", "info",
                                         "align", "entsize")])
        if sh["type"] not in (SHT_NULL, SHT_NOBITS) and sh["size"]:
            out[sh["offset"]:sh["offset"] + sh["size"]] = \
                data[sh["offset"]:sh["offset"] + sh["size"]]
    open(out_path, "wb").write(out)
    return hashlib.sha256(out).hexdigest()


def to_json(elf):
    def strip(o):
        if isinstance(o, dict):
            return {k: strip(v) for k, v in o.items() if not k.startswith("_")}
        if isinstance(o, list):
            return [strip(v) for v in o]
        return o
    model = strip({k: v for k, v in elf.items() if not k.startswith("_")})
    model["relocations"] = []
    for sh in elf["shdrs"]:
        if sh["type"] == SHT_PSP_REL:
            model["relocations"].append({
                "section": sh["index"],
                "target": sh["info"],
                "count": sh["size"] // 8,
                "types": _reloc_types(elf, sh["index"]),
            })
    return model


def _reloc_types(elf, index):
    counts = {}
    for _, rtype, _ in relocs(elf, index):
        counts[rtype] = counts.get(rtype, 0) + 1
    return counts


def cmd_info(path):
    elf = read(path)
    e, m = elf["ehdr"], elf["module"]
    print("%s  %d bytes  sha256 %s" % (path, elf["size"], elf["sha256"]))
    print("entry %#x  e_flags %#x  %d phdrs  %d shdrs" %
          (e["entry"], e["flags"], e["phnum"], e["shnum"]))
    print("module %r  gp %#x  exports %#x..%#x  stubs %#x..%#x" %
          (m["name"], m["gp"], m["ent_top"], m["ent_end"],
           m["stub_top"], m["stub_end"]))
    print("imports: %d libraries, %d functions" %
          (len(elf["libraries"]), sum(l["num_funcs"] for l in elf["libraries"])))
    print()
    print("%-3s %-30s %-11s %-9s %-10s %-10s %s" %
          ("#", "name", "type", "flags", "addr", "size", "relocs"))
    for sh in elf["shdrs"]:
        rel = ""
        if sh["type"] == SHT_PSP_REL:
            rel = "%d" % (sh["size"] // 8)
        print("%-3d %-30s %#-11x %#-9x %#-10x %#-10x %s" %
              (sh["index"], sh["sect_name"] or "<null>", sh["type"], sh["flags"],
               sh["addr"], sh["size"], rel))
    gaps = check_coverage(elf)
    print()
    print("uncovered non-zero ranges: %d" % len(gaps))
    for start, length in gaps[:10]:
        print("  %#x + %#x" % (start, length))


def main(argv):
    if len(argv) < 3:
        print(__doc__)
        return 2
    cmd = argv[1]
    if cmd == "info":
        cmd_info(argv[2])
        return 0
    elf = read(argv[2])
    if cmd == "dump":
        model = to_json(elf)
        open(argv[3], "w", encoding="utf-8").write(
            json.dumps(model, indent=1) + "\n")
        print("wrote %s" % argv[3])
        return 0
    if cmd == "rebuild":
        model = json.load(open(argv[3], encoding="utf-8"))
        # The JSON is the description; the payload bytes come from the ELF.
        elf["ehdr"].update(model["ehdr"])
        elf["phdrs"] = model["phdrs"]
        elf["shdrs"] = model["shdrs"]
        digest = rebuild(elf, argv[4])
        ok = digest == elf["sha256"]
        print("%s  %s" % (argv[4], digest))
        print("MATCH" if ok else "MISMATCH (expected %s)" % elf["sha256"])
        return 0 if ok else 1
    print(__doc__)
    return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv))
