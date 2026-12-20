import os,time,json,shutil,re
M=r'C:\BSP\Battlestation Pacifics\MOD'; G=r'C:\BSP\BSP_Source\out\game'; L=G+r'\bsp_ultra.log'; t0=time.time(); J=M+r'\analysis\dash\progress_stages.json'
while time.time()-t0<3*3600:
    try: t=open(L,encoding='utf-8',errors='replace').read()
    except OSError: t=''
    s=t.rsplit('bsp_ultra loaded md5 ',1)
    if len(s)==2 and s[1].upper().startswith('B9D90C92') and 'BSPCHECK' in s[1]:
        time.sleep(60); n='B9D90C92_'+time.strftime('%Y%m%d_%H%M%S')+'_MAIN'; P=M+'\\analysis\\progress_logs\\'+n
        t=open(L,encoding='utf-8',errors='replace').read(); i=t.rfind('bsp_ultra loaded md5 '); open(P+'.log','w',encoding='utf-8').write(t[t.rfind('\n',0,i)+1:]); shutil.copy2(G+r'\bsp_ultra.ini',P+'.ini')
        d=json.load(open(J,encoding='utf-8')); shutil.copy2(J,J+'.bak_preA69')
        d['user_test']=dict(dll='B9D90C92',log=n+'.log',label='A69 (BSP_Source)',note='cài 13/12 16:48 theo lệnh user: A68 + fast_leaves + fast_scene bật, bản tăng tốc cho súng tắt; laptop so khớp sau',minus=[])
        json.dump(d,open(J+'.new','w',encoding='utf-8'),ensure_ascii=False,indent=1); os.replace(J+'.new',J); print(time.strftime('%H:%M:%S'),'stage set',n,'hooked lines',t[i:].count(': hooked ')); break
    time.sleep(10)
else: print('no start of A68 in 3 h')
