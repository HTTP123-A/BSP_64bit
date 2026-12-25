"""ini_set.py FILE section.key=value ...  - sets keys in one ini file (test packages only: SKYBAND.sh / SKYBAND_LINUX.sh SKB_INI A/B runs).
A key that is missing in its section is added at the section's top; a missing section is an error (exit 2). Plain text, latin-1, line ends kept."""
import re
import sys


def set_key(text, section, key, value):
    m = re.search(r'(?ms)^\[%s\][ \t]*\r?$(.*?)(?=^\[|\Z)' % re.escape(section), text)
    if not m: raise KeyError('no section [%s]' % section)
    body, n = re.subn(r'(?m)^%s[ \t]*=[^\r\n]*' % re.escape(key), key + '=' + value, m.group(1))
    if not n: body = '\n' + key + '=' + value + body
    return text[:m.start(1)] + body + text[m.end(1):]


def main(argv):
    if len(argv) < 2: print(__doc__); return 2
    path = argv[0]; text = open(path, encoding='latin1', newline='').read()
    for kv in argv[1:]:
        sk, _, value = kv.partition('='); section, _, key = sk.partition('.')
        try: text = set_key(text, section, key, value)
        except KeyError as e: print('ini_set: %s' % e); return 2
    open(path, 'w', encoding='latin1', newline='').write(text)
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
