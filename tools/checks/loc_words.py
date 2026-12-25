# loc_words.py - the words of the four translations (data/loc/vi, ja, zh-TW, th .tsv): one wording per English term, no English left over, no other language.
#   python -B tools/checks/loc_words.py [--selftest]             exit 0 = clean (--selftest: and every planted fault is caught)
#   T1 a term of data/loc/glossary.tsv has its approved wording (or one of 'also') in every translation of a text that uses it, or a row in
#      glossary_allow.tsv. Such a row is tied to the text of the translation (src_hash): changed text = read again. A longer term goes first and takes
#      its words away ("torpedo bomber" is no "torpedo"); a term with a capital is looked for with its capitals, '|' and case of a translation do not count
#   T2 every row of glossary_allow.tsv is still needed; every term has all four languages, and texts that use it
#   T3 glossary.tsv and glossary/<lang>.tsv (tools/loc/text_checks.py K6) agree: no word one of them forbids ('avoid') is allowed by the other, and
#      a term both have (same name, or a name with 's', '(...)', or one of several with ' / ') has the same wording
#   L1 no lower-case English word of the English text stands in the translation (vi: only what cannot be a Vietnamese syllable), except words_allow.tsv
#   W1 no letters of another language: vi, th, ja, zh-TW by their scripts; Japanese within cp932, Chinese within cp950 (Big5: simplified and Japanese-only
#      characters are not in it), except words_allow.tsv
#   W2 vi: three or more plain syllables and no mark at all = typed without marks; ja: eight or more kanji, no kana and a Chinese pronoun or particle
# These are patterns: they say nothing about whether a sentence reads well. No native speaker has read the tables (24.12).
import collections, os, re, sys
REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))).replace('\\', '/')
sys.path.insert(0, REPO + '/tools/loc')
import lan, strings
LANGS = ('vi', 'ja', 'zh-TW', 'th')
DATA = REPO + '/data/loc/'
NOT_TEXT = re.compile(r'#[A-Za-z][\w.\[\]]*#|%\d|\w+://\S+|\S+@\S+')
SYLLABLE = re.compile(r'(?:ngh|ng|nh|ch|gh|gi|kh|ph|qu|th|tr|[bcdghklmnpqrstvx])?(?:[iy]?e|uo|oa|oe|ua|uy|ui|ia|ai|ao|au|ay|eo|oi|iu|ie|ye|uye|[aeiouy])(?:ch|ng|nh|[cmnpt])?$')
THAI, KANA, HAN, HANGUL, VIET = '\u0e00-\u0e7f', '\u3041-\u30fa', '\u3400-\u9fff', '\uac00-\ud7af', '\u01a0\u01a1\u01af\u01b0\u0102\u0103\u0110\u0111\u1ea0-\u1ef9'
OTHER = {'vi': THAI + KANA + HAN + HANGUL, 'th': KANA + HAN + HANGUL + VIET, 'ja': THAI + HANGUL + VIET, 'zh-TW': THAI + KANA + HANGUL + VIET}
CODEPAGE = {'ja': 'cp932', 'zh-TW': 'cp950'}
MARKED = re.compile('[\u00c0-\u01b0\u1ea0-\u1ef9]')
CHINESE = re.compile('[這們你您請讓並嗎]')


def plain(t):
    return t.replace('|', '').replace('\u200b', '').lower()


class Data:
    def __init__(self):
        self.en = {r['id']: r['en'] for r in lan.read_tsv(DATA + 'strings_en.tsv')}
        self.en.update({r['id']: r['en'] for r in lan.read_tsv(DATA + 'en_polish.tsv') if r['id'] in self.en})   # the English the player sees (layer.py writes it to .lan0): the translations say the same
        self.text = {c: {r['id']: r['text'] for r in lan.read_tsv(DATA + c + '.tsv')} for c in LANGS}
        self.terms = collections.OrderedDict()
        for r in lan.read_tsv(DATA + 'glossary.tsv'):
            self.terms.setdefault(r['term'], {})[r['lang']] = [plain(x) for x in [r['approved']] + r['also'].split(' / ') if x]
        self.reviewed = {(r['term'], r['lang'], r['id']): r for r in lan.read_tsv(DATA + 'glossary_allow.tsv')}
        self.lists = {c: lan.read_tsv(DATA + 'glossary/' + c + '.tsv') for c in LANGS}
        self.words = {(r['word'], c) for r in lan.read_tsv(DATA + 'words_allow.tsv') for c in r['langs'].split(',')}


