"""Check the next-stage localization sources against the audited release."""
from pathlib import Path
import re, sys
here = Path(__file__).resolve().parent
sys.path.insert(0,str(here.parent/'loc'))
import lan, strings

loc = here.parents[1]/'data/loc'
codes = ['en','vi','ja','zh-TW','th']
before = lan.read_tsv(here/'objectives_audit.tsv')
source = {r['id']:r['en'] for r in lan.read_tsv(loc/'strings_en.tsv')}
changes = {r['id']:{'en':r['en']} for r in lan.read_tsv(loc/'en_polish.tsv')
           if r['reason']=='Mission objective clarity and Lua conditions'}
for c in codes[1:]:
    trans = {r['id']:r for r in lan.read_tsv(loc/(c+'.tsv'))}
    for key,row in changes.items():
        t = trans[key]
        if t['src']!=strings.src_hash(source[key]):
            raise ValueError('stale '+c+' '+key)
        row[c] = t['text'].replace('|','') if c=='th' else t['text']
newmis = here.parent/'newmis'
bismarck, = [r for r in lan.read_tsv(newmis/'loc.tsv') if r['en'].startswith("Keep Bismarck's hull")]
for file in ['texts.py','lua/ww2_denmark_strait.lua']:
    if bismarck['en'] not in (newmis/file).read_text('utf8'):
        raise ValueError(file)
for k in ['FE.mtree_ww2dmst_obj_s2','missionglobals.newmis_dstrait_sec2']:
    changes[k] = dict(bismarck,th=bismarck['th'].replace('|',''))

def tokens(text):
    return sorted(re.findall(r'#[^#]+#|%[dsif]|%',text))

out = []
for r in before:
    if r['key'] not in changes:
        continue
    for c,v in changes[r['key']].items():
        old = r[c]
        if not v.strip() or tokens(old)!=tokens(v):
            raise ValueError((r['key'],c,old,v))
    out.append({**{k:r[k] for k in ['mission','kind','num','where','key']},**changes[r['key']]})
if set(changes)!={r['key'] for r in out}:
    raise ValueError('source ID absent from audit')
print(len(changes),'keys,',len(out),'uses, 5 languages, tokens OK (the room on screen: tools/loc/text_checks.py K7)')
if '--write' in sys.argv:
    lan.write_tsv(here/'objectives_revisions.tsv',list(out[0]),out)
