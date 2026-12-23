# fev.py - read sound\events\planes.fev (FEV1 0x370000) like src/x64/imports/fmod_events.h load_project, with every field the mixer uses.
import struct

def read(path):
    d = open(path, 'rb').read(); at = [0]
    def g(fmt):
        v = struct.unpack_from(fmt, d, at[0]); at[0] += struct.calcsize(fmt); return v[0]
    u = lambda: g('<I'); f = lambda: g('<f'); h = lambda: g('<h')
    def s():
        n = u(); r = d[at[0]:at[0] + n]; at[0] += n; return r.rstrip(b'\0').decode('latin1')
    def user():
        for _ in range(u()):
            s()
            if u() == 2: s()
            else: u()
    def category():
        s(); [u() for _ in range(4)]
        for _ in range(u()): category()
    events = {}
    def event(path):
        u(); name = s(); raw = [u() for _ in range(32)]; prop = [struct.unpack('<f', struct.pack('<I', x))[0] for x in raw]; layers = []
        for _ in range(u()):
            h(); h(); param = h(); ns = h(); ne = h(); snds = []; envs = []
            for _ in range(ns):
                sd = h() & 0xFFFF; start = f(); ln = f(); linear = u(); loop = u(); u(); autop = u(); ref, atmin, fine, vol, fin, fout = [f() for _ in range(6)]; tin = u(); tout = u()
                snds.append(dict(set=sd, start=start, len=ln, linear=linear, loop=loop, autop=autop, vol=vol, fin=fin, fout=fout))
            for _ in range(ne):
                u(); dsp = s(); u(); kind = u(); pts = [(f(), f(), u()) for _ in range(u())]; ep = u(); u(); envs.append(dict(dsp=dsp, kind=kind, pts=pts, param=ep))
            layers.append(dict(param=param, sounds=snds, envs=envs))
        params = []
        for _ in range(u()):
            n = s(); vel, lo, hi = f(), f(), f(); fl = u(); seek = f(); u(); hold = [f() for _ in range(u())]; params.append(dict(name=n, vel=vel, lo=lo, hi=hi, flags=fl))
        user()
        for _ in range(u()): s()
        events[(path + '/' + name).lower()] = dict(name=name, raw=raw, prop=prop, layers=layers, params=params)
    def group(path):
        name = s(); user(); ng = u(); ne = u()
        for _ in range(ng): group(path + '/' + name)
        for _ in range(ne): event(path + '/' + name)
    assert u() == 0x31564546 and u() == 0x370000
    u(); u(); project = s()
    for _ in range(u()): u(); u(); s()
    category()
    for _ in range(u()): group(project)
    props = [[f() for _ in range(15)] for _ in range(u())]
    sets = []
    for _ in range(u()):
        s(); p = u(); waves = []
        for _ in range(u()):
            u(); w = u(); s(); waves.append(dict(bank=s(), index=u(), weight=w)); u()
        sets.append(dict(prop=p, waves=waves))
    return events, props, sets

if __name__ == '__main__':
    import sys
    ev, props, sets = read(sys.argv[1])
    for k, e in sorted(ev.items()):
        if '/muzzle/' not in k: continue
        p = e['prop']
        print('%s vol %.2f pitch %.2f rndpitch %.3f rndvol %.2f maxPlay %d min %.0f max %.0f oneshot %s' % (k, p[0], p[1], p[2], p[3], e['raw'][5], p[7], p[8], e['raw'][13]))
        for par in e['params']: print('   param', par)
        for L in e['layers']:
            for sd in L['sounds']:
                st = sets[sd['set']]; pr = props[st['prop']]
                print('   snd', {x: (round(y, 3) if isinstance(y, float) else y) for x, y in sd.items()}, [ (w['bank'], w['index'], w['weight']) for w in st['waves']], 'wvol %.2f vrand %.2f prand %.3f' % (pr[4], pr[8], pr[13]))
            for en in L['envs']: print('   env', en['dsp'], en['kind'], en['pts'])