def term_finder(terms):
    """function(English text) -> the terms in it, longest first"""
    rx = [(t, re.compile(r'\b' + re.escape(t).replace(r'\ ', '[ -]') + r'(?:s|es)?\b', 0 if t[0].isupper() else re.I)) for t in sorted(terms, key=lambda t: (-len(t), t))]

    def find(text):
        out = []
        for t, r in rx:
            if r.search(text):
                out.append(t)
                text = r.sub('\0', text)
        return out
    return find


def glossaries(d):
    """T3"""
    bad = []
    for c in LANGS:
        for r in d.lists[c]:
            names = {re.sub(r's$', '', n) for n in re.sub(r' ?\([^)]*\)', '', r['en']).split(' / ')}
            use = [plain(w) for w in re.sub(r' ?\([^)]*\)', '', r['use']).split(' / ')]
            for t, by in d.terms.items():
                have = by.get(c, [])
                for a in filter(None, r['avoid'].split(' / ')):
                    bad += ['T3 %s: glossary.tsv allows "%s" for "%s", glossary/%s.tsv says avoid "%s"' % (c, w, t, c, a) for w in have if plain(a) in w]
                if t in names and have and not any(have[0] in u or u in have[0] for u in use):
                    bad.append('T3 %s: "%s" is "%s" in glossary.tsv and "%s" in glossary/%s.tsv' % (c, t, have[0], r['use'], c))
    return bad


def check(d):
    bad, used, seen = glossaries(d), set(), collections.Counter()
    find = term_finder(d.terms)
    for t, by in d.terms.items():
        for c in LANGS:
            if not by.get(c):
                bad.append('T2 glossary.tsv: "%s" has no wording for %s' % (t, c))
    for i, e in d.en.items():
        terms = find(e)
        seen.update(terms)
        words = set(re.findall(r'[a-z]{3,}', NOT_TEXT.sub(' ', e)))
        for c in LANGS:
            text = d.text[c].get(i)
            if not text or text == e:                                              # the English on purpose: english_allow.tsv, tools/loc/layer.py C1
                continue
            low = plain(text)
            for t in terms:
                if any(w in low for w in d.terms[t].get(c, [])):
                    continue
                row = d.reviewed.get((t, c, i))
                if row and row['text'] == strings.src_hash(text):
                    used.add((t, c, i))
                else:
                    bad.append('T1 %s %s: "%s" is not "%s"%s: %s' % (c, i, t, d.terms[t].get(c, ['?'])[0], ' (the reviewed text has changed)' if row else '', text[:70]))
            body = NOT_TEXT.sub(' ', text)
            for w in set(re.findall(r'(?<![^\W_])(?<![\'.-])[a-z]{3,}(?![^\W_])' if c == 'vi' else r"(?<![A-Za-z0-9'.-])[a-z]{3,}(?![A-Za-z0-9])", body)):
                if w in words and (w, c) not in d.words and not (c == 'vi' and SYLLABLE.match(w)):
                    bad.append('L1 %s %s: the English word "%s" is left over: %s' % (c, i, w, text[:70]))
            for ch in sorted(set(re.findall('[%s]' % OTHER[c], text))):
                bad.append('W1 %s %s: U+%04X is of another language: %s' % (c, i, ord(ch), text[:50]))
            if c in CODEPAGE:
                for ch in sorted(set(re.findall('[%s]' % HAN, text))):
                    try:
                        ch.encode(CODEPAGE[c])
                    except UnicodeEncodeError:
                        if (ch, c) not in d.words:
                            bad.append('W1 %s %s: U+%04X is not in %s: %s' % (c, i, ord(ch), CODEPAGE[c], text[:50]))
            if c == 'vi' and not MARKED.search(text) and sum(bool(SYLLABLE.match(w)) for w in re.findall(r'(?<![^\W_])[a-z]{2,}(?![^\W_])', body)) >= 3:
                bad.append('W2 vi %s: no mark in the whole text: %s' % (i, text[:70]))
            if c == 'ja' and CHINESE.search(text) and not re.search('[%s]' % KANA, text) and len(re.findall('[%s]' % HAN, text)) >= 8:
                bad.append('W2 ja %s: reads like Chinese: %s' % (i, text[:70]))
    for k in d.reviewed:
        if k not in used:
            bad.append('T2 glossary_allow.tsv: not needed any more, or the text changed: %s %s %s' % k)
        if len(d.reviewed[k]['reason']) < 8:
            bad.append('T2 glossary_allow.tsv: a reason, please: %s %s %s' % k)
    bad += ['T2 glossary.tsv: no text uses "%s"' % t for t in d.terms if not seen[t]]
    return bad


