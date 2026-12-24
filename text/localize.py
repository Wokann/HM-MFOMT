"""Exchange unified MFoMT texts with a translation workbook. Python 3.10+."""
import argparse
import csv
from pathlib import Path
import re
import xml.etree.ElementTree as ET
import zipfile

ROOT = Path(__file__).resolve().parent
BASES = ('jp', 'us')
HEADER = ('来源文件', '变量名', *BASES)
KEYBOARD = 'name_keyboard.h'
STRING = re.compile(r'"((?:\\.|[^"\\])*)"')
DEFINITION = re.compile(r'\b(g\w+)\s*(?:\[[^\]]*\]\s*)*(?:ALIGN\(\d+\)\s*)?=\s*')
COMMENT = re.compile(r'(?m)^[ \t]*(?://|#)[^\n]*|/\*.*?\*/', re.S)


def system_entry(path, name):
    return (path == KEYBOARD or name.startswith('gCppRuntimeError_')
            or name.endswith('FallbackNone') or name in (
                'gText_Fallback_None', 'gText_Fallback_Error', 'gText_ScriptEngineUi_Error',
                'gText_NotAvailable', 'gText_Fishing_NoCatch'))


def unified(source):
    """Resolve the two build switches, retaining both sets of keyboard labels."""
    lines = []
    stack = [True]
    for line in source.splitlines(True):
        directive = line.strip()
        if directive.startswith('#if'):
            if directive == '#if defined(BUGFIX) && !defined(I18N)':
                stack.append(False)
                continue
            if directive in ('#if defined(ROM_REGION_JP)', '#if defined(LANGUAGE_JP)'):
                stack.append(None)
            elif re.fullmatch(r'#(?:ifn?def (?:BUGFIX|I18N)|if defined\((?:BUGFIX|I18N)\))', directive):
                stack.append(not directive.startswith('#ifndef'))
                continue
            else:
                raise ValueError(f'Unknown text condition {directive}')
        elif directive == '#else' and stack[-1] is not None:
            stack[-1] = not stack[-1]
            continue
        elif directive == '#endif' and stack.pop() is not None:
            continue
        if False not in stack:
            lines.append(line)
    if len(stack) != 1:
        raise ValueError('Unclosed text condition')
    return ''.join(lines)


TOKEN = re.compile(r'"(?:\\.|[^"\\])*"|;')


def entries(path, source):
    """Yield key, text and the exact source range occupied by its literals."""
    code = COMMENT.sub(lambda m: ' ' * len(m[0]), source)
    if path == 'staff_credits.cc':
        parts = [('FOMT_STAFF_CREDITS', list(STRING.finditer(code)))]
    else:
        parts = []
        for match in DEFINITION.finditer(code):
            end = next(m.start() for m in TOKEN.finditer(code, match.end()) if m[0] == ';')
            parts.append((match[1], list(STRING.finditer(code, match.end(), end))))
    seen = set()
    for name, strings in parts:
        if not strings:
            continue
        if name in seen:
            if not name.startswith('gText_NewGameNameEntry_Page'):
                raise ValueError(f'Duplicate {path} {name}')
            name += ' [' + '/'.join(BASES[1:]).upper() + ']'
        seen.add(name)
        book = path.startswith('reference_guide/') or path == 'staff_credits.cc'
        groups = []
        for m in strings:
            if groups and not book and ',' in code[groups[-1][-1].end():m.start()]:
                groups.append([])
            if not groups:
                groups.append([])
            groups[-1].append(m)
        for i, group in enumerate(groups):
            key = name if len(groups) == 1 else f'{name}[{i}]'
            value = '\n'.join(m[0] for m in group)
            yield (path, key), value, group[0].start(), group[-1].end()


def sources(directory):
    for file in sorted(directory.rglob('*')):
        if file.suffix not in ('.cc', '.h'):
            continue
        path = file.relative_to(directory).as_posix()
        if directory.name not in BASES and path == KEYBOARD:
            continue
        yield path, unified(file.read_text(encoding='utf-8'))


def catalog(directory):
    result = {}
    for path, source in sources(directory):
        for key, value, _, _ in entries(path, source):
            if key in result:
                raise ValueError(f'Duplicate {key}')
            result[key] = value
    return result


def languages(tags):
    for tag in tags:
        if not re.fullmatch('[a-z]{2,3}(?:-[a-z0-9]+)*', tag) or tag in BASES:
            raise ValueError(f'Invalid translation column {tag!r}')
        if (ROOT / tag).resolve() != ROOT / tag:
            raise ValueError(f'Redirected output {tag}')
    if len(set(tags)) != len(tags):
        raise ValueError('Duplicate translation column')


