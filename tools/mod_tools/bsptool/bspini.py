"""Single keys in a shared ini file (bsp_ultra.ini: [r4] of DX11, [wpn], [speed], ... live side by side), read the way
bsp_ultra.dll reads them (GetPrivateProfileStringA): section and key names case-insensitive, the FIRST matching section
and key win, ';' or '#' starts a comment only at the start of a line, the value is trimmed.
Edits keep every other byte: order, comments, blank lines, line endings, encoding (bytes go through latin-1)."""
import re

_SEC = re.compile(r'^\s*\[([^\]]*)\]')
_KEY = re.compile(r'^(\s*)([^=;#\[\s][^=]*?)(\s*=\s*)(.*?)(\s*)$')


def _split(raw: bytes):
    text = raw.decode('latin-1') if raw else ''
    eol = '\r\n' if text.count('\r\n') * 2 >= text.count('\n') and '\r\n' in text else ('\n' if '\n' in text else '\r\n')
    lines = text.splitlines(keepends=True)
    return lines, eol


def _body(line):
    return line.rstrip('\r\n')


def _norm_first(line, i):
    return line.lstrip('﻿ï»¿') if i == 0 and line.startswith('ï»¿') else line


def locate(lines, section, key):
    """-> (section header index | None, index after the section's last key line, key line index | None)"""
    sec = None
    for i, ln in enumerate(lines):
        m = _SEC.match(_norm_first(_body(ln), i))
        if m:
            if sec is not None:
                break
            if m.group(1).strip().lower() == section.lower():
                sec = i
                last = i + 1
            continue
        if sec is not None:
            k = _KEY.match(_body(ln))
            if k:
                last = i + 1
                if k.group(2).strip().lower() == key.lower():
                    return sec, last, i
    if sec is None:
        return None, None, None
    return sec, last, None


def get(raw: bytes, section, key):
    lines, _ = _split(raw)
    s, _, k = locate(lines, section, key)
    if k is None:
        return None
    v = _KEY.match(_body(lines[k])).group(4).strip()
    if len(v) >= 2 and v[0] == v[-1] and v[0] in '"\'':
        v = v[1:-1]
    return v


def set_value(raw: bytes, section, key, value):
    """-> (new bytes, before) where before = {'existed', 'old', 'old_line', 'section_existed', 'new_line'}"""
    lines, eol = _split(raw)
    value = str(value)
    s, last, k = locate(lines, section, key)
    before = {'existed': k is not None, 'old': get(raw, section, key), 'old_line': _body(lines[k]) if k is not None else None,
              'section_existed': s is not None}
    if k is not None:
        m = _KEY.match(_body(lines[k]))
        new_line = m.group(1) + m.group(2) + m.group(3) + value + m.group(5)
        lines[k] = new_line + lines[k][len(_body(lines[k])):]
    elif s is not None:
        new_line = f'{key}={value}'
        if last > 0 and not lines[last - 1].endswith(('\n', '\r')):
            lines[last - 1] += eol
        lines.insert(last, new_line + eol)
    else:
        new_line = f'{key}={value}'
        if lines and not lines[-1].endswith(('\n', '\r')):
            lines[-1] += eol
        lines += [f'[{section}]' + eol, new_line + eol]
    before['new_line'] = new_line
    return ''.join(lines).encode('latin-1'), before


def restore(raw: bytes, entry):
    """Undo set_value: old line back, or the key removed (and the section header too if the install created it and it
    holds nothing else). -> new bytes"""
    lines, eol = _split(raw)
    s, last, k = locate(lines, entry['section'], entry['key'])
    if k is None:
        return raw
    if entry['existed']:
        if _body(lines[k]) == entry['new_line']:
            lines[k] = entry['old_line'] + lines[k][len(_body(lines[k])):]
        else:
            m = _KEY.match(_body(lines[k]))
            lines[k] = m.group(1) + m.group(2) + m.group(3) + (entry['old'] or '') + m.group(5) + lines[k][len(_body(lines[k])):]
    else:
        del lines[k]
        if not entry['section_existed']:
            s, last, _ = locate(lines, entry['section'], '\0')
            if s is not None:
                end = s + 1
                while end < len(lines) and not _SEC.match(_body(lines[end])):
                    end += 1
                if all(not _body(x).strip() for x in lines[s + 1:end]):
                    del lines[s:end]
    return ''.join(lines).encode('latin-1')
