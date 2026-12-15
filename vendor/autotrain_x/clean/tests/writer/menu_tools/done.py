import re,json,pathlib
p=pathlib.Path('C:/BSP/Battlestation Pacifics/MOD/agents/sub/menu64/clean/own/menu'); s=set()
for f in p.rglob('*.cpp'): s|={int(x,16) for x in re.findall(r'(?:MENU_\w+|MENU_ROW2)\(0x([0-9A-F]{6})',f.read_text(encoding='utf8'))}
json.dump(sorted(s),open('done.json','w')); print(len(s))
