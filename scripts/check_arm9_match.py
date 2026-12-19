#!/usr/bin/env python3
"""Compare ARM9 game objects with reference objects delinked from the EU ROM."""

import argparse
import json
from pathlib import Path
import re
import struct
import sys

from elftools.common.exceptions import ELFError
from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection

ROOT = Path(__file__).resolve().parents[1]
# These NitroSystem routines have game-tree paths in the reference checkout.
SDK_SOURCES = {
    "src/engine/NNS_G3dDraw.c",
    "src/engine/NNSi_G3dGetJntScaleFromNode.c",
    "src/engine/NNSi_G3dGetJntTransFromNode.c",
}
BYTE_SECTIONS = {".text", ".rodata", ".data", ".sdata", ".ctor", ".sinit", ".init",
                 ".itcm", ".dtcm", ".exceptix", ".exception"}


def signed(value, bits):
    sign = 1 << (bits - 1)
    return (value ^ sign) - sign


def mask_relocation(blob, offset, relocation):
    """Keep instruction bits and recover the normalized symbolic addend."""
    kind = relocation["r_info_type"]
    addend = relocation.entry.get("r_addend")
    if kind in (2, 3):  # ABS32, REL32
        value, = struct.unpack_from("<i", blob, offset)
        struct.pack_into("<I", blob, offset, 0)
    elif kind in (1, 28, 29):  # ARM PC24, CALL, JUMP24
        word, = struct.unpack_from("<I", blob, offset)
        if word & 0x0E000000 != 0x0A000000:
            raise ValueError("ARM branch relocation on a non-branch instruction")
        value = signed(word & 0xFFFFFF, 24) << 2
        opcode = word & 0xFF000000
        if word & 0xFE000000 == 0xFA000000:  # BLX immediate also relocates H.
            value += (word >> 23) & 2
            opcode = 0xEB000000  # The linker can interwork an unconditional BL.
        struct.pack_into("<I", blob, offset, opcode)
        kind = 1
    elif kind == 10:  # ARMv5 Thumb BL / BLX
        high, low = struct.unpack_from("<HH", blob, offset)
        if high & 0xF800 != 0xF000 or low & 0xF800 not in (0xF800, 0xE800):
            raise ValueError("Thumb call relocation on an unsupported instruction")
        value = signed(((high & 0x7FF) << 12) | ((low & 0x7FF) << 1), 23)
        struct.pack_into("<HH", blob, offset, 0xF000, 0xF800)
    else:
        raise ValueError(f"unsupported ARM relocation type {kind} at 0x{offset:X}")
    return kind, value if addend is None else signed(addend & 0xFFFFFFFF, 32)


def canonical_symbol(symbol, aliases):
    name, offset = symbol, 0
    seen = set()
    while name in aliases:
        if name in seen:
            raise ValueError(f"cyclic alias for {symbol}")
        seen.add(name)
        name, _, displacement = aliases[name].partition("+")
        if displacement:
            offset += int(displacement, 0)
    return name, offset


def read_object(path, aliases, expected_sections):
    with path.open("rb") as stream:
        elf = ELFFile(stream)
        if (elf["e_type"] != "ET_REL" or elf["e_machine"] != "EM_ARM"
                or elf.elfclass != 32 or not elf.little_endian):
            raise ValueError(f"{path} must be a little-endian ARM relocatable ELF")

        blobs, relocations, positions = {}, {}, {}
        for index, section in enumerate(elf.iter_sections()):
            if (section.name in expected_sections and section["sh_type"] != "SHT_NOBITS"
                    and section["sh_size"]):
                blob = blobs.setdefault(section.name, bytearray())
                positions[index] = (section.name, len(blob))
                blob.extend(section.data())

        for section in elf.iter_sections():
            if not isinstance(section, RelocationSection) or section["sh_info"] not in positions:
                continue
            target = elf.get_section(section["sh_info"])
            name, base = positions[section["sh_info"]]
            symbols = elf.get_section(section["sh_link"])
            for relocation in section.iter_relocations():
                offset = relocation["r_offset"]
                absolute = base + offset
                if offset + 4 > target["sh_size"] or (name, absolute) in relocations:
                    raise ValueError(f"{path}: invalid relocation at {name}+0x{absolute:X}")
                kind, addend = mask_relocation(blobs[name], absolute, relocation)
                symbol = symbols.get_symbol(relocation["r_info_sym"])
                if symbol["st_info"]["bind"] == "STB_LOCAL" and isinstance(symbol["st_shndx"], int):
                    section_index = symbol["st_shndx"]
                    # A local section/label has no stable name across object producers.
                    # For a section outside the byte comparison, retain the local name too.
                    if section_index in positions:
                        identifier, local_base = positions[section_index]
                    else:
                        identifier = (elf.get_section(section_index).name, symbol.name)
                        local_base = 0
                    addend += local_base + symbol["st_value"]
                    key = ("local", identifier)
                elif symbol.name:
                    symbol_name, displacement = canonical_symbol(symbol.name, aliases)
                    key = ("symbol", symbol_name)
                    addend += displacement
                else:
                    raise ValueError(f"{path}: unnamed relocation target at {name}+0x{absolute:X}")
                relocations[name, absolute] = kind, key, addend

        return blobs, relocations