def export_rows(tags):
    languages(tags)
    tables = [catalog(ROOT / lang) for lang in (*BASES, *tags)]
    yield (*HEADER, *tags)
    for key in dict.fromkeys(key for table in tables[:len(BASES)] for key in table):
        row = [t.get(key, '') for t in tables]
        if system_entry(*key):
            row[len(BASES):] = ['随基底，不翻译'] * len(tags)
        elif not all(key in t for t in tables[:len(BASES)]):
            raise ValueError(f'Inconsistent unified key {key}')
        yield (*key, *row)


def worksheet_rows(path):
    if path.suffix.lower() == '.csv':
        with path.open(encoding='utf-8-sig', newline='') as f:
            yield from csv.reader(f)
        return
    with zipfile.ZipFile(path) as book:
        strings = []
        if 'xl/sharedStrings.xml' in book.namelist():
            for item in ET.fromstring(book.read('xl/sharedStrings.xml')):
                strings.append(''.join(t.text or '' for t in item.iterfind('.//{*}t')))
        for sheet in book.namelist():
            if not re.fullmatch(r'xl/worksheets/sheet\d+\.xml', sheet):
                continue
            with book.open(sheet) as xml:
                for _, row in ET.iterparse(xml):
                    if not row.tag.endswith('}row'):
                        continue
                    fields = []
                    for cell in row.findall('{*}c'):
                        column = 0
                        for ch in re.match('[A-Z]+', cell.get('r'))[0]:
                            column = column * 26 + ord(ch) - 64
                        if cell.find('{*}f') is not None:
                            raise ValueError(f'Expected plain text at {sheet} {cell.get("r")}')
                        value = cell.findtext('{*}v', '')
                        if cell.get('t') == 's':
                            value = strings[int(value)]
                        elif cell.get('t') == 'inlineStr':
                            value = ''.join(t.text or '' for t in cell.iterfind('.//{*}t'))
                        fields.extend([''] * (column - len(fields)))
                        fields[column - 1] = value
                    yield fields
                    row.clear()


def column_name(index):
    name = ''
    while index:
        index, digit = divmod(index - 1, 26)
        name = chr(65 + digit) + name
    return name


def export_workbook(path, tags):
    """Refresh the six-sheet layout from the unified source catalogs."""
    template = ROOT / 'texts.xlsx'
    rows = export_rows(tags)
    header = next(rows)
    values = {row[:2]: row for row in rows}
    layout = iter(worksheet_rows(template))
    namespace = '{http://schemas.openxmlformats.org/spreadsheetml/2006/main}'
    ET.register_namespace('x', namespace[1:-1])
    sheets = {}
    with zipfile.ZipFile(template) as book:
        for sheet in book.namelist():
            if not re.fullmatch(r'xl/worksheets/sheet\d+\.xml', sheet):
                continue
            root = ET.fromstring(book.read(sheet))
            columns = root.find('{*}cols')
            for col in list(columns):
                if int(col.get('min')) > len(HEADER):
                    columns.remove(col)
            if tags:
                ET.SubElement(columns, namespace + 'col', min=str(len(HEADER) + 1),
                              max=str(len(header)), width='23', customWidth='1')
            for row in root.find('{*}sheetData'):
                old = next(layout)
                key = tuple(old[:2])
                if not any(old):
                    data = ('',) * len(header)
                elif tuple(old[:len(HEADER)]) == HEADER:
                    data = header
                elif key in values:
                    data = values.pop(key)
                else:
                    raise ValueError(f'Unexpected template row {key}')
                cells = {c.get('r'): c for c in row.findall('{*}c')}
                number = row.get('r')
                for cell in list(cells.values()):
                    if cell.get('r') not in ('A' + number, 'B' + number):
                        row.remove(cell)
                for i, value in enumerate(data[2:], 3):
                    ref = column_name(i) + number
                    model = cells.get(ref, cells.get(column_name(len(HEADER)) + number))
                    cell = ET.SubElement(row, namespace + 'c', r=ref, t='inlineStr')
                    if i > len(HEADER) and any(data) and key != HEADER[:2]:
                        cell.set('s', '11' if system_entry(*key) else '6')
                    elif model is not None and model.get('s'):
                        cell.set('s', model.get('s'))
                    string = ET.SubElement(cell, namespace + 'is')
                    ET.SubElement(string, namespace + 't', {'xml:space': 'preserve'}).text = value
            sheets[sheet] = ET.tostring(root, encoding='utf-8', xml_declaration=True)
        if values:
            raise ValueError(f'Missing template row {next(iter(values))}. Update the layout or export CSV.')
        with zipfile.ZipFile(path, 'x', zipfile.ZIP_DEFLATED) as output:
            for name in book.namelist():
                output.writestr(name, sheets[name] if name in sheets else book.read(name))


