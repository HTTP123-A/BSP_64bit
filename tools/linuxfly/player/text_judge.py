"""text_judge.py RUN_DIR... - fails a flight in which the player saw the NAME of a text instead of the text ("<missionglobals.mk_okin_dlg_s1b>", train 6: three missions
installed like that, every flight had passed). Reads the game's own log line of own/menu/localization_resolve_key.cpp ("TEXT KEY without a text"), written once for each name.
A flight is only judged when its exe can write the line: the first line of the feature is in the binary, not in the log, so give --exe FILE to have that checked too.
  python3 -B text_judge.py [--exe bsp_native] RUN_DIR...     exit 1 = a name was shown (or the exe cannot tell)      --selftest: planted cases
Any system, Windows and Linux flights alike: every *.log and out.txt in the folder and in its run folder."""
import glob, os, re, sys, tempfile

MARK = 'TEXT KEY without a text'
HARMLESS = re.compile(r'FE\.taclib_nounlock|[^\s<>]+_pc')   # stock placeholder of a hidden field; NAME_pc is asked first, the game then takes NAME (which has its own line when it has no text)
LINE = re.compile(MARK + r', shown to the player: ([^\r\n]+)')


def shown(d):
    names = {}
    for p in sorted(set(glob.glob(glob.escape(d) + '/*.log') + glob.glob(glob.escape(d) + '/run/*.log') + glob.glob(glob.escape(d) + '/out.txt'))):
        for n in LINE.findall(open(p, encoding='latin-1').read()):
            if not HARMLESS.fullmatch(n.strip()): names.setdefault(n.strip(), os.path.basename(p))
    return names


def main(argv):
    if '--selftest' in argv: return selftest()
    bad = 0
    if '--exe' in argv:
        i = argv.index('--exe'); exe = argv[i + 1]; del argv[i:i + 2]
        if MARK.encode() not in open(exe, 'rb').read(): print('TEXT KEYS NOT JUDGED: %s has no such log line' % exe); return 1
    for d in argv:
        names = shown(d) if os.path.isdir(d) else None
        if names is None: print('FAIL %s is not there' % d); bad = 1
        elif names: print('FAIL %s: the player reads the names of %d texts: %s' % (d, len(names), ', '.join(sorted(names)[:8]))); bad = 1
        else: print('PASS %s: every text was found' % d)
    return bad if argv else 2


def selftest():
    with tempfile.TemporaryDirectory() as t:
        def flight(name, where, text):
            p = os.path.join(t, name, where); os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'w', newline='').write(text); return os.path.join(t, name)
        ok = flight('ok', 'guest64.log', 'MISSION loaded: id WW2RPLT\nMessage displayed: 1^missionglobals.mk_rplate_dlg_pocket\n')
        sub = flight('sub', 'guest64.log', '[ 1] TEXT KEY without a text, shown to the player: <missionglobals.mk_rplate_dlg_pocket>\r\n')
        run = flight('run', 'run/engine.log', 'TEXT KEY without a text, shown to the player: FE.opt_new_row\n'); exe = os.path.join(t, 'exe'); open(exe, 'wb').write(b'\0no line\0')
        pc = flight('pc', 'guest64.log', 'TEXT KEY without a text, shown to the player: FE.taclib_nounlock\nTEXT KEY without a text, shown to the player: hints.a_pc\n'); both = flight('both', 'guest64.log', 'TEXT KEY without a text, shown to the player: hints.a_pc\nTEXT KEY without a text, shown to the player: hints.a\n')
        assert not shown(pc) and list(shown(both)) == ['hints.a']
        assert not shown(ok) and list(shown(sub)) == ['<missionglobals.mk_rplate_dlg_pocket>'] and list(shown(run)) == ['FE.opt_new_row']
        assert main([ok]) == 0 and main([ok, sub]) == 1 and main([os.path.join(t, 'none')]) == 1 and main(['--exe', exe, ok]) == 1
    print('TEXT_JUDGE SELFTEST PASS: 4 planted cases caught'); return 0


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
