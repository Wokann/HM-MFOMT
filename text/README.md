# Text source layout

## Build a translation

Use `make jp_us` for English on the Japanese cartridge. A pair selects the cartridge
first and the display language second, enabling both `I18N` and `BUGFIX`.
The output keeps both labels, for example `mfomt_jp_us.gba`.
A single target such as `make us` uses the cartridge language.

## Edit the translation table

The build reads the files under `text/<language>/` directly. Python 3.10+
is only needed to exchange text with a spreadsheet. From the repository root run

```sh
python3 text/localize.py export translations.xlsx fr
python3 text/localize.py import translations.xlsx fr --template us
```

Omit the language arguments to export only the original I18N columns.
XLSX export reads the sheet layout, row order and formatting from `text/texts.xlsx`.
It writes a new file with the requested translation columns populated from
their source directories. Import any edits first. If the source keys change,
update the template rows or export a UTF-8 CSV instead.

The UTF-8 CSV and XLSX importer uses the source path and symbol as a key.
Keep the first four columns (path, symbol, jp, us) and add one column
per translation. Use the same headers on every sheet. Write one double-quoted source
literal per line in a cell, including all spaces and control codes. For example:

```c
"First line\r\n"
"Second line{Press}\p"
"Next page{Press}"
```

Use Alt+Enter in Excel to start the next source line. Only an explicit
`\r\n` adds a line break to ordinary game text. The importer supplies
indentation and guide row separators. Leave a translation cell blank to
keep the existing text (or the template for a new language). Use `""` for
an empty string, `"   "` for three spaces, and `\"` for an embedded quote.
Rows marked 随基底，不翻译
follow the cartridge and are ignored during import.

Import writes only the selected translation directory. A new language starts
from the unified text of the requested template (default `jp`). Once
`text/fr/script/` exists, Make recognizes targets such as `jp_fr`.
Before building, add `LANGUAGE_FR` to the relevant layout branches and
provide any missing glyphs. A template supplies text, not a display layout.
