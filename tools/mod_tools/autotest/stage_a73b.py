import os,time,json,shutil,re
M=r'C:\BSP\Battlestation Pacifics\MOD'; G=r'C:\BSP\BSP_Source\out\game'; L=M+r'\analysis\campaign_matrix\a73x_e\cases\bsp_ultra.log'; t0=time.time(); J=M+r'\analysis\dash\progress_stages.json'
while time.time()-t0<3*3600:
    try: t=open(L,encoding='utf-8',errors='replace').read()
    except OSError: t=''
    s=t.rsplit('bsp_ultra loaded md5 ',1)
    if len(s)==2 and s[1].upper().startswith('B6B2AA98') and 'BSPCHECK' in s[1]:
        time.sleep(60); n='B6B2AA98_'+time.strftime('%Y%m%d_%H%M%S')+'_MAIN'; P=M+'\\analysis\\progress_logs\\'+n
        t=open(L,encoding='utf-8',errors='replace').read(); i=t.rfind('bsp_ultra loaded md5 '); open(P+'.log','w',encoding='utf-8').write(t[t.rfind('\n',0,i)+1:]); shutil.copy2(G+r'\bsp_ultra.ini',P+'.ini')
        d=json.load(open(J,encoding='utf-8')); shutil.copy2(J,J+'.bak_preBack73')
        d['user_test']=dict(dll='B6B2AA98',log=n+'.log',label='A73 (BSP_Source)',note='A73 đang chơi; A74 đã lùi 19:22 (văng khi nạp màn), log từ bài thử ngắn trên máy chính (cùng DLL)',minus=[])
        json.dump(d,open(J+'.new','w',encoding='utf-8'),ensure_ascii=False,indent=1); os.replace(J+'.new',J); print(time.strftime('%H:%M:%S'),'stage set',n,'hooked lines',t[i:].count(': hooked ')); break
    time.sleep(10)
else: print('no start of A68 in 3 h')
