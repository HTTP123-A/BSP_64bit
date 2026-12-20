# DX11: one recording (30 frames) of the full harbour scene, A58 g0, laptop, after the A58 checks. 4 h limit
import sys,os,glob,time,shutil,re
sys.path.insert(0,r'C:\BSP\Battlestation Pacifics\MOD\tools\bsptool'); import group_gate as G
sys.path.insert(0,G.HYB+r'\tools'); import make_test_copy as MT
C=G.HYB+r'\out\game_big3'; d=C+r'\_variants\G'; S=G.MOD+r'\pipeline\staged_a58'; assert os.path.isdir(d)
for v,n in (('G','bsp_ultra.ini'),('Y','y1_raw_records.ini'),('Z','y2_raw_records_light_lock.ini')):
    d=C+'\\_variants\\'+v; os.makedirs(d,exist_ok=True); shutil.copy2(S+r'\bsp_ultra.dll',d); f=d+r'\bsp_ultra.ini'; shutil.copy2(S+'\\'+n,f); MT.ini_set(f,'crash','dump_dir',r'D:\BSP_dumps\game_big3'); MT.ini_set(f,'crash','no_gpf_box','1')
[MT.ini_set(C+'\\_variants\\'+v+r'\bsp_ultra.ini','r4',a,b) for v in 'GYZ' for a,b in (('trace','1'),('trace_frames','3'))]
t0=time.time(); k='SKY_Y2'; s=G.gate_spec(k,'game_big3','laptop',400); s['game_dir'].update(script='analysis/automation/scenarios/harbour.ps1',args='-Run sky_y2 -Label sky_y2 -Seq GZYGZGZGZG -SamplerSeq none -Seconds 8 -Sky',timeout_min=110); s['timeout_min']=110; s['pass']={'must':['CMATRIX done'],'must_not':['DLL mismatch'],'checks':['hb_passes>=10','hb_bad==0']}; G.put(s,G.SIDE); print(time.strftime('%H:%M:%S'),'queued',flush=True)
while not glob.glob(G.REP+rf'\{k}_2*.md'):
    if time.time()-t0>14400: sys.exit('time limit')
    time.sleep(4)
print(time.strftime('%H:%M:%S'),G.report(k,t0).splitlines()[0]); print(open(G.MOD+r'\analysis\campaign_matrix\sky_y2\harbour.txt',encoding='utf-8-sig').read())