def plants(d):
    """each fault put into the real tables, one at a time"""
    find = term_finder(d.terms)

    def row(c, term, has):
        return next(i for i, e in d.en.items() if term in find(e) and has in d.text[c].get(i, '') and (term, c, i) not in d.reviewed)
    dest, sub = row('vi', 'destroyer', 'hu trục hạm'), row('ja', 'submarine', '潜水艦')
    held = next(k for k in d.reviewed if k[1] == 'th')
    calls = [i for i, e in d.en.items() if e == 'Capture the bases of Okinawa'] or [sub]
    zh = row('zh-TW', 'destroyer', '驅逐艦')
    faults = [('other_word', 'T1 vi', 'vi', dest, lambda t: re.sub('[Kk]hu trục hạm', 'tàu phóng lôi', t)),
              ('reviewed_changed', 'T1 th', 'th', held[2], lambda t: t + '!'),
              ('left_over', 'L1 vi', 'vi', calls[0], lambda t: 'Capture the bases ở Okinawa'),
              ('left_over_th', 'L1 th', 'th', calls[0], lambda t: t + ' the bases'),
              ('chinese_in_ja', 'W2 ja', 'ja', calls[0], lambda t: '請佔領沖繩島上所有敵軍基地'),
              ('simplified_in_zh', 'W1 zh-TW', 'zh-TW', zh, lambda t: t.replace('驅逐艦', '驱逐舰')),
              ('kana_in_zh', 'W1 zh-TW', 'zh-TW', calls[0], lambda t: t + 'せよ'),
              ('thai_in_vi', 'W1 vi', 'vi', calls[0], lambda t: 'ยึดฐานบน Okinawa'),
              ('vi_no_marks', 'W2 vi', 'vi', calls[0], lambda t: 'Chiem cac can cu tren dao Okinawa')]
    ok = True
    for name, rule, c, i, change in faults:
        old = d.text[c][i]
        d.text[c][i] = change(old)
        hit = [b for b in check(d) if b.startswith(rule) and i in b]
        d.text[c][i] = old
        print('  plant %-17s %s' % (name, 'caught: ' + ascii(hit[0])[1:130] if hit else 'NOT CAUGHT'))
        ok &= bool(hit)
    d.reviewed['destroyer', 'vi', dest] = {'text': '0', 'reason': 'planted for the test'}
    hit = [b for b in check(d) if b.startswith('T2') and dest in b]
    del d.reviewed['destroyer', 'vi', dest]
    print('  plant %-17s %s' % ('stale_exception', 'caught' if hit else 'NOT CAUGHT'))
    ok &= bool(hit)
    for name, t, c, wrong in (('two_wordings', 'Okinawa', 'th', 'โอกินาวา'), ('avoided_word', 'submarine', 'zh-TW', '潛艇')):
        old = d.terms[t][c]
        d.terms[t][c] = [wrong] + old[1:] if name == 'two_wordings' else old + [wrong]
        hit = [b for b in check(d) if b.startswith('T3 ' + c) and t in b]
        d.terms[t][c] = old
        print('  plant %-17s %s' % (name, 'caught' if hit else 'NOT CAUGHT'))
        ok &= bool(hit)
    return ok


def main():
    d = Data()
    bad = check(d)
    for b in bad:
        print('FAIL', ascii(b)[1:-1])
    if not bad:
        print('loc_words OK: %d terms, %d reviewed exceptions, %s texts' % (len(d.terms), len(d.reviewed), ' '.join('%s %d' % (c, len(d.text[c])) for c in LANGS)))
    return 0 if not bad and ('--selftest' not in sys.argv or plants(d)) else 1


if __name__ == '__main__':
    sys.exit(main())
