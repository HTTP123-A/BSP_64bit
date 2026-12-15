# copy_out.py FOLDER - takes the finished build of another clone of the same commit, so that build.py here has nothing to compile:   python -B tools/build/copy_out.py C:\other\clone
# Refuses when the other clone is at another commit, has changed files, or its last build is not of this commit. Nothing else in out\ is touched.
import os, shutil, subprocess, sys, time
HERE = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); FROM = os.path.abspath(sys.argv[1]); t = time.time()
def git(d, *a): return subprocess.run(['git', '-C', d, *a], capture_output=True, text=True, check=True).stdout.strip()
for d in (HERE, FROM):
    if git(d, 'status', '--porcelain', '--untracked-files=no'): sys.exit('changed files in ' + d)
commit = git(HERE, 'rev-parse', 'HEAD')
if git(FROM, 'rev-parse', 'HEAD') != commit: sys.exit('another commit in ' + FROM)
built = FROM + '/out/stamps/built'
if not os.path.exists(built) or open(built).read() != commit: sys.exit('the last build in %s is not of this commit: run build.py there' % FROM)
def tree(name):                                                              # plain copy with the time of now: newer than the sources; .dep files name sources by full path
    for a, _, files in os.walk(FROM + '/out/' + name):
        to = HERE + '/out/' + os.path.relpath(a, FROM + '/out'); os.makedirs(to, exist_ok=True)
        for f in files:
            if f.endswith('.dep'):
                s = open(a + '/' + f).read(); out = []
                for l in s.split('\n'): out.append(HERE.lower() + l[len(FROM):] if l.lower().startswith(FROM.lower() + '\\') else l)
                open(to + '/' + f, 'w').write('\n'.join(out))
            else: shutil.copyfile(a + '/' + f, to + '/' + f)
os.makedirs(HERE + '/out', exist_ok=True)
for f in ('env64.json', 'bsp_guest.exe', 'bsp_guest.json', 'image.txt', 'host.txt'):
    if os.path.exists(FROM + '/out/' + f): shutil.copyfile(FROM + '/out/' + f, HERE + '/out/' + f)
for n in ('image', 'gen', 'shaders', 'wrap', 'obj', 'bin', 'stamps'): time.sleep(.05); tree(n)     # in the order of the build
print('copied in %.0f s' % (time.time() - t))