def translations(path, language):
    languages([language])
    result = {}
    column = None
    for row in worksheet_rows(path):
        if not any(row):
            continue
        if tuple(row[:len(HEADER)]) == HEADER:
            if row.count(language) != 1:
                raise ValueError(f'Expected one column for {language}')
            column = row.index(language)
            continue
        if column is None or len(row) < 2:
            raise ValueError(f'Expected {HEADER} followed by translation columns')
        key = tuple(row[:2])
        if system_entry(*key):
            continue
        if key in result:
            raise ValueError(f'Duplicate {key}')
        result[key] = row[column] if len(row) > column else ''
    if not result:
        raise ValueError('No translations found')
    return result


def source_literals(key, value, indent):
    """Keep cell line breaks separate from the game's explicit control codes."""
    lines = value.replace('\r\n', '\n').split('\n')
    for number, line in enumerate(lines, 1):
        if not STRING.fullmatch(line):
            raise ValueError(f'{key} line {number}: expected one double-quoted string')
    separator = ',\n' if key[0].startswith('reference_guide/') else '\n'
    return (separator + indent).join(lines)


def keyboard_source():
    """Seed new translations with the original keyboard rows for each cartridge."""
    variants = {}
    for region in BASES:
        source = (ROOT / region / KEYBOARD).read_text(encoding='utf-8')
        variants.setdefault(source, []).append(region)
    parts = ['// Keyboard rows use the original character encoding.\n']
    for i, (source, regions) in enumerate(variants.items()):
        condition = ' || '.join(f'defined(ROM_REGION_{r.upper()})' for r in regions)
        parts.append(('#elif ' if i else '#if ') + condition + '\n' + source)
    return ''.join(parts) + '#endif\n'


def import_rows(workbook, language, template):
    values = translations(workbook, language)
    target = ROOT / language
    changes = {}
    keyboard = target / KEYBOARD
    if keyboard.resolve() != keyboard:
        raise ValueError(f'Redirected file {keyboard}')
    if not keyboard.exists():
        changes[keyboard] = keyboard_source()
    for path, original in sources(ROOT / template):
        if path == KEYBOARD:
            continue
        file = target / path
        if file.resolve() != file:
            raise ValueError(f'Redirected file {file}')
        source = file.read_text(encoding='utf-8') if file.exists() else original
        edits = []
        for key, before, start, end in entries(path, source):
            if system_entry(*key):
                continue
            if key not in values:
                raise ValueError(f'Missing translation row {key}')
            after = values.pop(key)
            # Blank cells leave the current text intact. Use "" to clear it.
            if after and after != before:
                line = source[source.rfind('\n', 0, start) + 1:start]
                indent = re.match(r'[ \t]*', line)[0]
                edits.append((start, end, source_literals(key, after, indent)))
        if edits or not file.exists():
            for start, end, replacement in reversed(edits):
                source = source[:start] + replacement + source[end:]
            changes[file] = source
    if values:
        raise ValueError(f'Unknown row {next(iter(values))}')
    for file, source in changes.items():
        file.parent.mkdir(parents=True, exist_ok=True)
        file.write_text(source, encoding='utf-8', newline='\n')
    print(f'{language}: {len(changes)} files written')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(required=True, dest='cmd')
    export = commands.add_parser('export', help='Export XLSX or UTF-8 CSV for spreadsheet editing')
    export.add_argument('file', type=Path)
    export.add_argument('languages', nargs='*')
    load = commands.add_parser('import', help='Read one translation column from XLSX or CSV')
    load.add_argument('file', type=Path)
    load.add_argument('language')
    load.add_argument('--template', choices=BASES, default='jp')
    args = parser.parse_args()
    if args.cmd == 'export':
        if args.file.suffix.lower() == '.xlsx':
            export_workbook(args.file, args.languages)
            return
        if args.file.suffix.lower() != '.csv':
            parser.error('Export to a new .xlsx or .csv file')
        with args.file.open('x', encoding='utf-8-sig', newline='') as f:
            csv.writer(f).writerows(export_rows(args.languages))
    else:
        import_rows(args.file, args.language, args.template)


if __name__ == '__main__':
    main()
