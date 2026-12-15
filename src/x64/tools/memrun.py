import subprocess,collections
c=collections.Counter()
for i in range(60):
    o=subprocess.run([r'C:\BSP\Battlestation Pacifics\MOD\agents\sub\guest64\memtest.exe'],capture_output=True).stdout.decode(); c[o[o.index('image'):o.index(', free')]]+=1
print(c); print(o)
