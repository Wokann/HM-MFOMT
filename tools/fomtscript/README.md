# fomtscript

fomtscript originated in [StanHash/mary](https://github.com/StanHash/mary) and was later extended and ported to C++17 in [Wokann/mary](https://github.com/Wokann/mary).
Mary has officially been renamed to fomtscript, and the standalone repository is now called `Wokann/fomtscript`.

> fomtscript is now part of the [fomt project](https://github.com/Wokann/fomt), where all further development and maintenance take place. The standalone repository is retained only as an archive.

[English](README.md) | [简体中文](README.zh-CN.md)

fomtscript is a portable C++17 compiler, decompiler and ROM importer for the event
scripts in Friends of Mineral Town (JP, US, EU, DE) and More Friends of Mineral
Town (JP, US). It builds with a normal host C++ compiler and GNU Make. Rust,
Cargo, parser generators and third-party libraries are not required.

## Build

Run standalone examples from this directory. It contains the compiler sources,
`charmap.txt` and both games' tables. Supply your own ROMs under `rom/`.

```sh
make -j4
make check
```

Use GCC or Clang on Linux, Apple's command-line C++ tools on macOS, or MinGW-w64
and Make in a Windows MSYS2 environment. The program is `fomtscript` on Unix and
`fomtscript.exe` on Windows. Windows builds link the GCC and C++ runtimes statically.

```sh
make CXX=clang++ CXXFLAGS="-O2 -Wall -Wextra"
make clean
```

The default build uses `src/main.cc`. Only `make check` builds
`src/check.cc` as `fomtscript-check` and runs it without a ROM.

## Compile source

fomtscript C is the canonical editable source format. Its `.script.c` and `.h`
suffixes enable C highlighting; the language is compiled by fomtscript, not by a C
compiler. The original DSL is also supported.

```sh
./fomtscript compile decompiled_text/fomt_us/script/EventScript_0001.script.c --script-c \
  --charmap charmap.txt --binary -o script.riff

./fomtscript compile example.script --binary -o script.riff
./fomtscript compile example.script --print-ir -o script_arrays.c
```

Without `--binary`, compile emits C arrays. Binary mode requires exactly one
script. An omitted input filename reads stdin.

fomtscript C expands quoted `#include` directives in active branches. It searches the
including file's directory first, then the directories passed with repeated
`-I DIR` or `-IDIR` options. Macro definitions and removals carry across
includes. Relative CLI paths, including `-I`, are resolved from the process
working directory.

`--constants`, `--library` and `--script-table` load metadata explicitly. Each
supplied table is loaded once per request. A bare include that cannot be
resolved locally or through `-I` can use the supplied table by its standard
name or filename. Explicit relative paths keep their own meaning.

If `include/ready.h` contains `#define READY 1`, use it in
`src/example.script.c` as follows.

```c
#include "ready.h"

script(1) void Example(void)
{
#if READY
    return;
#endif
}
```

```sh
./fomtscript compile src/example.script.c --script-c --binary -D GAME_FOMT -D REGION_US \
  -I include --source-map example.tsv --source-map-version 2 -o example.riff
```

`--source-map FILE` writes a line map alongside binary fomtscript C output. The
default v1 map uses lines in the main file. Version 2 adds a file table and
physical locations for CODE, text declarations by STR slot and resolved
includes. Paths in the file table are UTF-8 encoded as hexadecimal, and lines
are one-based. Use `--source-map -` to write the map to stderr.

The shared integer header supports checked 64-bit constant expressions,
object-like and function-like macros, continuations, nested conditions and
target defines. Runtime VM arithmetic is preserved rather than folded away.
Bitwise operations in script source require constant operands. Stringification,
token pasting and variadic macros are not supported.

The compiler defines `FOMTSCRIPT`. Select a game (`GAME_FOMT` or `GAME_MFOMT`)
and a region (`REGION_JP`, `REGION_US`, `REGION_EU` or `REGION_DE`). MFoMT
supports JP and US. ROM export writes the selected pair to each script.

File-level `const char` arrays define STR slots in declaration order. An
included header may have any name. Keep separate declarations for identical
strings that occupy different slots.

`NEG(10)` emits a push of 10 followed by `Neg()`. A plain `-10` pushes the
negative literal directly. If a named constant already has the value -1,
`NEG(-RUCKSACK_SLOT_NOT_FOUND)` pushes 1 and then negates it.

fomtscript C uses GNU C-style `goto *target;` or `goto *(expr);` for `JmpIndirect()`
(`0x1F`). The target is a byte offset from the first instruction in `CODE`.
The VM pops it from the stack. Legacy scripts use `jump indirect expr`.
Keep computed offsets on instruction boundaries when editing the script.
fomtscript does not relocate them as labels.

## Decompile: neutral IDs by default

```sh
./fomtscript decompile rom/fomt_us.gba --all --script-c --charmap charmap.txt \
  -o decompiled_text/fomt_us
```

The default does **not** load original-game naming or constant tables. It writes
neutral `EventScript_NNNN` names and explicit numbered instructions in a `script_ir`
block. Text remains editable through the selected character map. This form can
be compiled without assuming that a modified game's callable IDs, constants or
script names still mean what they meant in the original game.

```c
void EventScript_0001(void)
{
    script_ir
    {
        String("Example text")
        PushInt(0)
        Call(33)
    }
}
```

The numbered form preserves the physical STR table, labels, branches, switch
cases and stack operations. It is not a guess at a callable's arguments or
meaning. The legacy DSL uses `ir` for the same instruction representation.

### Choosing tables for standalone work

Choose [FoMT](include/fomt/) for the boys' game or [MFoMT](include/mfomt/)
for the girls' game. Pass the paths explicitly. Even when a function has
the same name in both games, its call ID can differ.

Each directory contains a callable library, a script ID table, a symbol file
and a constants header. Pass the top-level constants header to `--constants`.
It includes the game's own [FoMT](include/fomt/constants/) or
[MFoMT](include/mfomt/constants/) topic headers. Keep that directory beside
the header when copying tables.

| Decompiler options | Information recovered |
|---|---|
| No tables | Numbered IR with inline strings |
| `--library` | Callable names and signatures |
| `--library --constants` | Calls and typed constant names |
| `--library --symbols` | Calls, script names and text names |
| `--library --constants --symbols` | All of the above plus local type hints |

Both optional tables require a callable library. Each works without the other.
Local type hints in the symbol table use the constant domains and apply only
when both tables are present. `--text-names` is an alias for `--symbols`.
If you only have an ordered script header, use `--script-table` to set script
names. It takes precedence over the script names in `--symbols`. Script slots
and NULL entries must agree with the ROM.

fomtscript copies the active dependencies of the exported tables to `include/`,
preserving nested relative paths. The exported script header is self-contained.

After exporting, keep `include/`, `script/` and any `text/` together. Rebuilding
requires fomtscript and the same character map. The original tables and ROM are no
longer inputs to `compile` or `bundle`.

### Export scripts and headers

`--all --script-c` writes the constants, callable and script headers to `include/`
and the scripts to `script/`. The script table supplies the function IDs.
An explicit `--library` preserves callable names and signatures while leaving
other IDs numeric. Choose a library matching the target game's callable IDs.

```sh
./fomtscript decompile rom/fomt_us.gba --all --script-c --split-text \
  --library include/fomt/fomt_callables.h --charmap charmap.txt -o exported
./fomtscript bundle exported/script --charmap charmap.txt -o rebuilt
```

Text stays in each script by default. `--split-text` writes each nonempty
text table to `text/*.h` and adds its `#include` to the script. It requires
`-o` and a callable library. Raw `script_ir` retains its strings
in the instruction stream. For a single output file, fomtscript keeps the chosen
filename and places `include/` and the optional `text/` beside it. Standard
output uses `script(ID)` to record the script number.

A full export uses relative paths such as `#include "../include/fomt_callables.h"`
and `#include "../text/EventScript_0001.h"`. After moving files, adjust the
relative paths or use bare filenames and compile with
`-I exported/include -I exported/text`.

### Using the original tables

```sh
./fomtscript decompile rom/fomt_us.gba --all --script-c --split-text \
  --library include/fomt/fomt_callables.h \
  --constants include/fomt/fomt_constants.h \
  --symbols include/fomt/fomt_scripts_text.sym \
  --charmap charmap.txt -o decompiled_text/fomt_us
```

Select the tables that still match the input game. For MFoMT, use the three
`mfomt_*` files in `include/mfomt/`. Exporting a standalone RIFF as fomtscript C requires a
target such as `-D GAME_FOMT -D REGION_US` because it has no ROM header.

Use `--script-id N` to export one ROM table entry, or `--offset 0xADDRESS` for a
RIFF at an explicit file offset / GBA ROM address. These selectors are mutually
exclusive with `--all`. Modified pointer tables can be selected using
`--pointer-table ADDRESS --pointer-count COUNT`. Without a selector, the input
is interpreted as one RIFF. `--print-ir` appends an instruction listing.

## Bundle for a decompilation project

Run this example from the FoMT project root. Its paths refer to the game sources.

```sh
tools/fomtscript/fomtscript bundle data/scripts -o build/us/data/scripts --layout packed \
  --library include/fomt_callables.h \
  --script-table include/fomt_scripts.h \
  --constants include/fomt_constants.h \
  -I include -I text/us/script \
  --charmap charmap.txt -D GAME_FOMT -D REGION_US
```

Packed mode writes `scripts.bin`, `scripts.s`, `script_table.s` and `scripts.d`.
The assembly exposes script symbols, individual text symbols and the ordered
pointer table for the regular assembler/linker. `--layout split` writes each
RIFF under `riff/` instead of combining it into `scripts.bin`. Dependency paths
are escaped for Make. Null pointer slots and each physical string declaration
remain distinct. `-D BUGFIX` selects source repairs where supplied by a project.

Use `--dep-target PATH` when a Make stamp or another target runs the bundle
command. fomtscript adds the target to `scripts.d` with the same active inputs,
including transitive headers.

The project keeps numbered scripts in `data/scripts/`. The script names its text header with `#include`. Make supplies the regional
search directory with `-I text/<region>/script` and the matching target define.
The three headers under `include/` serve different purposes.

- [fomt_constants.h](include/fomt/fomt_constants.h) includes the
  [topic headers](include/fomt/constants/) and describes argument and variable
  types to fomtscript. Native C and C++ files include the topic headers directly.
- [fomt_callables.h](include/fomt/fomt_callables.h) supplies ordered
  VM call slots, return types and parameters.
- [fomt_scripts.h](include/fomt/fomt_scripts.h) supplies the ordered
  script slots, including slot zero, and exposes the same IDs to C and C++.

`scripts.d` records the nested headers and selected text files. The game Makefile
uses the headers in the game's own `include/`. Keep copies of
`fomt_callables.h`, `fomt_scripts.h`, `fomt_constants.h` and `constants/`
identical in the tool's `include/fomt/`. Standalone commands use the local
copies. The decompiler symbol files are only needed for named exports.

## Import into a ROM copy

```sh
./fomtscript import rom/fomt_us.gba decompiled_text/fomt_us/script -o edited.gba \
  --charmap charmap.txt --dry-run

./fomtscript import rom/fomt_us.gba decompiled_text/fomt_us/script -o edited.gba \
  --charmap charmap.txt
```

A directory imports the complete ordered source table. One source file requires
`--script-id N`. By default, data must fit its existing aligned allocation.
`--address ADDRESS` explicitly selects another script-data destination;
`--relocate-pointer-table ADDRESS` moves the whole table and updates the known
native references. The importer writes a 32-byte `FOMTTAB1` record at the original
table offset so later exports can find the relocated table and its slot count.
The checksum starts at `0x464F4D54` (FOMT) and XORs the five 32-bit fields.
For tables relocated with the old format, supply `--pointer-table` and
`--pointer-count` explicitly. The input ROM is never overwritten.

The importer checks bounds, overlap, null slots, table references and occupied
destinations. `--force` authorizes reported overwrites, while `--dry-run` writes
no output. Output replacement uses a unique temporary file and an atomic rename.
It does not expand the ROM or infer arbitrary new native-code references.

## Character map

Mappings use `HEX=TEXT`, preserve trailing spaces and take the first textual
encoding as canonical. Duplicate byte keys and embedded STR terminators are
rejected. Ambiguous or unknown bytes remain explicit `\xNN` escapes on export.
Strings can mix mapped text with raw byte escapes.

Named controls such as `\r`, `\n`, `\p`, `{Press}` and `{Player}` come from the
map. Generated source splits after `\n` / `\p` without adding bytes. Ordinary
`#` comments remain supported; regional `#if` conditions select mappings without
treating mapped quotes or slashes as C syntax.

## Analysis helpers

The former helper executables are retained as commands in the same program:

```sh
./fomtscript analyse-callable-shapes rom/fomt_us.gba
./fomtscript generate-script-table include/fomt/fomt_scripts_text.sym FOMT_US scripts.h
./fomtscript generate-symbols rom/fomt_jp.gba rom/fomt_us.gba rom/fomt_eu.gba rom/fomt_de.gba \
  rom/mfomt_jp.gba rom/mfomt_us.gba generated_symbols
```

Symbol generation creates numbered starting tables; it does not infer semantic
names or overwrite curated tables unless their directory is explicitly selected.

## Verification

The migration checks six original ROMs in both original-name and neutral-number
modes: ROM → exported source → native compilation/bundle/import → ROM. Each
output matches its input SHA-1. The corpus contains 8,142 non-null scripts.
FoMT's existing four-language source corpus also matches the Rust compiler's
RIFF bytes with BUGFIX both disabled and enabled. ROMs and local validation
outputs are not required by the build and are not distributed with this project.
