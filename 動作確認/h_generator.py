"""
gen_header.py
Auto-generate .h file from any .c file
Usage: python gen_header.py <source.c>
"""

import re
import sys
import os

if len(sys.argv) != 2:
    print("Usage: python gen_header.py <source.c>")
    sys.exit(1)

SRC = sys.argv[1]
if not os.path.exists(SRC):
    print(f"Error: {SRC} not found")
    sys.exit(1)

base  = os.path.splitext(os.path.basename(SRC))[0]
HDR   = os.path.join(os.path.dirname(SRC), base + ".h")
GUARD = base.upper() + "_H"

with open(SRC, "r") as f:
    content = f.read()

# 関数定義を抽出（行頭から始まる、mainは除く）
func_pattern = r'^((?:void|int|double|float|char)\s+\w+\s*\([^)]*\))\s*\{'
func_matches  = re.finditer(func_pattern, content, re.MULTILINE)

declarations = []
for m in func_matches:
    decl = m.group(1).strip()
    if "main" not in decl:
        declarations.append(decl + ";")

# グローバル変数を抽出（配列含む）
extern_pattern = r'^((?:double|int|float)\s+\w+(?:\[[\w\+\(\)]*\])*)\s*[=;{]'
extern_matches  = re.finditer(extern_pattern, content, re.MULTILINE)

externs = []
for m in extern_matches:
    externs.append("extern " + m.group(1).strip() + ";")

# #defineを抽出
define_pattern = r'^(#define\s+\w+\s+.+)'
define_matches  = re.finditer(define_pattern, content, re.MULTILINE)

defines = [m.group(1).strip() for m in define_matches]

# .hを生成
with open(HDR, "w") as f:
    f.write(f"/* {os.path.basename(HDR)} - auto-generated from {os.path.basename(SRC)} */\n")
    f.write(f"/* Do not edit manually */\n\n")
    f.write(f"#ifndef {GUARD}\n")
    f.write(f"#define {GUARD}\n\n")

    if defines:
        f.write("/* Constants */\n")
        for d in defines:
            f.write(d + "\n")
        f.write("\n")

    if externs:
        f.write("/* Global variables */\n")
        for e in externs:
            f.write(e + "\n")
        f.write("\n")

    if declarations:
        f.write("/* Function declarations */\n")
        for d in declarations:
            f.write(d + "\n")
        f.write("\n")

    f.write(f"#endif /* {GUARD} */\n")

print(f"Generated {HDR}")
if defines:
    print(f"  {len(defines)} defines")
if externs:
    print(f"  {len(externs)} extern variables")
if declarations:
    print(f"  {len(declarations)} function declarations")