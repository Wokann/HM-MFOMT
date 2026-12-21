# fomtscript

fomtscript 源自 [StanHash/mary](https://github.com/StanHash/mary)，后续在 [Wokann/mary](https://github.com/Wokann/mary) 中扩展了功能并移植到 C++17。
Mary 现已正式更名为 fomtscript，独立仓库也已更名为 `Wokann/fomtscript`。

> fomtscript 已整合到 [fomt 工程](https://github.com/Wokann/fomt) 中，后续维护与更新均在该工程进行。独立仓库仅作归档保留。

[English](README.md) | [简体中文](README.zh-CN.md)

fomtscript 是使用 C++17 编写的跨平台剧情脚本编译器、反编译器及 ROM 导入工具。
支持《矿石镇的伙伴们》JP／US／EU／DE 和女孩版 JP／US。
正常构建只需主机 C++ 编译器和 GNU Make，无需 Rust、Cargo、解析器生成器或第三方库。

## 构建

独立使用时，在本目录执行示例命令。这里包含工具源码、`charmap.txt` 码表和两款游戏的表。
使用 ROM 的示例需自行将输入文件放到 `rom/` 下。

```sh
make -j4
make check
```

Linux 可用 GCC／Clang，macOS 可用 Apple 命令行 C++ 工具，Windows 可在 MSYS2 环境中
使用 MinGW-w64 和 Make。Unix 生成 `fomtscript`，Windows 生成 `fomtscript.exe`。
Windows 构建静态链接 GCC／C++ 运行库。

```sh
make CXX=clang++ CXXFLAGS="-O2 -Wall -Wextra"
make clean
```

常规构建使用 `src/main.cc`。只有 `make check` 会将 `src/check.cc` 编译成
`fomtscript-check` 并运行，无需提供 ROM。

## 编译文本源码

fomtscript C 是主要维护格式。`.script.c`／`.h` 后缀用于 C 语法高亮，实际必须交给 fomtscript
编译，不能交给普通 C 编译器。旧 DSL 的编译功能也保留。

编译器预定义 `FOMTSCRIPT`。游戏用 `GAME_FOMT` 或 `GAME_MFOMT` 选择，地区用
`REGION_JP`、`REGION_US`、`REGION_EU` 或 `REGION_DE` 选择。女孩版支持日、美两区。
从 ROM 导出时，工具自动把对应的两个定义写入脚本。

文件顶层的 `const char` 数组按声明顺序占用 STR 槽位。引用的文本头可以任意命名。
即使字符串相同，占用不同槽位时也应分别声明。

`NEG(10)` 先压入 10 再执行 `Neg()`，直接写 `-10` 则压入负数字面量。
当具名常量本身为 -1 时，`NEG(-RUCKSACK_SLOT_NOT_FOUND)` 先压入 1 再取负。

```sh
./fomtscript compile decompiled_text/fomt_us/script/EventScript_0001.script.c --script-c \
  --charmap charmap.txt --binary -o script.riff

./fomtscript compile example.script --binary -o script.riff
./fomtscript compile example.script --print-ir -o script_arrays.c
```

不加 `--binary` 时输出 C 数组；二进制模式要求输入恰好包含一个脚本。
不提供文件名时读取标准输入。`--library`、`--script-table`、`--constants`
可以指定表头。fomtscript C 的引号 include 先相对于发出引用的文件查找，再按命令行
`-I` 的顺序搜索。相对命令行路径以当前工作目录为准。

`--script-c --binary --source-map script.tsv` 可同时导出调试映射，RIFF 字节保持一致。`--source-map -` 将映射写到标准错误，标准输出仍可用来传输二进制。映射记录实际 CODE 偏移、预处理前的源码行、条件计算起点和跳转真值，以及本次编译使用的 callable 原型、变量号和区域字符表解出的 STR 文本。`script_ir` 原始指令块没有 fomtscript C 语句行映射。

共享常量头支持有溢出检查的 64 位整数表达式、对象宏、函数宏、续行、嵌套条件和区域宏。
脚本运行期的 VM 算术不会被擅自常量折叠；脚本中的位运算要求操作数为常量。
不支持宏字符串化、token 拼接和可变参数宏。

fomtscript C 用 GNU C 风格的 `goto *target;` 或 `goto *(表达式);` 表示 `JmpIndirect()`（`0x1F`）。
虚拟机从栈顶弹出目标值，按 `CODE` 首条指令起算的字节偏移跳转。旧语法写作 `jump indirect 表达式`。
修改脚本长度后需自行确认目标仍在指令起点，fomtscript 不会将计算出的偏移当作标签重定位。

## 反编译：默认使用通用编号

```sh
./fomtscript decompile rom/fomt_us.gba --all --script-c --charmap charmap.txt \
  -o decompiled_text/fomt_us
```

默认不加载原版命名或常量适配表，使用 `EventScript_NNNN` 等通用名称，并通过 `script_ir`
显式列出编号指令。文本仍由选定码表转为可编辑内容。
这样不会假设改版的调用编号、常量和脚本顺序仍具有原版含义。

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

编号形式保留物理 STR 表、标签、跳转、switch 分支及栈指令，不猜测函数参数和用途。
旧 DSL 用 `ir` 表示同一套无损指令。

### 独立使用时如何选表

男孩版使用 [include/fomt/](include/fomt/)，女孩版使用 [include/mfomt/](include/mfomt/)。
请显式指定对应游戏的表路径。即使函数同名，两版的调用编号也可能不同。

每个目录都有调用表、脚本编号表、符号表和常量总表。`--constants` 只需指定总表，
它会引用同目录下的[男孩版主题头](include/fomt/constants/)或[女孩版主题头](include/mfomt/constants/)。
单独复制时，请把总表和它旁边的 `constants/` 目录一起带上。

| 反编译选项 | 还原内容 |
|---|---|
| 不提供表 | 编号 IR，字符串随指令保存 |
| `--library` | 函数名和参数形态 |
| `--library --constants` | 函数调用及有类型依据的常量名 |
| `--library --symbols` | 函数调用、脚本名和文本名 |
| `--library --constants --symbols` | 上述全部内容及局部变量类型提示 |

反编译时，常量表和符号表都需要调用表，两者可以分别选用。符号表中的
`script_local_type` 依赖常量表提供的类型，两表同时传入时才生效。
`--text-names` 是 `--symbols` 的别名。若只有普通脚本编号头，可用
`--script-table` 指定脚本名。它优先于符号表中的脚本名，槽位数和空位需与 ROM 一致。

导出时，fomtscript 会按相对路径将所用表的嵌套依赖复制到 `include/`，并生成独立的脚本编号表。

导出后将 `include/`、`script/` 和存在时的 `text/` 一起移动即可。
使用 fomtscript 和同一码表就可以执行 `compile` 或 `bundle`，无需原工程、原版适配表或 ROM。

### 导出脚本和头文件

`--all --script-c` 把常量表、调用表和脚本编号表放在 `include/`，脚本放在
`script/`。函数通过脚本表取得编号。显式提供 `--library` 时保留表中的函数名
和参数形态，其余编号保持数字形式。请选择与目标游戏调用编号一致的表。

```sh
./fomtscript decompile rom/fomt_us.gba --all --script-c --split-text \
  --library include/fomt/fomt_callables.h --charmap charmap.txt -o exported
./fomtscript bundle exported/script --charmap charmap.txt -o rebuilt
```

默认将文本写在脚本中。`--split-text` 将存在的文本表写到 `text/*.h`，
并在脚本中产生对应的 `#include`。此选项需要 `-o` 和调用表。
原始 `script_ir` 中的字符串随指令保存。指定单个输出文件时保留文件名，
`include/` 和可选的 `text/` 建在该文件旁。标准输出仍用 `script(ID)`
标明编号。

整套导出使用 `#include "../include/fomt_callables.h"` 和
`#include "../text/EventScript_0001.h"` 等相对路径。移动文件时可相应修改
路径，也可改用文件名并在编译时指定 `-I exported/include -I exported/text`。
引号中的路径相对于当前引用文件解析，然后按 `-I` 顺序查找。显式指定的元数据
表也可以满足找不到文件的短名称引用，但不会覆盖显式相对路径。

### 显式传入原版三张表

```sh
./fomtscript decompile rom/fomt_us.gba --all --script-c --split-text \
  --library include/fomt/fomt_callables.h \
  --constants include/fomt/fomt_constants.h \
  --symbols include/fomt/fomt_scripts_text.sym \
  --charmap charmap.txt -o decompiled_text/fomt_us
```

请按实际游戏选择仍然适用的表。女孩版改用 `include/mfomt/` 下的三个 `mfomt_*` 文件。
独立 RIFF 缺少 ROM 头，导出 fomtscript C 时需指定 `-D GAME_FOMT -D REGION_US` 等目标。

`--script-id N` 选择一个 ROM 表项，`--offset 0xADDRESS` 从明确的文件偏移／GBA 地址
读取 RIFF；它们不能与 `--all` 混用。改版可通过
`--pointer-table ADDRESS --pointer-count COUNT` 指定脚本总表。
没有选择器时，输入视为一个独立 RIFF。`--print-ir` 可以附带指令清单。

## 为反编译工程生成链接输入

以下命令在 FoMT 工程根目录执行，路径均相对于游戏源码。

```sh
tools/fomtscript/fomtscript bundle data/scripts -o build/us/data/scripts --layout packed \
  --library include/fomt_callables.h \
  --script-table include/fomt_scripts.h \
  --constants include/fomt_constants.h \
  -I include -I text/us/script \
  --charmap charmap.txt -D GAME_FOMT -D REGION_US
```

packed 模式生成 `scripts.bin`、`scripts.s`、`script_table.s` 和 `scripts.d`。
汇编为普通汇编器／链接器提供脚本、各条文本及总指针表的符号。
`--layout split` 则将每个 RIFF 写入 `riff/`。依赖路径按 Make 规则转义。
空指针槽位、同内容但独立声明的字符串均保留；项目提供修复分支时可传入 `-D BUGFIX`。

主工程维护一套 `data/scripts/` 编号脚本，脚本中的
`#include` 指定文本头，构建时由 `-I text/<region>/script` 提供区域搜索目录。三张表位于工程 `include/` 下。

- [fomt_constants.h](include/fomt/fomt_constants.h) 汇总[各主题常量](include/fomt/constants/)，
  补充脚本变量、参数和返回值的类型关系。C/C++ 按需直接引用主题头。
- [fomt_callables.h](include/fomt/fomt_callables.h) 定义虚拟机调用槽位、参数和返回值。
- [fomt_scripts.h](include/fomt/fomt_scripts.h) 定义有序脚本槽位，保留第零项空位，
  同一份清单也为 C/C++ 提供脚本编号。

`scripts.d` 记录实际引用的子表和区域文本。
游戏 Makefile 直接使用工程根目录 `include/` 中的声明。工具在 `include/fomt/` 自带
`fomt_callables.h`、`fomt_scripts.h`、`fomt_constants.h` 和 `constants/`，
这些副本应与游戏源码保持一致。独立运行时使用工具自带的路径。
`.sym` 仅用于反编译时还原名称。

## 导入 ROM 副本

```sh
./fomtscript import rom/fomt_us.gba decompiled_text/fomt_us/script -o edited.gba \
  --charmap charmap.txt --dry-run

./fomtscript import rom/fomt_us.gba decompiled_text/fomt_us/script -o edited.gba \
  --charmap charmap.txt
```

目录输入按照完整的有序表导入；单文件需同时指定 `--script-id N`。
默认必须放得进原来的对齐分配空间。`--address ADDRESS` 可以明确指定脚本块的新位置；
`--relocate-pointer-table ADDRESS` 可以移动总表，并更新已知的原生代码引用。
迁移时，工具在原表位置写入 32 字节的 `FOMTTAB1` 记录，供后续反编译定位新表并读取槽位数。
校验值从 `0x464F4D54`（FOMT）开始，依次与五个 32 位字段异或。
旧格式迁移的指针表需手动指定 `--pointer-table` 和 `--pointer-count`。
输入 ROM 不会被覆盖。

导入会检查边界、重叠、空槽、表引用及目标区已有内容。
`--force` 授权提示过的覆盖，`--dry-run` 不写输出。
输出先写入独占创建的临时文件，再原子替换目标文件。
工具不会自动扩容 ROM，也不会猜测任意新增的原生代码引用。

## 字符码表

使用 `HEX=TEXT`，保留末尾空格；同一文本的第一种编码作为规范编码。
重复字节键和嵌入 STR 结束符的映射会被拒绝。无法唯一还原的字节用 `\xNN` 导出，
字符串可以混用映射文本与原始字节转义。

`\r`、`\n`、`\p`、`{Press}`、`{Player}` 等名称由码表定义。
生成源码在 `\n`／`\p` 后分行，不添加实际字节。
普通 `#` 注释继续有效；区域 `#if` 仅筛选映射，不把映射中的引号、斜杠当作 C 语法。

## 辅助分析

原有辅助程序的功能整合为同一可执行文件内的命令：

```sh
./fomtscript analyse-callable-shapes rom/fomt_us.gba
./fomtscript generate-script-table include/fomt/fomt_scripts_text.sym FOMT_US scripts.h
./fomtscript generate-symbols rom/fomt_jp.gba rom/fomt_us.gba rom/fomt_eu.gba rom/fomt_de.gba \
  rom/mfomt_jp.gba rom/mfomt_us.gba generated_symbols
```

符号生成只建立编号起始表，不推断语义名；除非显式选择已有适配目录，否则不会覆盖人工维护的表。

## 验证

迁移使用六个原版 ROM，分别验证原版命名和通用编号两种模式：
ROM → 导出源码 → 原生编译／bundle／导入 → ROM，输出 SHA-1 均与输入一致。
原版语料共 8,142 个非空脚本。FoMT 现有四语言源码在 BUGFIX 开、关两种状态下，
生成的 RIFF 字节也均与 Rust 对照版本一致。
ROM 和本地验证产物不是构建依赖，也不随仓库发布。
