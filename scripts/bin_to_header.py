#!/usr/bin/env python3
import argparse
import os
import re
import sys


def _make_symbol_name(path, name_override=None):
    if name_override:
        return name_override
    base = os.path.basename(path)
    # Match xxd -i behavior: non-identifier chars -> underscore
    sym = re.sub(r"[^0-9A-Za-z_]", "_", base)
    if not sym:
        sym = "data"
    if sym[0].isdigit():
        sym = "_" + sym
    return sym


def _emit_xxd_i(data, symbol, out):
    out.write(f"unsigned char {symbol}[] = {{\n")
    for i, b in enumerate(data):
        if i % 12 == 0:
            out.write("  ")
        out.write(f"0x{b:02x},")
        if i % 12 == 11 or i == len(data) - 1:
            out.write("\n")
        else:
            out.write(" ")
    out.write("};\n")
    out.write(f"unsigned int {symbol}_len = {len(data)};\n")


def main(argv):
    parser = argparse.ArgumentParser(
        description="Emit xxd -i style C array from binary."
    )
    parser.add_argument("input", help="Input binary file path")
    parser.add_argument(
        "-n", "--name", dest="name", help="Override output symbol name"
    )
    parser.add_argument(
        "-o",
        "--output",
        dest="output",
        help="Output header path (default: generated/<symbol>.h)",
    )
    args = parser.parse_args(argv)

    with open(args.input, "rb") as f:
        data = f.read()

    symbol = _make_symbol_name(args.input, args.name)
    if args.output:
        out_path = args.output
    else:
        out_dir = "generated"
        os.makedirs(out_dir, exist_ok=True)
        out_path = os.path.join(out_dir, f"{symbol}.h")

    with open(out_path, "w", newline="") as out:
        _emit_xxd_i(data, symbol, out)
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
