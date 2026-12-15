# o2_build.py : image.bin and the translated set of run.py's variant o2, built only, nothing is started (for storm.py)
import sys,os,glob; sys.argv=sys.argv[:1]; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import run as R
if __name__=='__main__':
    d=R.build32('o2'); code,entry=R.merge(d); R.lift(d,code,False); open(d+'/entry.txt','w').write('%08X'%entry); I=['/nologo','/EHsc','/std:c++20','/GS-','/Iruntime','/c','/w']
    for f in sorted(glob.glob(d+'/gen/*.cpp')): R.sh('64','cl.exe',*I,'/Od' if 'table' in f else '/O1',f,'/Fo'+f[:-4]+'.obj')
    print('entry %08X'%entry,len(glob.glob(d+'/gen/*.obj')),'objects')
