# split.py NAME ... : table from obj/ft/NAME.log: per window of 200 frames in the mission; mean over the mission seconds lo..hi, weighted by time
import re,sys
for n in sys.argv[1:]:
    L=open('obj/ft/%s.log'%n,errors='replace').read(); R=[tuple(map(float,m)) for m in re.findall(r'ring: frame \d+: ([\d.]+) frames a second, ([\d.]+) ms a frame, slowest ([\d.]+), ([\d.]+) ms of it.*?([\d.]+) of the renderer.s time is Present, (\d+) draws and (\d+) KB a frame, mission clock ([\d.]+)',L)]
    snd=[float(x) for x in re.findall(r'sound: ([\d.]+) ms an update',L)]
    print(n,'sound %.2f'%(sum(snd)/max(1,len(snd))))
    for f,ms,wo,r,p,d,kb,t in R: print('   %5.1f s  %5.1f ms = game+recording %5.1f, renderer %5.1f, Present %.1f | slowest %.0f, %d draws, %d KB'%(t,ms,ms-r,r-p,p,wo,d,kb))