def compare(reference, candidate, aliases, sections):
    original, original_relocs = read_object(reference, aliases, sections)
    # CodeWarrior can emit exception metadata independently of the input
    # game claims. Ordinary extra code and initialized data are mismatches.
    compiler_metadata = {".exceptix", ".exception"}
    actual, actual_relocs = read_object(candidate, aliases, sections | (BYTE_SECTIONS - compiler_metadata))
    if not original:
        raise ValueError(f"{reference} has no requested game code or initialized data")
    for name in sorted(original.keys() | actual.keys()):
        expected = original.get(name, b"")
        observed = actual.get(name, b"")
        if len(expected) != len(observed):
            return f"{name} size differs ({len(observed)} built, {len(expected)} reference)"
        if expected != observed:
            offset = next(i for i, pair in enumerate(zip(expected, observed)) if pair[0] != pair[1])
            return f"{name}+0x{offset:X} differs ({observed[offset]:02X} built, {expected[offset]:02X} reference)"
    for location in sorted(original_relocs.keys() | actual_relocs.keys()):
        expected = original_relocs.get(location)
        observed = actual_relocs.get(location)
        if expected != observed:
            name, offset = location
            return f"{name}+0x{offset:X} relocation differs ({observed!r} built, {expected!r} reference)"
    return None


def game_claims(config):
    claims = {}
    for manifest in sorted(config.rglob("delinks.txt")):
        source = None
        for line in manifest.read_text().splitlines():
            if line and not line[0].isspace():
                source = line.removesuffix(":") if line.startswith("src/") and line.endswith(":") else None
            elif source and source not in SDK_SOURCES:
                match = re.match(r"\s+(\.\S+)\s+start:", line)
                if match and match[1] in BYTE_SECTIONS:
                    claims.setdefault(source, set()).add(match[1])
    if not claims:
        raise ValueError(f"no game code or data claims found under {config}")
    return claims


def built_objects(build):
    result = {}
    for entry in json.loads((build / "compile_commands.json").read_text()):
        directory = Path(entry["directory"])
        output = Path(entry.get("output", ""))
        if output.parent.name != "libkhdays_arm9.a.p":
            continue
        path = (directory / entry["file"]).resolve().relative_to(ROOT).as_posix()
        result[path] = directory / output
    targets = json.loads((build / "meson-info/intro-targets.json").read_text())
    for target in targets:
        if target["type"] != "custom" or not target["name"].startswith("arm9-mobiclip_"):
            continue
        for unit in target["target_sources"]:
            for source in unit.get("sources", []):
                path = Path(source).resolve().relative_to(ROOT).as_posix()
                result[path] = Path(target["filename"][0])
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--reference", type=Path, required=True,
                        help="khdays-decomp checkout with ROM-derived build/delinks")
    parser.add_argument("--build", type=Path, default=ROOT / "build_arm")
    parser.add_argument("sources", nargs="*", help="game source paths relative to this checkout")
    args = parser.parse_args()

    claims = game_claims(args.reference / "config/arm9")
    delinks = args.reference / "build/delinks"
    if not delinks.is_dir():
        raise ValueError(f"reference objects are missing: run dsd delink in {args.reference}")
    candidates = built_objects(args.build)
    selected = args.sources or sorted(claims)
    aliases = dict(line.split("=", 1) for line in (ROOT / "meson/link_aliases.txt").read_text().splitlines())
    aliases["NitroMain"] = "main"
    failures = 0
    for source in selected:
        if source not in claims:
            print(f"{source}: no original game code/data claim")
            failures += 1
            continue
        if source not in candidates:
            print(f"{source}: no ARM build object rule")
            failures += 1
            continue

        reference = delinks / Path(source).with_suffix(".o")
        try:
            issue = compare(reference, candidates[source], aliases, claims[source])
        except (OSError, ValueError, ELFError, struct.error) as error:
            issue = str(error)
        if issue:
            print(f"{source}: {issue}")
            failures += 1

    print(f"ARM9 game objects matched: {len(selected) - failures}/{len(selected)}")
    return int(failures != 0)


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (OSError, ValueError) as error:
        sys.exit(str(error))
