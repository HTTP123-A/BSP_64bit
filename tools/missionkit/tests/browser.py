"""browser.py - a real browser for the tests of the page (mk.py view / edit): Chrome or Edge without a window, driven over its own pipe (no library, no network port).
  with Browser() as b: b.open(path); b.js('1 + 1'); b.drag((x0, y0), (x1, y1)); b.shot(png); file = b.download(lambda: b.click(css))
find() = the program or None: BSP_BROWSER, or the usual places of Linux and Windows. The pipe (--remote-debugging-pipe, file numbers 3 and 4) is for POSIX; on Windows
b is not there and the tests say that they were skipped."""
import base64, json, os, shutil, subprocess, sys, tempfile, time
from pathlib import Path

NAMES = ('google-chrome', 'google-chrome-stable', 'chromium', 'chromium-browser', 'microsoft-edge')


def find():
    if os.environ.get('BSP_BROWSER'): return os.environ['BSP_BROWSER']
    if os.name == 'nt':
        for r in (os.environ.get('ProgramFiles'), os.environ.get('ProgramFiles(x86)'), os.environ.get('LocalAppData')):
            for f in ('Google/Chrome/Application/chrome.exe', 'Microsoft/Edge/Application/msedge.exe'):
                if r and (Path(r) / f).is_file(): return str(Path(r) / f)
        return None
    return next((p for p in map(shutil.which, NAMES) if p), None)


class Browser:
    def __init__(b, size=(1600, 1000), exe=None):
        if os.name == 'nt': raise RuntimeError('the pipe to the browser needs POSIX')
        b.dir = tempfile.mkdtemp(prefix='mk_browser_'); b.down = os.path.join(b.dir, 'down'); os.mkdir(b.down)
        r3, b.w = os.pipe(); b.r, w4 = os.pipe()
        def fds(): os.dup2(r3, 13); os.dup2(w4, 14); os.dup2(13, 3); os.dup2(14, 4)
        env = {k: v for k, v in os.environ.items() if k not in ('DISPLAY', 'WAYLAND_DISPLAY')}
        b.p = subprocess.Popen([exe or find(), '--headless=new', '--remote-debugging-pipe', '--no-first-run', '--disable-gpu', '--disable-background-networking', '--disable-sync', '--disable-component-update',
                                '--no-default-browser-check', '--hide-scrollbars', '--user-data-dir=' + os.path.join(b.dir, 'profile'), '--window-size=%d,%d' % size, 'about:blank'],
                               preexec_fn=fds, close_fds=False, env=env, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        os.close(r3); os.close(w4); b.n = 0; b.buf = b''; b.events = []; b.session = None; b.saved = 0
        page = next(t for t in b.call('Target.getTargets')['targetInfos'] if t['type'] == 'page')
        b.session = b.call('Target.attachToTarget', targetId=page['targetId'], flatten=True)['sessionId']
        for d in ('Page', 'Runtime', 'Log'): b.call(d + '.enable')
        b.call('Browser.setDownloadBehavior', root=True, behavior='allow', downloadPath=b.down, eventsEnabled=True)

    def __enter__(b): return b
    def __exit__(b, *a):
        try: b.call('Browser.close', root=True)
        except (RuntimeError, OSError): pass
        try: b.p.wait(10)
        except subprocess.TimeoutExpired: b.p.kill(); b.p.wait()
        shutil.rmtree(b.dir, ignore_errors=True)

    def read(b):
        import select
        while b'\0' not in b.buf:
            if not select.select([b.r], [], [], 60)[0]: raise RuntimeError('the browser does not answer')
            d = os.read(b.r, 1 << 20)
            if not d: raise RuntimeError('the browser is gone')
            b.buf += d
        m, b.buf = b.buf.split(b'\0', 1); return json.loads(m)

    def call(b, method, root=False, **params):
        b.n += 1; n = b.n; m = dict(id=n, method=method, params=params)
        if b.session and not root: m['sessionId'] = b.session
        os.write(b.w, json.dumps(m).encode() + b'\0') if len(json.dumps(m)) < 60000 else os.fdopen(os.dup(b.w), 'wb').write(json.dumps(m).encode() + b'\0')
        while True:
            r = b.read()
            if r.get('id') == n:
                if 'error' in r: raise RuntimeError('%s: %s' % (method, r['error']))
                return r['result']
            b.events.append(r)

    def open(b, path):
        b.events.clear(); b.call('Page.navigate', url=Path(path).resolve().as_uri())
        t = time.time()
        while not b.js('document.readyState == "complete" && typeof D == "object"'):
            if time.time() - t > 30: raise RuntimeError('the page does not load: %s' % b.faults())
            time.sleep(.05)
        b.js('new Promise(r => { const t = setInterval(() => { if (pics.every(p => p.g)) { clearInterval(t); requestAnimationFrame(() => r(1)) } }, 20) })')

    def js(b, code):
        r = b.call('Runtime.evaluate', expression=code, awaitPromise=True, returnByValue=True)
        if 'exceptionDetails' in r: raise RuntimeError(json.dumps(r['exceptionDetails'])[:600])
        return r['result'].get('value')

    def faults(b):
        """errors of the page and requests to anywhere else"""
        return [json.dumps(e['params'])[:300] for e in b.events if e.get('method') in ('Runtime.exceptionThrown', 'Log.entryAdded')]

    def mouse(b, kind, x, y, buttons=0, **k): b.call('Input.dispatchMouseEvent', type=kind, x=x, y=y, button='left' if kind != 'mouseMoved' or buttons else 'none', buttons=buttons, clickCount=1 if kind != 'mouseMoved' else 0, **k)
    def drag(b, a, z, steps=6):
        b.mouse('mouseMoved', *a); b.mouse('mousePressed', *a, buttons=1)
        for i in range(1, steps + 1): b.mouse('mouseMoved', a[0] + (z[0] - a[0]) * i / steps, a[1] + (z[1] - a[1]) * i / steps, buttons=1)
        b.mouse('mouseReleased', *z)
    def click_at(b, x, y): b.mouse('mouseMoved', x, y); b.mouse('mousePressed', x, y, buttons=1); b.mouse('mouseReleased', x, y)
    def where(b, css): return b.js('(e => { if (!e) return null; e.scrollIntoView({block: "center"}); const r = e.getBoundingClientRect(); return [r.x + r.width / 2, r.y + r.height / 2] })(document.querySelector(%s))' % json.dumps(css))
    def click(b, css):
        p = b.where(css)
        if not p: raise RuntimeError('nothing on the page is ' + css)
        b.click_at(*p)
    def type(b, css, text):
        """types into a field and leaves it, as a person does"""
        b.click(css); b.js('document.querySelector(%s).select()' % json.dumps(css)); b.call('Input.insertText', text=text); b.js('document.activeElement.blur()')

    def download(b, act, wait=15):
        b.events.clear(); act(); t = time.time()
        while time.time() - t < wait:
            b.js('1'); done = [e['params']['filePath'] for e in b.events if e.get('method') == 'Browser.downloadProgress' and e['params'].get('state') == 'completed' and e['params'].get('filePath')]
            if done: b.saved += 1; to = os.path.join(b.dir, '%d_%s' % (b.saved, os.path.basename(done[0]))); os.replace(done[0], to); return to
            time.sleep(.05)
        raise RuntimeError('no file came')

    def shot(b, png): Path(png).write_bytes(base64.b64decode(b.call('Page.captureScreenshot', format='png')['data']))
