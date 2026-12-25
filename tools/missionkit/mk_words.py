"""mk_words.py - conditions and effects of a mission script in plain Vietnamese. The base class Words of mk_ask.Ask (values, times and phases are there).

cond(node, pol, env, ctx) -> (t, ok): t = text ("\\x01" stands between subject and predicate: join() puts equal predicates together), True / False (always so) or
None (nothing a reader needs: the phase, EndMission, a once-only flag); ok False = something in it was not understood: the text then holds HOLE and the condition is noted
in `unread`. Nothing is guessed: what has no rule here is not understood. ctx = Ctx. All distances are engine metres, seconds are game seconds."""
import re

A = None                                                                                       # mk_ask, set by it: the helpers for the tree

OPS = {'==': lambda a, b: a == b, '~=': lambda a, b: a != b, '<': lambda a, b: a < b, '>': lambda a, b: a > b, '<=': lambda a, b: a <= b, '>=': lambda a, b: a >= b}
NEG = {'==': '~=', '~=': '==', '<': '>=', '>=': '<', '>': '<=', '<=': '>'}
FLIP = {'==': '==', '~=': '~=', '<': '>', '>': '<', '<=': '>=', '>=': '<='}
HOLE = '[điều kiện chưa dịch được]'                                                              # inside this module only: what is shown is a quote
def quote(line, text, last):
    """a condition nobody could put into words, as the script has it: the reader sees where to look"""
    text = re.sub(r'\s+', ' ', text); text = text if len(text) <= 90 else text[:87] + '...'; return '[dòng %d: %s]' % (line, text) if 0 < line <= last else '[%s]' % text
CAT = {'ship': ('tàu', 'chìm', 'còn nổi'), 'sub': ('tàu ngầm', 'chìm', 'chưa bị diệt'), 'plane': ('máy bay', 'bị bắn rơi', 'còn bay'), 'ground': ('công trình', 'bị phá hủy', 'chưa bị phá hủy'),
       None: ('đơn vị', 'bị diệt', 'chưa bị diệt')}
GONE = {v[1]: v[2] for v in CAT.values()}
ALIVE = {v[2] for v in CAT.values()} | {'đều ' + v[2] for v in CAT.values()}
ALIVE.add('đã xuất hiện'); OPEN = re.compile(r'mục tiêu (chính|phụ|ẩn) \d+\x01(đang mở|chưa ngã ngũ|chưa hoàn thành)$')
PARTY = {0: 'Đồng Minh', 1: 'Nhật', 2: 'trung lập'}
SIDE = {'Allied': 'Đồng Minh', 'Japanese': 'Nhật', 'Neutral': 'trung lập'}
SIDES = {'Allied': 0, 'Japanese': 1, 'Neutral': 2}
LEVEL = {'primary': 'mục tiêu chính', 'secondary': 'mục tiêu phụ', 'hidden': 'mục tiêu ẩn'}
DIFF = {0: 'Tân binh', 1: 'Thường', 2: 'Lão luyện'}
LEVELS = re.compile('độ khó (%s)( hoặc (%s))*' % (('|'.join(DIFF.values()),) * 2))
TYPE = {'battleship': 'thiết giáp hạm', 'mothership': 'tàu sân bay', 'cruiser': 'tuần dương hạm', 'destroyer': 'khu trục hạm', 'cargo': 'tàu hàng', 'torpedoboat': 'tàu phóng lôi', 'submarine': 'tàu ngầm',
        'landingship': 'tàu đổ bộ', 'airfield': 'sân bay', 'commandbuilding': 'sở chỉ huy', 'landfort': 'ụ pháo', 'shipyard': 'xưởng tàu', 'fighter': 'tiêm kích', 'divebomber': 'máy bay bổ nhào',
        'levelbomber': 'máy bay ném bom', 'torpedobomber': 'máy bay phóng lôi', 'kamikaze': 'máy bay cảm tử', 'smallreconplane': 'thủy phi cơ trinh sát', 'largereconplane': 'máy bay trinh sát', 'reconplane': 'máy bay trinh sát'}
KIND = {'ship': 'tàu', 'plane': 'máy bay', 'submarine': 'tàu ngầm', 'mothership': 'tàu sân bay'}
AROUND = {'luaGetShipsAround': 'tàu', 'luaGetShipsAroundCoordinate': 'tàu', 'luaGetPlanesAround': 'máy bay', 'luaGetPlanesAroundCoordinate': 'máy bay'}
ORDER = {'retreat': 'rút lui', 'moveonpath': 'đi theo đường vạch sẵn', 'land': 'hạ cánh', 'attackmove': 'đi đánh', 'strafe': 'bắn phá', 'torpedo': 'thả ngư lôi', 'stop': 'đứng yên', 'moveto': 'đi tới điểm đã định', 'divebomb': 'bổ nhào'}
DIST = ('luaGetDistance', 'luaGetDistance3D')
HIT = {'TORPEDO': 'ngư lôi', 'BOMB': 'bom', 'ROCKET': 'rocket', 'KAMIKAZE': 'máy bay cảm tử', 'ARTILLERY': 'đạn pháo', 'DEPTHCHARGE': 'bom chìm'}
# rules.fields and objectives[].rule of the kit missions, English text -> Vietnamese. yes: a sentence, n: a number of something. A text that is not here is shown as it is
FIELD = {
    # Dunkirk
    'half of the living little ships lie at their places (or none is left)': ('yes', 'ít nhất một nửa số tàu nhỏ còn nổi đã vào chỗ (hoặc không còn chiếc nào)'),
    'every little ship, trawler and coaster is full, or nobody is left on the beach': ('yes', 'mọi tàu nhỏ, tàu cá và tàu hàng ven bờ đã đầy người, hoặc trên bãi không còn ai'),
    'the destroyers have 600 men or more and left the mole 15 s ago, or nobody is left on the beach': ('yes', 'các khu trục hạm đã chở từ 600 người và rời cầu tàu được 15 giây, hoặc trên bãi không còn ai'),
    'a route is chosen and no ship at sea has men aboard': ('yes', 'đã chọn đường về và không còn tàu nào ngoài biển chở người'),
    'men on the beach': ('n', 'số người còn trên bãi'), 'men on ships': ('n', 'số người trên tàu'), 'men brought home': ('n', 'số người đã về tới nhà'), 'men lost': ('n', 'số người đã mất'),
    'planes shot down': ('n', 'số máy bay đã bắn rơi'), 'planes wanted': ('n', 'số máy bay cần bắn rơi'), 'submarines sunk': ('n', 'số tàu ngầm đã đánh chìm'), 'submarines wanted': ('n', 'số tàu ngầm cần đánh chìm'),
    'personnel ships with half their hull or more': ('n', 'số tàu chở quân còn từ nửa thân tàu'), 'little ships at their places': ('n', 'số tàu nhỏ đã vào chỗ'), 'little ships afloat': ('n', 'số tàu nhỏ còn nổi'),
    'ships at sea with men aboard': ('n', 'số tàu ngoài biển còn chở người'), 'men on the selected ship': ('n', 'số người trên tàu đang chọn'), 'her room': ('n', 'sức chứa của tàu đang chọn'),
    # Normandy
    'strongpoints above the beach that still stand (18)': ('n', 'số ổ đề kháng trên bãi còn lại (trong 18)'), 'casemates of Pointe du Hoc left (6)': ('n', 'số ụ pháo Pointe du Hoc còn lại (trong 6)'), 'of WN72 and WN61': ('n', 'số ụ pháo WN72 và WN61 còn lại'),
    'planes of stage 2 shot down, not those that went home': ('n', 'số máy bay của bước 2 bị bắn rơi (không tính chiếc bay về)'),
    'every B-17 squadron has dropped its bombs 25 s ago or is gone': ('yes', 'mọi phi đội B-17 đã thả bom được 25 giây hoặc không còn'),
    'all four waves came and no craft is on the way': ('yes', 'cả bốn đợt đổ bộ đã tới và không còn xuồng nào trên đường vào'), 'the guns in the lane are found': ('yes', 'đã tìm thấy các khẩu pháo trong lối mòn'),
    'lanes nobody has looked into': ('n', 'số lối mòn chưa ai nhìn vào'), 'guns in the lane left (5)': ('n', 'số khẩu pháo trong lối mòn còn lại (trong 5)'),
    'all three columns are destroyed or have come through': ('yes', 'cả ba đoàn xe đã bị diệt hoặc đã lọt qua'), 'Enter was pressed in stage 7, when the screen stood': ('yes', 'người chơi bấm Enter ở bước 7 khi hàng rào khu trục đã đứng đủ (không bấm thì tự qua sau một lúc)'),
    'every night attacker that came is gone': ('yes', 'mọi kẻ địch tấn công ban đêm đã tới đều không còn'), 'landing craft ashore': ('n', 'số xuồng đã lên bãi'), 'craft on the way': ('n', 'số xuồng đang trên đường vào'), 'craft lost': ('n', 'số xuồng đã mất'),
    'men on the beach, reckoned: men_per_craft less men_lost_per_post for each living strongpoint, less what the enemy costs later': ('n', 'số quân ước tính trên bãi'),
    'transports afloat': ('n', 'số tàu vận tải còn nổi'), 'columns that reached the beach': ('n', 'số đoàn xe đã tới bãi'),
    # Okinawa
    'outer batteries and lookout posts left': ('n', 'số khẩu đội và đài quan sát vòng ngoài còn lại'), 'airfields, yards and depots out': ('n', 'số sân bay, xưởng và kho đã bị loại'), 'submarines came and all are sunk': ('yes', 'tàu ngầm đã tới và đều bị đánh chìm'),
    'Task Force 54 is at its firing position and an installation is out: the bombardment has begun (air strikes from afar do not end the search)': ('yes', 'nhóm TF54 đã tới vị trí bắn và ít nhất một công trình đã bị loại'),
    'the lead transport is at FleetNorth and Task Force 54, unless the player steers it, at FireNorth': ('yes', 'tàu vận tải dẫn đầu đã tới FleetNorth và nhóm TF54 đã tới FireNorth (không cần nếu người chơi đang lái nó)'),
    'a ship of the Yamato force is on the recon list of the player': ('yes', 'một tàu của hạm đội Yamato bị phát hiện'), 'she is found and within near_range of a ship': ('yes', 'hạm đội Yamato bị phát hiện và đã ở gần một tàu ta'),
    'headquarters taken or destroyed': ('yes', 'sở chỉ huy đã bị chiếm hoặc bị phá'), 'Yamato sunk': ('yes', 'Yamato chìm'),
    # River Plate, both sides
    'm from Graf Spee to the nearest living cruiser': ('m', 'tuần dương hạm Anh còn nổi gần nhất cách Graf Spee'), 'true once her hull <= 0.65': ('yes', 'Graf Spee đã có lúc còn không quá 65% máu'), 'GrafSpee.Dead': ('yes', 'Graf Spee chìm'),
    'hull %': ('n', 'phần trăm thân tàu'), 'Exeter hull <= 0.5 or sunk': ('yes', 'Exeter còn không quá 50% máu hoặc chìm'),
    'mean hull of the living light cruisers <= 0.7, one of them sunk, or 480 s of stage 2': ('yes', 'các tuần dương hạm nhẹ còn nổi trung bình không quá 70% máu, hoặc một chiếc chìm, hoặc đã qua 8 phút của bước 2'),
    'ExeterOut and < 1500 m from OpenSea': ('yes', 'Exeter đã bị loại và Graf Spee cách OpenSea dưới 1,5 km'), 'no British cruiser afloat': ('yes', 'không còn tuần dương hạm Anh nào nổi'),
}
RULE = {}
SILENT = {'luaSmartBoot', 'luaCheatTurbo', 'Mission.MissionStatus'}                                                     # switches of the engine's own scripts
NOISE = set('EndMission Started MissionEnd MissionEnded Completed MissionCompleted MissionFailed Finished'.split())


def num(v): return ('%.6g' % v).replace('.', ',')
def far(r): return ('%s km' % num(round(r / 1000, 2)) if abs(r) >= 1000 else '%s m' % num(round(r, 1)))
def secs(t):
    if t < 120 or abs(t - round(t)) > 1e-6: return '%s giây' % num(round(t, 2))
    m, r = divmod(int(round(t)), 60); return '%d phút' % m + (' %d giây' % r if r else '')
def flat(t): return t.replace('\x01', ' ') if isinstance(t, str) else t
def cap(t): return t[:1].upper() + t[1:]
def loose(t, word=' hoặc '):
    """the word stands outside brackets"""
    d = 0
    for i, ch in enumerate(t):
        d += (ch == '(') - (ch == ')')
        if not d and t.startswith(word, i): return True
    return False
def either(l):
    """texts of which one is enough"""
    l = list(dict.fromkeys(l)); return ('; hoặc ' if any(loose(x) or loose(x, ' và ') or len(x) > 60 for x in l) else ' hoặc ').join(l)


class Ctx:
    """how a condition is asked: x = the site it guards (for once-only flags), deep = flags followed so far, all = "every" instead of "one of", keep = nothing is left out (say), own = the objective
    whose state goes without saying; begin = the function whose own start is asked for (else a function that starts a step says "step n begins"); skip = the flags being followed; collected: nums [(nodes, unit, kind)], zones [dict]"""
    def __init__(s, x=None, deep=0, all=False, keep=False, own=None, top=True, nums=None, zones=None, line=0, guard=None, rec=False, begin=None, skip=()):
        s.rec, s.begin, s.skip = rec, begin, skip; s.x, s.deep, s.all, s.keep, s.own, s.top, s.nums, s.zones, s.line, s.guard = x, deep, all, keep, own, top, [] if nums is None else nums, [] if zones is None else zones, line, guard
    def but(s, **k): return Ctx(**dict(dict(x=s.x, deep=s.deep, all=s.all, keep=s.keep, own=s.own, top=s.top, nums=s.nums, zones=s.zones, line=s.line, guard=s.guard, rec=s.rec, begin=s.begin, skip=s.skip), **k))


def join(got, conj, keep=False):
    """[(t, ok)] put together with and / or. keep = leave nothing out"""
    ok = all(o for _, o in got); t = [x for x, _ in got]
    if (False if conj else True) in t: return (not conj), True
    p = []
    for x in t:
        if isinstance(x, str) and x not in p: p.append(x)
    lv = [x for x in p if LEVELS.fullmatch(x)]                                                 # "not rookie" and "veteran": one set of levels
    if len(lv) > 1 and not keep:
        s = [{k for k, v in DIFF.items() if v in x} for x in lv]; s = set.intersection(*s) if conj else set.union(*s)
        if conj and not s or not conj and len(s) == 3: return not conj, True
        i = p.index(lv[0]); p = [x for x in p if x not in lv]; p[i:i] = ['độ khó ' + ' hoặc '.join(DIFF[k] for k in sorted(s))] if len(s) < 3 else []
    if not p: return (None if None in t or not t else conj), ok
    if conj and len(p) > 1 and not keep:                                                       # "A is alive", "objective 1 is open" go without saying beside another sentence
        q = [x for x in p if not OPEN.match(x)] or p
        p = [x for x in q if not (x.count('\x01') == 1 and x.split('\x01')[1] in ALIVE and any(y != x and x.split('\x01')[0].split(' (')[0] in y for y in q))] or q
    if conj: p = [x for x in p if not any(y != x and 'kể từ lúc ' + re.sub('^(đã tới |đã có )?lúc ', '', flat(x)) in y for y in p)]
    if conj: p = [y for x in [z for z in p] for y in [x] if not (x.count('\x01') == 1 and x.split('\x01')[1] in ALIVE and any(y != x and y.split('\x01')[0] == x.split('\x01')[0] for y in p))] or p
    same = {}                                                                                  # one subject, several predicates
    for x in p:
        if x.count('\x01') == 1: same.setdefault(x.split('\x01')[0], []).append(x)
    for k, v in same.items():
        if len(v) > 1 and not (conj and any(loose(y) for y in v)): p[p.index(v[0])] = k + '\x01' + (' và ' if conj else ' hoặc ').join(y.split('\x01')[1] for y in v); p = [x for x in p if x not in v]
    out = []; by = {}
    for x in p:
        a = x.split('\x01')
        if len(a) == 2 and ' và ' not in a[0] and ' hoặc ' not in a[0] and not re.match(r'(một|mọi|ít|không|hơn|đúng|dưới) ', a[0]):
            if a[1] in by: by[a[1]].append(a[0]); continue
            by[a[1]] = [a[0]]; out.append(('=', a[1]))
        else: out.append(x)
    r = []
    for x in out:
        if isinstance(x, tuple):
            n = by[x[1]]; r.append(n[0] + '\x01' + x[1] if len(n) == 1 else ', '.join(n[:-1]) + (' và ' if conj else ' hoặc ') + n[-1] + '\x01' + ('đều ' if conj else '') + x[1])
        else: r.append(x)
    if len(r) == 1: return r[0], ok
    r = ['(%s)' % flat(x) if conj and loose(x) else flat(x) for x in r]; return ' và '.join(r) if conj else either(r), ok


def bare_call(e): return A.callee(e)
def base(e):
    """X of (X or 0)"""
    e = A.bare(e); return A.bare(e[3]) if e[0] == 'bin' and e[2] == 'or' else e


class Words:
    def words_init(s): s.told = set(); s.newcat = {}

    # ---- subjects
    def cat(s, v):
        c = set()
        for n in v.names:
            u = s.units.get(n)
            c.add(('sub' if 'ubmarine' in (u.get('type') or '') else u.get('cat')) if u else 'ground' if n in s.bases else None)
        c |= {s.newcat.get(n, 'plane') for n in v.new}
        if v.word and not c: c = {'plane' if v.word.startswith('máy bay') else 'ship' if v.word.startswith(('tàu', 'thiết giáp', 'tuần dương', 'khu trục')) else None}
        if c == {'ship', 'sub'}: return 'ship'
        return c.pop() if len(c) == 1 and not (v.hole and not v.names) else None

    def list_of(s, v, most=4):
        n = v.names + v.new
        return ', '.join(n[:most]) + (', …' if len(n) > most or v.hole else '')

    def subject(s, v, every=False):
        """(text, ok) for a Val"""
        if v.word: return ('mọi ' if v.one and every else 'một ' if v.one else 'các ' if v.many else '') + v.word, True
        n = v.names + v.new; c = CAT[s.cat(v)][0]; lab = v.label
        if not n: return (('nhóm %s' if v.many else 'một ' + c + ' trong nhóm %s' if v.one else '%s') % lab, True) if lab else (HOLE, False)
        if len(n) == 1 and not v.hole and not (v.new and not v.names): return n[0], True
        size = '' if v.hole else '%d ' % len(n)
        if lab and (v.many or v.one):
            g = 'nhóm ' + lab
            if lab not in s.told: s.told.add(lab); g += ' (%s%s: %s)' % (size, c, s.list_of(v))
            return g if v.many and not v.one else '%s %s trong %s' % ('mọi' if every else 'một', c, g), True
        if v.new and not v.names: return 'máy bay mới bay vào (%s)' % s.list_of(v), True
        if v.many: return s.list_of(v, 6), True
        return ('%s ' % ('mọi' if every else 'một') + c + ' trong số ' if len(n) > 3 or every else '') + (s.list_of(v, 6) if len(n) > 3 or every else ' hoặc '.join(n)), True

    def who(s, e, env, c):
        v = s.value(e, env); t, ok = s.subject(v, c.all); return t, v, ok

    # ---- conditions
    def cond(s, e, pol, env, c):
        e0, env0 = e, env; e, env = s.deref(e, env); k = e[0]
        if k == 'un' and e[2] == 'not': return s.cond(e[3], not pol, env, c)
        if k in ('true', 'num', 'str', 'table', 'fn'): return pol, True
        if k in ('false', 'nil'): return not pol, True
        if k == 'bin' and e[2] in ('and', 'or'):
            conj = (e[2] == 'and') == pol; parts = []
            def flatten(x, v):
                y, w = s.deref(x, v)
                if y[0] == 'bin' and y[2] == e[2]: flatten(y[3], w); flatten(y[4], w)
                else: parts.append((y, w))
            flatten(e, env); cc = c if conj else c.but(top=False)
            return join([s.cond(x, pol, v, cc) for x, v in parts], conj, c.keep)
        try: t, ok = s.compare(e, pol, env, c) if k == 'bin' and e[2] in OPS else s.truth(e, pol, env, c)
        except RecursionError: t, ok = HOLE, False
        if ok is not True:
            if t != HOLE: s.miss(e if pol else ('un', e[1], 'not', e if k != 'bin' else ('paren', e[1], e)), c, ok or 'không có cách nói cho dạng này'); return quote(A.first(e), A.lua(e) if pol else 'not ' + ('(%s)' % A.lua(e) if k == 'bin' else A.lua(e)), s.last), False
        if isinstance(t, str) and c.rec: s.stat[0].add((A.first(e), A.lua(e), pol))
        return t, True

    def miss(s, e, c, why):
        if not c.rec: return
        line = A.first(e); s.unread.setdefault((line, A.lua(e)[:200]), why)

    def dead(s, e, pol, env, c):
        t, v, ok = s.who(e, env, c)
        if not ok: return None, 'không rõ là đơn vị nào'
        w = CAT[s.cat(v)]; return t + '\x01' + (w[1] if pol else w[2]), True

    def truth(s, e, pol, env, c):
        """an expression used as yes / no"""
        k = e[0]
        if k == 'ret' or k == 'name' and env.get(e[2], ' ')[0] in ('param', 'each', 'idx'): return None, True             # is there an argument at all?
        if k == 'invoke' and A.callee(e) == 'GetSelectedUnit': return None, True
        if k == 'index' and bare_call(e[2]) in ('luaRemoveDeadsFromTable', 'luaSortByDistance') and s.const(e[3], env): return s.count(e[2], '>=' if pol else '<', s.const(e[3], env)[0], env, c)
        if k == 'index' and e[3][0] == 'str':
            f = e[3][2]; o = e[2]
            if f == 'Dead': return s.dead(o, pol, env, c)
            m = re.match(r'Mission\.Objectives\.(\w+)\[(\d+)\]\.(Success|Active)$', s.key(e, env) or '')
            if m: return s.objective(m[1], int(m[2]), m[3], pol, c)
            if f == 'SquadronID':
                t, v, ok = s.who(o, env, c)
                if ok: return t + '\x01' + ('là phi đội máy bay' if pol else 'không phải phi đội máy bay'), True
            if f in NOISE and s.key(o, env) == 'Mission': return (pol == (f == 'Started')) if not c.keep else ('nhiệm vụ %s kết thúc' % ('đã' if pol else 'chưa')) if f != 'Started' else None, True
        if k == 'invoke':
            n, a = A.callee(e), e[3]
            if n in ('TrulyDead', 'IsDead') and a: return s.dead(a[0], pol, env, c)
            if n in ('luaObj_IsActive', 'luaObj_GetSuccess') and len(a) > 1:
                i = s.const(a[1], env)
                lv = s.deref(a[0], env)[0]
                if lv[0] != 'str' or lv[2] not in LEVEL: return None, 'số của mục tiêu không cố định'
                if not i:
                    r = s.span(a[1], env)
                    if r and c.own and c.own[0] == lv[2] and c.own[1] in r and not c.keep: return None, True
                    return LEVEL[lv[2]] + ' đang xét\x01' + ({True: 'còn mở', False: 'chưa mở'} if n == 'luaObj_IsActive' else {True: 'đã hoàn thành', False: 'chưa hoàn thành'})[pol], True
                return s.objective(lv[2], int(i[0]), 'Active' if n == 'luaObj_IsActive' else 'Success', pol, c)
            if n in ('IsListenerActive', 'luaMessageHandler', 'pcall', 'type', 'luaIsEntityTable', 'IsHintActive', 'IsGUIActive', 'luaGetMovieOption'): return None, True
            if n in AROUND: return s.around(e, '>' if pol else '<=', 0, env, c)
            if n == 'next' and a: return s.count(a[0], '>' if pol else '==', 0, env, c)
            if n == 'Scoring_IsUnlocked' and a and a[0][0] == 'str':
                m = re.match(r'([A-Z]+)(\d+)_(GOLD|SILVER|BRONZE)$', a[0][2]); t = 'huy chương %s của nhiệm vụ %s %d' % ({'GOLD': 'vàng', 'SILVER': 'bạc', 'BRONZE': 'đồng'}[m[3]], m[1], int(m[2])) if m else 'phần thưởng ' + a[0][2]
                return 'người chơi %s ' % ('đã có' if pol else 'chưa có') + t, True
            if n == 'IsClassChanged': return 'người chơi %s loại %s lúc chọn đơn vị' % ('đã đổi' if pol else 'không đổi', 'của ' + s.who(a[0], env, c)[0] if a and s.who(a[0], env, c)[2] else 'tàu này'), True
            if n == 'string.find' and len(a) > 1 and a[1][0] == 'str' and a[0][0] == 'index' and a[0][3][0] == 'str' and a[0][3][2] == 'Name':
                t, v, ok = s.who(a[0][2], env, c); return (t + '\x01' + ('có' if pol else 'không có') + ' chữ “%s” trong tên' % a[1][2], True) if ok else (None, 'không rõ là đơn vị nào')
            if n == 'IsInBorderZone' and a:
                t, v, ok = s.who(a[0], env, c)
                if not ok: return None, 'không rõ là đơn vị nào'
                t += '\x01' + ('ở' if pol else 'không ở') + ' vùng rìa bản đồ'; c.zones.append(dict(kind='border', v=v, op='<' if pol else '>')); return t, True
            if n == 'luaIsInArea' and len(a) > 1: return s.area(a, pol, env, c)
            if n == 'luaIsInside' and len(a) > 1:
                t, v, ok = s.who(a[0], env, c); g, w, ok2 = s.who(a[1], env, c)
                return (t + '\x01' + ('thuộc ' if pol else 'không thuộc ') + g, True) if ok and ok2 else (None, 'không rõ là đơn vị nào')
            say = {'IsReadyToSendPlanes': ('sẵn sàng cho máy bay cất cánh', 'chưa sẵn sàng cho máy bay cất cánh'), 'GetSubmarineOnSurface': ('đang nổi trên mặt nước', 'đang lặn'),
                   'HasFired': ('đã nổ súng', 'chưa nổ súng'), 'IsInFormation': ('đang đi trong đội hình', 'không đi trong đội hình'), 'IsUnitSelectable': ('cho người chơi điều khiển', 'không cho người chơi điều khiển')}.get(n)
            if say and a:
                t, v, ok = s.who(a[0], env, c); return (t + '\x01' + say[not pol], True) if ok else (None, 'không rõ là đơn vị nào')
            if n == 'luaCheckSavedCheckpoint' or n == 'luaGetCheckpointData': return 'trận %s từ điểm lưu' % ('được chơi tiếp' if pol else 'không chơi tiếp'), True
            if n == 'MkNever': return None, True
            if n in ('MK_StageDone', 'MK_Spawned') and a:
                i = s.const(a[0], env) if n == 'MK_StageDone' else None; g = s.deref(a[0], env)[0]
                if i: return 'bước %d %s xong' % (i[0], 'đã' if pol else 'chưa'), True
                return ('nhóm %s\x01%s xuất hiện' % (g[2], 'đã' if pol else 'chưa'), True) if g[0] == 'str' and n == 'MK_Spawned' else (None, 'nhóm hay bước do kịch bản chọn')
            if n in ('MK_HasCheckpoint',): return 'trận %s từ điểm lưu' % ('được chơi tiếp' if pol else 'không chơi tiếp'), True
            f = s.fn_of(e[2], env) if not e[4] else None
            if f: return s.asked(f, a, env, pol, c)
            return None, False
        q = s.key(e, env)
        if s.kit and q:
            r = s.reader(q)
            if r and not pol and not c.keep and c.guard and any(s.inside(x, c) for x in s.sets.get(q, [])): return None, True             # if not Mission.Gone then ... end; Mission.Gone = true
            if r and r[0] == 'yes' and not pol and re.fullmatch(r'[^,]* chìm', r[1]) and ' hoặc ' not in r[1]: return r[1][:-4] + 'còn nổi', True
            if r and r[0] == 'yes': return (r[1] if pol else 'chưa: ' + r[1] if ' hoặc ' in r[1] or ' và ' in r[1] else 'chưa có chuyện ' + r[1]), True
        if q == 'Mission.CheckpointLoaded': return 'trận %s từ điểm lưu' % ('được chơi tiếp' if pol else 'không chơi tiếp'), True
        if q == 'Mission.Skirmish': return not pol, True                                       # only in skirmish games
        if q in SILENT or k == 'index' and re.match(r'Mission\.Dialog', s.key(e[2], env) or ''): return None, True
        if q: return s.flag(q, pol, c)
        if k == 'index':                                                                       # a mark on each unit (unit.counted), Mission.Done[i]: only as a once-only flag
            o = s.key(e[2], env); q = '*.' + e[3][2] if o is None and e[3][0] == 'str' else o and o + '[*]'
            if q and s.sets.get(q) and not c.keep and any(s.inside(x, c) for x in s.sets[q]): return None, True
        return None, False

    def objective(s, lv, n, what, pol, c):
        """what 'Active' / 'Success' (true: done; false: open or failed)"""
        if c.own == (lv, n) and not c.keep: return None, True
        if lv not in LEVEL: return None, False
        t = '%s %d' % (LEVEL[lv], n)
        if what == 'Active': return t + '\x01' + ('đang mở' if pol else 'chưa mở'), True
        return t + '\x01' + ('đã hoàn thành' if pol else 'chưa hoàn thành'), True

    def bodies_of(s, f): return [x for x in A.L.walk(s.fns[f][4]) if x[0] in ('index', 'name')]

    def asked(s, f, a, env, pol, c):
        """a function of the script used as a condition"""
        if c.deep > 3 or (f, 'ask') in s.busy: return None, 'hàm %s quá sâu' % f
        rets = s.rets.get(f, [])
        if not rets: return None, 'hàm %s không trả lời đúng / sai' % f
        if len(a) == 1 and re.search(r'\brecon\b', A.lua(('table', 1, [(None, x) for x in s.bodies_of(f)]))) and any(g.cond[0] == 'bin' and g.cond[2] == '==' and s.is_param(g.cond[4][2], g.env, f) for r in rets if r.node[0] == 'true' for g in r.g if g.cond[0] == 'bin' and g.cond[4][0] == 'name'):
            t, v, ok = s.who(a[0], env, c); return (t + '\x01' + ('đang' if pol else 'không') + ' bị phát hiện', True) if ok else (None, 'không rõ là đơn vị nào')
        s.busy.add((f, 'ask')); keep = dict(s.bind); miss = len(s.unread)
        try:
            for i, x in enumerate(a): s.bind[f, i] = (x, env)
            yes, no, other = [], [], []
            for r in rets:
                k = s.deref(r.node, r.env)[0][0]; (yes if k == 'true' else no if k in ('false', 'nil') else other).append(r)
            c = c.but(x=None, deep=c.deep + 1, top=False, guard=None)
            real = lambda r: [g for g in r.g if not s.plain(g)]
            if len(other) == 1 and not yes and not no and not real(other[0]): return s.cond(other[0].node, pol, other[0].env, c)
            if other or not yes: return None, 'hàm %s tính một giá trị' % f
            if all(real(r) for r in yes): t = join([s.guards(real(r), c.but(all=c.all if pol else True), pol) for r in yes], pol)
            elif len([r for r in yes if not real(r)]) == 1 and no and all(real(r) for r in no): t = join([s.guards(real(r), c.but(all=not pol and c.all or pol), not pol) for r in no], pol)
            else: return None, 'hàm %s tính một giá trị' % f
            return t if t[1] else (None, 'hàm %s hỏi một điều không dịch được' % f)
        finally: s.bind = keep; s.busy.discard((f, 'ask'))

    def guards(s, gs, c, pol=True):
        """all guards of a place as one condition (or its opposite)"""
        got = []
        for g in gs:
            if g.loop: continue
            got.append(s.cond(g.cond, g.pol if pol else not g.pol, g.env, c.but(guard=g, line=g.line)))
        return join(got, pol, c.keep)

    # ---- flags, counters, times
    def flag(s, q, pol, c):
        name = q.split('.')[-1].split(':')[-1].split('@')[0]
        if q in c.skip: return None, True                                                      # being followed already: it asks for itself
        if q[-1] == ']' and not s.sets.get(q) and s.known(q.rsplit('[', 1)[0]) and q.rsplit('[', 1)[1][:-1].isdigit():
            o, i = q[:-1].rsplit('[', 1); v = s.keyval(o)
            return (None, True) if v.empty() or v.start or int(i) == 1 and not v.many else (s.subject(v.copy())[0] + '\x01' + ('đã xuất hiện' if pol else 'chưa xuất hiện'), True)
        if name in NOISE: return pol == (name == 'Started'), True
        sets = s.sets.get(q, [])
        if not sets and not s.sets.get(q + '[*]'):
            if q == 'Mission': return pol, True
            return None, '%s: không thấy đặt ở đâu trong kịch bản' % name
        if q == s.pvar: return None, True
        v = s.keyval(q) if sets or s.sets.get(q + '[*]') else None
        off = [x for x in sets if A.bare(x.node)[0] in ('nil', 'false')]; on = [x for x in sets if A.bare(x.node)[0] not in ('nil', 'false')]
        if v and not (v.empty() and not v.many) or any(x.node[0] == 'table' for x in on) or s.sets.get(q + '[*]'):                         # units: is it there?
            t, ok = s.subject(v, c.all)
            if v.start and not [x for x in off if x.fn not in s.t0]: return pol, True
            if not ok: return None, '%s: không rõ là đơn vị nào' % name
            if v.start: return None, True
            return t + '\x01' + ('đã xuất hiện' if pol else 'chưa xuất hiện'), True
        odd = [x for x in on if A.bare(x.node)[0] not in ('true', 'num', 'str') and not s.time_of(x.node, x.env)]
        if odd:
            if len(sets) - len([x for x in off if x.fn in s.t0]) == 1 and A.bare(odd[0].node)[0] in ('bin', 'un', 'invoke') and c.deep < 2: return s.cond(odd[0].node, pol, odd[0].env, c.but(deep=c.deep + 1, x=None, top=False))
            if any(A.callee(x.node) in ('GetDifficulty', 'luaRnd', 'GameTime') for x in odd): return pol, True
            return None, '%s: giá trị do kịch bản tính ra' % name
        return s.sets_say(q, name, on, off, pol, c)

    def is_start(s, x): return x.fn in s.t0 and s.t0[x.fn] == 0 and all(s.plain(g) for g in x.g) or x.fn in s.tick and s.in_first(x)

    def inside(s, x, c):
        """the assignment x is made by the very place the condition guards: a once-only flag"""
        if not c.x or not c.guard: return False
        if x.fn == c.x.fn and c.guard in x.g: return True
        if x.fn == c.x.fn and x.n > c.x.n and c.guard in c.x.g and x.g == c.x.g[:c.x.g.index(c.guard)]: return True                  # if not F then ... end; F = true
        near = {e.to for e in s.out.get(c.x.fn, []) if c.guard in e.site.g} - {c.x.fn}
        near |= {e.to for f in list(near) for e in s.out.get(f, [])} - {c.x.fn}
        return x.fn in near

    def sets_say(s, q, name, on, off, pol, c):
        """a flag as the events that set it: on = the assignments that make the condition true, off = the others"""
        first_on = [x for x in on if s.is_start(x)]; first_off = [x for x in off if s.is_start(x)]
        on2, off2 = [x for x in on if x not in first_on], [x for x in off if x not in first_off]
        local = ':' in q
        if not c.keep and c.guard and any(s.inside(x, c) for x in first_on + first_off): return None, True                           # the first look: `if not First then First = true`
        if not pol: on2, off2, first_on, first_off = off2, on2, first_off, first_on
        start = bool(first_on) or not first_off and not pol                                    # so from the beginning (nil counts as off)
        if not start and not on2: return False, True
        if start and not off2: return True, True
        if start:
            if off2 and all(s.inside(x, c) for x in off2) and not c.keep: return None, True
            if off2 and not c.keep and all(s.at_the_end(x) for x in off2): return None, True                 # the mission has not ended yet
            if len(off2) > 4: return None, '%s: đặt ở %d chỗ' % (name, len(off2))
            r = [s.told_by(x, c, local, True) for x in off2]; t = join(r, False)
            if not t[1] or not isinstance(t[0], str): return None, '%s: chỗ đặt nó không dịch được' % name
            one = s.one_gone(t[0]); return one[0] + '\x01' + CAT[s.cat(A.Val([one[0]]))][2] if one else s.never(t[0]), True             # what is sunk stays so
        if len(on2) > 4: return None, '%s: đặt ở %d chỗ' % (name, len(on2))
        r = [s.told_by(x, c, local) for x in on2]; t = join(r, False)
        if t[0] is None and t[1]: return None, True
        if not t[1] or not isinstance(t[0], str): return (True, True) if t[0] is True else (None, '%s: chỗ đặt nó không dịch được' % name)
        if local: return t
        if s.one_gone(t[0]) and not off2: return '\x01'.join(s.one_gone(t[0])), True
        t = flat(t[0]); back = [x for x in off2 if x.fn not in s.t0 and not s.inside(x, c)]
        if s.kit and pol and not c.keep and re.fullmatch(r'(lúc |\S+ giây sau khi )?hết phim mở đầu', t): return None, True              # the steps have not begun before
        if t.startswith(('đã ', 'chưa ')): return t, True
        if re.match(r'bước [\d.]+ (bắt đầu|xong)$', t): return t.replace(' bắt', ' đã bắt').replace(' xong', ' đã xong'), True
        t = 'đã tới ' + t if t.startswith('lúc ') else 'đã qua mốc ' + t if t[0].isdigit() else 'đã có lúc ' + t; return ('gần đây nhất ' + t if back else t), True

    def at_the_end(s, x):
        """the assignment x is made where the mission ends"""
        e = getattr(s, 'enders', None)
        return bool(e) and (x.fn in e or any(y.kind == 'call' and y.g == x.g and (y.name in e or any(z.site is y and z.to in e for z in s.out.get(x.fn, []))) for y in s.sites[x.fn]))

    def one_gone(s, t):
        """(who, chìm) of "Yamato chìm": one unit and nothing else"""
        t = flat(t); w = next((w for w in GONE if t.endswith(' ' + w)), None); u = t[:-len(w) - 1] if w else ''
        return (u, w) if u in s.units or u in s.bases else None

    def never(s, t):
        t = flat(t)
        if ' hoặc ' in t or ' và ' in t: return 'chưa có lúc nào (%s)' % t
        m = re.match(r'(bước [\d.]+) (bắt đầu|xong)$', t); return m[1] + ' chưa ' + m[2] if m else 'chưa tới ' + ('' if t[:1] == 'l' else 'mốc ') + t if t.startswith('lúc ') or t[:1].isdigit() else 'chưa ' + t[3:] if t.startswith('đã ') and ' hoặc ' not in t and ' và ' not in t else 'chưa có lúc nào ' + ('(%s)' % t if ' và ' in t or ' hoặc ' in t else t)

    def told_by(s, x, c, local=False, never=False):
        """the words for "the assignment x has been made" """
        def label():
            e = [q for y in s.sites[x.fn] if y.kind == 'call' and y.n != x.n and all(g in y.g for g in x.g) and len(y.g) == len(x.g) for q in s.effect(y) if q[2] is False and q[0] in (1, 2, 3)]
            return ('lúc ' + min(e, key=lambda q: abs(q[0] - 2.6))[1], True) if e else (HOLE, False)
        if c.deep >= 2: return label()
        d = c.but(skip=c.skip + (x.key,), deep=c.deep + 1, x=None, own=None, all=False, top=True, guard=None, rec=False, keep=False, nums=[], zones=[])
        if local:
            decl = min((y for y in s.sets[x.key]), key=lambda y: y.n); return s.guards([g for g in x.g if g not in decl.g and not s.plain(g)], d)
        t, ok = s.when(x, d)
        if ok and t and re.fullmatch(r'(?!.* (và|hoặc) ).* còn nổi', flat(t)): return label()                          # still afloat: a state, not a moment
        if not ok or t and len(t) > 110:                                                       # long or not understood: name the moment by what else happens there
            e = label()
            if e[1]: return e
        return (t, ok) if t else label()

    def lin(s, e, env, deep=0):
        """a sum as {term: factor}: '' the constant, 'now' the game time, else a variable's key; + the num nodes. None = no sum"""
        e, env = s.deref(e, env)
        if deep > 8: return None
        c = s.const(e, env)
        if c: return {'': c[0]}, c[1]
        if A.callee(e) == 'GameTime': return {'now': 1}, []
        if A.callee(e) == 'MK_Time': return {'now': 1, 'Mission.MkT0': -1}, []
        if A.callee(e) in ('math.floor', 'luaRound') and e[3]: return s.lin(e[3][0], env, deep + 1)
        if e[0] == 'bin' and e[2] == 'or':                                                     # T or 0; T = T or GameTime()
            r = s.lin(e[4], env, deep + 1); return r if r and 'now' in r[0] else s.lin(e[3], env, deep + 1)
        if e[0] == 'bin' and e[2] in '+-':
            a, b = s.lin(e[3], env, deep + 1), s.lin(e[4], env, deep + 1)
            if not a or not b: return None
            r = dict(a[0]); g = 1 if e[2] == '+' else -1
            for k, v in b[0].items(): r[k] = r.get(k, 0) + g * v
            return {k: v for k, v in r.items() if v or k == ''}, a[1] + b[1]
        q = s.key(e, env) if e[0] in ('name', 'index') else None
        if not q:
            if e[0] == 'name' and env.get(e[2], ' ')[0] == 'param':
                got = [s.lin(x, v, deep + 1) for x, v in s.args_of(env[e[2]][1], env[e[2]][2])]
                if got and all(got) and all(g[0] == got[0][0] for g in got): return got[0]
            return None
        if (q, 'lin') not in s.busy and len(s.sets.get(q, [])) >= 1:                           # Mission.Now = GameTime() - Mission.T0 at the top of the think function
            x = [y for y in s.sets[q] if not s.is_start(y)]
            if len(x) == 1 and x[0].fn in s.tick:
                s.busy.add((q, 'lin')); r = s.lin(x[0].node, x[0].env, deep + 1); s.busy.discard((q, 'lin'))
                if r and 'now' in r[0] and r[0].get('', 0) <= 0 and not [g for g in x[0].g if g.body and not s.plain(g)]: return r
        return {q: 1, '': 0.0}, []

    def time_of(s, e, env):
        """the value is a moment (GameTime() + n): (n, nodes)"""
        r = s.lin(e, env)
        if not r or r[0].get('now') != 1: return None
        rest = [k for k in r[0] if k not in ('now', '')]
        if not rest: return r[0].get('', 0.0), r[1]
        if len(rest) == 1 and r[0][rest[0]] == -1 and any(s.is_start(x) for x in s.sets.get(rest[0], [])): return r[0].get('', 0.0), r[1]

    def clock(s, a, op, b, env, c):
        """a op b about time: None when it is not"""
        x, y = s.lin(a, env), s.lin(b, env)
        if not x or not y: return None
        r = dict(x[0]); nodes = x[1] + y[1]
        for k, v in y[0].items(): r[k] = r.get(k, 0) - v
        r = {k: v for k, v in r.items() if v and k != ''}; n = x[0].get('', 0) - y[0].get('', 0)
        if 'now' in r and r['now'] < 0: r = {k: -v for k, v in r.items()}; n = -n; op = FLIP[op]
        if r.pop('now', 0) != 1 or len(r) > 2 or any(v != -1 for v in r.values()):
            return None
        if op in ('==', '~='): return None
        late = op in ('>', '>=')
        keys = list(r); start = [k for k in keys if any(s.is_start(z) for z in s.sets.get(k, []) if s.time_of_raw(z))]
        others = [k for k in keys if k not in start or len(keys) == 1]
        if not keys: c.nums.append((nodes, 's', 'delay')); return '%s qua %s từ đầu trận' % ('đã' if late else 'chưa', secs(-n)), True
        if len(others) != 1: return None if others else ('%s qua %s từ đầu trận' % ('đã' if late else 'chưa', secs(-n)), True)
        k = others[0]; sets = [z for z in s.sets.get(k, []) if z.node[0] not in ('nil', 'false', 'num')]
        at = [(z, s.time_of(z.node, z.env)) for z in sets]
        if not at or not all(t for _, t in at): return None
        mine = [z for z, _ in at if s.inside(z, c)]; rest = [(z, t) for z, t in at if z not in mine]
        if mine and all(s.is_start(z) for z, _ in rest) and not c.keep:
            for z, t in at: c.nums.append((t[1], 's', 'wave'))
            c.nums.append((nodes, 's', 'wave')); return None, True                             # it sets the next moment itself: "every n seconds"
        if len({t[0] for _, t in rest}) != 1: return None
        w = rest[0][1][0] - n; c.nums.append((nodes + rest[0][1][1], 's', 'delay'))
        if all(s.is_start(z) for z, _ in rest): return '%s qua %s từ đầu trận' % ('đã' if late else 'chưa', secs(w)), True
        if len(rest) > 3 or c.deep >= 2: return None
        t = join([s.told_by(z, c) for z, _ in rest], False); t = (re.sub(r'^lúc ', '', flat(t[0])) if isinstance(t[0], str) else t[0], t[1])
        if not t[1] or not isinstance(t[0], str): return None, 'mốc thời gian %s không dịch được' % k.split('.')[-1]
        return '%s qua %s kể từ lúc %s' % ('đã' if late else 'chưa', secs(w), flat(t[0])), True

    def time_of_raw(s, z): r = s.lin(z.node, z.env); return r and r[0].get('now') == 1 and len([k for k in r[0] if k]) == 1

    def compare(s, e, pol, env, c):
        op = e[2] if pol else NEG[e[2]]; a, b = s.deref(e[3], env)[0], s.deref(e[4], env)[0]; ea, eb = s.deref(e[3], env)[1], s.deref(e[4], env)[1]
        easy = lambda x, v: x[0] in ('nil', 'true', 'false', 'str', 'num') or s.const(x, v) is not None and not (s.key(x, v) == s.pvar)
        if easy(a, ea) and not easy(b, eb): a, b, ea, eb, op = b, a, eb, ea, FLIP[op]
        if A.callee(a) == A.callee(b) == 'luaMetric' and a[3] and b[3]: a, b = s.deref(a[3][0], ea)[0], b[3][0]; ea = s.deref(e[3], env)[1]
        eq = op == '=='; n = A.callee(a); ca, cb = s.const(a, ea) if a[0] not in ('str', 'nil', 'true', 'false') else None, s.const(b, eb) if b[0] not in ('str', 'nil', 'true', 'false') else None
        if ca and cb and s.key(a, ea) != s.pvar and s.key(b, eb) != s.pvar: return OPS[op](ca[0], cb[0]), True
        if op in ('==', '~='):
            if a[0] == b[0] == 'str': return (a[2] == b[2]) == eq, True
            if s.kit and b[0] == 'str' and a[0] == 'name' and ea.get(a[2], ' ')[0] == 'param' and (b[2] in s.kit['groups'] or b[2] in ('start', 'done')) and ea[a[2]][1] in s.kit['hooks'].values():
                return ('nhóm đang xuất hiện %slà %s' % ('' if eq else 'không ', b[2]) if b[2] in s.kit['groups'] else 'lúc bước %s' % ('bắt đầu' if (b[2] == 'start') == eq else 'xong')), True
            if b[0] in ('nil', 'false', 'true'):
                if a[0] == 'un' and a[2] == 'not' and b[0] == 'nil': return (not eq), True     # not X ~= nil: a yes / no is never nil
                if n == 'luaObj_GetSuccess' and len(a[3]) > 1:
                    i = s.const(a[3][1], ea); lv = s.deref(a[3][0], ea)[0]
                    if lv[0] != 'str' or lv[2] not in LEVEL: return None, 'số của mục tiêu không cố định'
                    r = [int(i[0])] if i else s.span(a[3][1], ea)
                    if c.own and c.own[0] == lv[2] and c.own[1] in (r or ()) and not c.keep: return None, True
                    w = {('nil', True): 'chưa ngã ngũ', ('nil', False): 'đã ngã ngũ', ('true', True): 'đã hoàn thành', ('true', False): 'chưa hoàn thành', ('false', True): 'đã thất bại', ('false', False): 'chưa thất bại'}
                    return '%s %s\x01%s' % (LEVEL[lv[2]], int(i[0]) if i else 'đang xét', w[b[0], eq]), True
                return s.cond(a, eq == (b[0] == 'true'), ea, c)
            if a[0] == 'index' and a[3][0] == 'str' and a[3][2] == 'KillReason' and b[0] == 'str' and b[2] == 'exitzone':
                t, v, ok = s.who(a[2], ea, c); c.zones.append(dict(kind='border', v=v, op='<')); return (t + '\x01' + ('đã rời bản đồ' if eq else 'không phải mất vì rời bản đồ'), True) if ok else (None, 'không rõ là đơn vị nào')
            if (n == 'GetSelectedUnit') != (A.callee(b) == 'GetSelectedUnit'):
                t, v, ok = s.who(*((b, eb) if n == 'GetSelectedUnit' else (a, ea)), c)
                return ('người chơi %sđang điều khiển %s' % ('' if eq else 'không ', t), True) if ok else (None, 'không rõ là đơn vị nào')
            r = s.kind_of(a, ea, b, eb, eq, c)
            if r: return r
        if n == 'type': return None, True
        if n == 'GetProperty' and len(a[3]) > 1 and a[3][1][0] == 'str':
            t, v, ok = s.who(a[3][0], ea, c); p = a[3][1][2].lower(); w = None
            if p == 'ammotype' and cb and cb[0] == 0: w = {'==': 'hết bom / ngư lôi', '~=': 'còn bom / ngư lôi', '>': 'còn bom / ngư lôi'}.get(op)
            if p == 'torpedostock' and cb and cb[0] == 0: w = {'==': 'hết ngư lôi', '~=': 'còn ngư lôi', '>': 'còn ngư lôi'}.get(op)
            if p == 'unitcommand' and b[0] == 'str' and b[2] in ORDER: w = ('đang ' if eq else 'không ') + ORDER[b[2]]
            return (t + '\x01' + w, True) if ok and w else (None, False if ok else 'không rõ là đơn vị nào')
        if s.pvar and s.key(a, ea) == s.pvar and cb:
            if c.top and not c.keep: return None, True
            v = [x for x in s.pvals if OPS[op](x, cb[0])]; p = s.phases(c.x, False) if c.x and not c.keep else None
            if p and (p <= set(v) or not p & set(v)): return p <= set(v), True                 # the place runs in these steps only: settled
            return ('đang ở bước ' + ' hoặc '.join(num(x) for x in v), True) if v else (False, True)
        if s.is_diff(a, ea) and cb:
            v = [x for x in (0, 1, 2) if OPS[op](x, cb[0])]
            return (len(v) == 3 if len(v) in (0, 3) else 'độ khó ' + ' hoặc '.join(DIFF[x] for x in v)), True
        if n in ('table.getn', 'luaCountTable') and a[3] and cb: c.nums.append((cb[1], 'n', 'count')); return s.count(a[3][0], op, cb[0], ea, c)
        if n in ('table.getn', 'luaCountTable') and a[3] and not cb:                             # a limit that depends on the difficulty
            o = sorted({x[0] for x in s.options(b, eb)})
            if o and all(OPS[op](1e9, x) == OPS[op](1e9, o[0]) and x > 0 for x in o):
                w, ok = s.count(a[3][0], op, o[-1], ea, c); k = s.many(op, o[-1]); w = [flat(w)]
                if ok and isinstance(w[0], str) and k in w[0]: c.nums.append(([z for x in s.options(b, eb) for z in x[1]], 'n', 'count')); return w[0].replace(k, k.replace(num(o[-1]), '/'.join(num(x) for x in o)) + ' (tuỳ độ khó)', 1), True
        if a[0] == 'un' and a[2] == '#' and cb: c.nums.append((cb[1], 'n', 'count')); return s.count(a[3], op, cb[0], ea, c)
        if a[0] == 'name' and ea.get(a[2], ' ')[0] == 'idx' and cb and (op != '~=' or cb[0] < 1):
            if cb[0] < 1: return OPS[op](1, cb[0]), True                                       # tables count from 1: `idx == 0` never comes
            g, w, ok = s.who(ea[a[2]][1], ea[a[2]][2], c)
            if ok: return 'chỉ tính chiếc thứ %s của %s' % ({'==': '%d', '>': '%d trở đi', '>=': '%d trở đi', '<': '1 đến %d', '<=': '1 đến %d'}[op] % (cb[0] + {'>': 1, '<': -1}.get(op, 0)), g), True
        if n == 'Scoring_GetPlayerShotDown' and cb: c.nums.append((cb[1], 'n', 'score')); return 'người chơi đã bắn rơi %s máy bay' % s.many(op, cb[0]), True
        if n == 'GetEntitySpeed' and a[3] and cb:
            t, v, ok = s.who(a[3][0], ea, c)
            if ok: return t + '\x01' + ('dừng lại' if cb[0] == 0 and op in ('==', '<=') else 'chạy ' + s.many(op, cb[0]) + ' m/s'), True
        r = s.range_of(a, op, b, ea, eb, c)
        if r: return r
        if n in ('GetHpPercentage', 'GetCapturePercentage') and a[3] and s.options(b, eb):
            t, v, ok = s.who(a[3][0], ea, c); o = s.options(b, eb)
            if not ok: return None, 'không rõ là đơn vị nào'
            k = 100 if n == 'GetHpPercentage' or max(x[0] for x in o) <= 1 else 1
            for x in o: c.nums.append((x[1], '%', 'hp'))
            p = '/'.join(num(x[0] * k) for x in o) + '%' + (' (tuỳ chỗ đặt)' if len(o) > 1 else '')
            if n == 'GetCapturePercentage': return t + '\x01' + {'>': 'bị chiếm hơn ', '>=': 'bị chiếm từ ', '<': 'bị chiếm chưa tới ', '<=': 'bị chiếm không quá ', '==': 'bị chiếm đúng ', '~=': 'có phần bị chiếm khác '}[op] + p, True
            if cb and cb[0] >= 1 and op in ('<', '~='): return t + '\x01đã trúng đòn', True
            if cb and cb[0] <= 0 and op in ('<=', '=='): return s.dead(a[3][0], True, ea, c)
            return t + '\x01' + {'>': 'còn hơn ', '>=': 'còn từ ', '<': 'còn dưới ', '<=': 'còn không quá ', '==': 'còn đúng ', '~=': 'có lượng máu khác '}[op] + p + ' máu', True
        r = s.rnd(a, ea)
        if r and cb and r[1] >= r[0]:
            all_ = [x for x in range(int(r[0]), int(r[1]) + 1)]; k = sum(OPS[op](x, cb[0]) for x in all_)
            c.nums.append((cb[1], 'n', 'chance'))
            return (bool(k) if k in (0, len(all_)) else 'gặp may (%s%% cơ hội)' % num(round(100.0 * k / len(all_), 1))), True
        f = s.fn_of(a[2], ea) if a[0] == 'invoke' and not a[4] else None
        if f and cb and s.rets.get(f) and (f, 'ask') not in s.busy and c.deep < 3:                             # a function that answers with a number: the places that give this one
            v = [s.const(r.node, r.env) for r in s.rets[f]]
            if all(v):
                s.busy.add((f, 'ask')); keep = s.bind; s.bind = {**keep, **{(f, i): (x, ea) for i, x in enumerate(a[3])}}
                t, ok = join([s.guards([g for g in r.g if not s.plain(g)], c.but(x=None, guard=None, deep=c.deep + 1, top=False, nums=[], zones=[])) for r, x in zip(s.rets[f], v) if OPS[op](x[0], cb[0])], False)
                s.bind = keep; s.busy.discard((f, 'ask')); return (t, True) if ok else (None, 'hàm %s hỏi một điều không dịch được' % f)
        if f and cb and s.rets.get(f) and (f, 'ask') not in s.busy and c.deep < 3:
            s.busy.add((f, 'ask')); keep = s.bind; s.bind = {**keep, **{(f, i): (x, ea) for i, x in enumerate(a[3])}}; got = []; d = c.but(x=None, guard=None, top=False)
            try:
                for r in s.rets[f]:
                    v = s.const(r.node, r.env); g = s.guards([g for g in r.g if not s.plain(g)], d)
                    if v and not OPS[op](v[0], cb[0]): continue
                    if r.node[0] in ('nil', 'false', 'true', 'str', 'table', 'fn'): got = []; break
                    w = (True, True) if v else s.compare(('bin', r.line, op, r.node, b), True, r.env, d); got.append(join([g, w], True))
                t = join(got, False) if got else (None, False)
            finally: s.bind = keep; s.busy.discard((f, 'ask'))
            if got: return t if t[1] is True and t[0] is not None else (None, 'hàm %s tính một giá trị' % f)
        r = s.clock(e[3], op if FLIP and a is s.deref(e[3], env)[0] else FLIP[op], e[4], env, c)
        if r: return r
        q = s.key(a, ea) if a[0] in ('name', 'index') else None
        if s.kit and q:
            r = s.reader(q); w = s.options(b, eb) if r and r[0] == 'n' else None; z = s.reader(s.key(b, eb) or '') if r and r[0] == 'n' and not w and b[0] in ('name', 'index') else None
            if r and r[0] == 'm' and s.metres(b, eb): return r[1] + {'<': ' dưới ', '<=': ' không quá ', '>': ' hơn ', '>=': ' từ ', '==': ' đúng ', '~=': ' khác '}[op] + s.metres(b, eb)[0], True
            if z and z[0] == 'n': return '%s %s %s' % (r[1], {'>': 'nhiều hơn', '>=': 'đủ', '<': 'chưa đủ', '<=': 'không vượt', '==': 'bằng', '~=': 'khác'}[op], z[1]), True
            if w: return '%s là %s' % (r[1], ('0' if op == '<' and w[0][0] == 1 and len(w) == 1 else num(w[0][0]) if op == '==' else s.many(op, w[0][0])).replace(num(w[0][0]), '/'.join(num(x[0]) for x in w)) + (' (tuỳ độ khó)' if len(w) > 1 else '')), True
        if q and (cb or b[0] == 'str'): return s.state(q, op, cb, b, c)
        return None, False

    def reader(s, q):
        """(yes / n, Vietnamese) of a field of a kit mission that its JSON explains to the reader (rules.fields): FIELD holds the Vietnamese of the English text;
        "fields_vi" beside it in the JSON goes first: {"BoatsIn": "a sentence"} or {"Home": ["n", "a number of what"]}"""
        q = q.split('Mission.', 1)[-1]; r = (s.kit.get('fields_vi') or {}).get(q)
        if r: return tuple(r) if isinstance(r, (list, tuple)) else ('yes', r)
        return FIELD.get((s.kit.get('fields') or {}).get(q))

    def is_diff(s, a, env):
        if A.callee(a) == 'GetDifficulty': return True
        q = s.key(a, env) if a[0] in ('name', 'index') else None
        return bool(q and s.sets.get(q) and all(A.callee(s.deref(x.node, x.env)[0]) == 'GetDifficulty' for x in s.sets[q]))

    def kind_of(s, a, ea, b, eb, eq, c):
        """.Party, .Class.Type, .Class.ID, unit == unit"""
        def tail(x): return x[3][2] if x[0] == 'index' and x[3][0] == 'str' else None
        if tail(b) in ('Party', 'Type') and tail(a) not in ('Party', 'Type'): a, b, ea, eb = b, a, eb, ea
        if tail(a) == 'Party' or A.callee(a) == 'luaGetParty' and a[3]:
            o = a[2] if tail(a) == 'Party' else a[3][0]; p = s.const(b, eb)
            if s.key(o, ea) == 'Mission': return None
            t, v, ok = s.who(o, ea, c)
            if not ok: return None, 'không rõ là đơn vị nào'
            if p is None and tail(b) == 'Party':
                if s.key(b[2], eb) != 'Mission' or not s.player: return None
                p = [{'Allied': 0, 'Japanese': 1}[s.player]]
            if not p or p[0] not in PARTY: return None
            land = v.names and all(n in s.bases for n in v.names); now = {(s.bases.get(n) or s.units.get(n) or {}).get('side') for n in v.names}
            side = PARTY[int(p[0])]
            if land and now and SIDE.get(next(iter(now))) != side and len(now) == 1: return t + '\x01' + (('về tay ' if p[0] < 2 else 'thành ') if eq else ('chưa về tay ' if p[0] < 2 else 'chưa thành ')) + side, True
            if land and len(now) == 1: return t + '\x01' + ('còn thuộc ' if eq else 'không còn thuộc ') + ('phe ' if p[0] < 2 else 'phía ') + side, True
            return t + '\x01' + ('thuộc phe ' if eq else 'không thuộc phe ') + side, True
        if tail(a) == 'Type' and b[0] == 'str' or A.callee(a) == 'luaGetType' and a[3] and b[0] == 'str':
            o = a[3][0] if A.callee(a) == 'luaGetType' else a[2]
            if tail(o) == 'Class': o = o[2]
            t, v, ok = s.who(o, ea, c); w = TYPE.get(b[2].lower()) or KIND.get(b[2].lower())
            return (t + '\x01' + ('là ' if eq else 'không phải là ') + w, True) if ok and w else (None, 'không rõ là đơn vị nào')
        if tail(a) == 'ID' and tail(a[2]) == 'Class' and s.const(b, eb):
            t, v, ok = s.who(a[2][2], ea, c); k = A.classes().get(int(s.const(b, eb)[0]))
            return (t + '\x01' + ('là loại ' if eq else 'không phải loại ') + k['name'], True) if ok and k and k.get('name') else (None, 'không rõ là đơn vị nào')
        if a[0] in ('name', 'index') and b[0] in ('name', 'index', 'invoke'):
            v, w = s.value(a, ea), s.value(b, eb)
            if (v.names or v.word) and (w.names or w.word) and not v.many and not w.many and tail(a) != 'Name':
                if v.names and w.names and not v.hole and not w.hole and not set(v.names) & set(w.names) and not v.one and not w.one: return (not eq), True
                x, y = s.subject(v, c.all)[0], s.subject(w, c.all)[0]; x, y = (y, x) if w.one or w.word else (x, y)
                return y + '\x01' + ('là ' if eq else 'không phải là ') + x, True
        return None

    # ---- places
    def where(s, v):
        """x, z of something that does not move"""
        if len(v.pos) == 1 and not v.names: return v.pos[0]
        if len(v.names) == 1 and not v.pos:
            o = s.bases.get(v.names[0]) or s.points.get(v.names[0]) or (s.units.get(v.names[0]) if (s.units.get(v.names[0]) or {}).get('cat') == 'ground' else None)
            if o and o.get('x') is not None: return o['x'], o['z']

    def spot(s, e, env, c):
        """(text, Val, ok) of a place or a unit as the end of a distance"""
        t, v, ok = s.who(e, env, c)
        if v.pos and not v.names: return 'điểm (%s; %s)' % tuple(far(q) if q else '0' for q in v.pos[0]) if len(v.pos) == 1 else 'một trong %d điểm' % len(v.pos), v, not v.hole
        if len(v.names) == 1 and v.names[0] in s.points: t = 'điểm ' + v.names[0]
        return t, v, ok

    def metres(s, e, env):
        """(text, value, nodes) of a distance"""
        o = s.options(e, env)
        if not o:
            e, env = s.deref(e, env)
            if A.callee(e) == 'luaMetric' and e[3] and s.metric(): o = [(x[0] * s.metric(), x[1], x[2]) for x in s.options(e[3][0], env)]
        if not o: return None
        v = sorted({x[0] for x in o}); return '/'.join(far(x) for x in v) + (' (tuỳ độ khó)' if len(v) > 1 and any(s.hard(x[2]) for x in o) else ' (tuỳ lúc)' if len(v) > 1 else ''), v[0] if len(v) == 1 else None, [n for x in o for n in x[1]]

    def hard(s, x): return x == 'level' or x is not None and any(s.is_diff(*s.deref(y, g.env)) for g in x.g for y in (g.cond[3], g.cond[4]) if g.cond[0] == 'bin' and g.cond[2] in OPS)

    def metric(s):
        """luaMetric(km) of the script is a number of metres: only when it is one multiplication"""
        r = s.rets.get('luaMetric', [])
        if len(r) != 1: return None
        k = s.bind.get(('luaMetric', 0)); s.bind['luaMetric', 0] = (('num', 1, '1'), {}); v = s.const(r[0].node, r[0].env)
        if k: s.bind['luaMetric', 0] = k
        else: del s.bind['luaMetric', 0]
        return v and v[0]

    def range_of(s, a, op, b, ea, eb, c):
        """comparisons of a distance, a coordinate, a number of units around"""
        n = A.callee(a)
        if a[0] == 'ret' and a[2] == 2 and 'earest' in (A.callee(a[3]) or '') and len(a[3][3]) == 2 and any(x.name in DIST for x in s.sites.get(A.callee(a[3]), []) if x.kind == 'call'):
            a = a[3]; n = 'luaGetDistance'                                                     # local _, d = Nearest(ship, group): from the ship to the nearest of them
        if n in DIST and len(a[3]) > 1:
            p, v, ok = s.spot(a[3][0], ea, c); q, w, ok2 = s.spot(a[3][1], ea, c); r = s.metres(b, eb)
            if r is None: return None, 'khoảng cách do kịch bản tính ra'
            c.nums.append((r[2], 'm', 'distance'))
            c.zones.append(dict(kind='distance', v=v, w=w, tv=p, tw=q, r=r[1], op='<' if op in ('<', '<=', '==') else '>', nums=r[2], ok=ok and ok2))
            if not ok or not ok2: return None, 'không rõ là đơn vị nào'
            if s.where(v) and not s.where(w): p, q = q, p
            return p + '\x01cách ' + q + {'<': ' dưới ', '<=': ' không quá ', '>': ' hơn ', '>=': ' từ ', '==': ' đúng ', '~=': ' khác '}[op] + r[0] + (' trở lên' if op == '>=' else ''), True
        if a[0] == 'index' and a[3][0] == 'str' and a[3][2] in 'xyz' and s.const(b, eb):
            o, eo = s.deref(a[2], ea)
            if A.callee(o) != 'GetPosition': return None
            t, v, ok = s.who(o[3][0], eo, c); r = s.const(b, eb); x = a[3][2]
            if not ok or op in ('==', '~='): return None, 'không rõ là đơn vị nào'
            c.nums.append((r[1], 'm', 'distance')); big = op in ('>', '>=')
            if x == 'y': return t + '\x01' + ('ở cao hơn ' if big else 'ở thấp hơn ') + far(r[0]), True
            c.zones.append(dict(kind='area', v=v, r=None, op='>' if big else '<', axis=x, at=r[0], nums=r[1], ok=True))
            return t + '\x01ở phía %s vạch %s = %s' % ({'x': ('tây', 'đông'), 'z': ('nam', 'bắc')}[x][big], x, far(r[0])), True

    def area(s, a, pol, env, c):
        t, v, ok = s.who(a[1], env, c); box, eb = s.deref(a[0], env); p = [s.value(x, eb) for x in (box[2] and [y for _, y in box[2]] if box[0] == 'table' else [])]
        q = [s.where(x) for x in p]
        if not ok or len(q) != 2 or not all(q): c.zones.append(dict(kind='area', v=v, op='<', ok=ok)); return None, 'khung chữ nhật không cố định'
        b = [min(q[0][0], q[1][0]), min(q[0][1], q[1][1]), max(q[0][0], q[1][0]), max(q[0][1], q[1][1])]; c.zones.append(dict(kind='area', v=v, box=b, op='<' if pol else '>', ok=True))
        return t + '\x01' + ('ở trong' if pol else 'ở ngoài') + ' khung x từ %s đến %s, z từ %s đến %s' % tuple(far(x) if x else '0' for x in (b[0], b[2], b[1], b[3])), True

    def side_text(s, e, a, env, n):
        """whose ships an around-call looks for"""
        q = [s.deref(x, env)[0] for x in a]; word = AROUND[n]; at = 'Coordinate' in n
        al = q[3 if at else 2] if len(q) > (3 if at else 2) else None; al = al[2] if al and al[0] == 'str' else None
        if al is None: return word
        p = s.const(a[2], env) if at and len(a) > 2 else None
        if p: side = {0: 'Allied', 1: 'Japanese'}.get(p[0])
        elif at: side = s.player if s.key(a[2], env) == 'Mission.Party' else None
        else:
            v = s.value(a[0], env); x = {(s.units.get(n) or s.bases.get(n) or {}).get('side') for n in v.names}; side = x.pop() if len(x) == 1 else None
        if al == 'neutral': return word + ' trung lập'
        if side not in ('Allied', 'Japanese'): return word + (' đối phương' if al == 'enemy' else ' cùng phe')
        return '%s phe %s' % (word, SIDE[side if al == 'own' else {'Allied': 'Japanese', 'Japanese': 'Allied'}[side]])

    def around(s, e, op, k, env, c):
        n, a = A.callee(e), e[3]; t, v, ok = s.spot(a[0], env, c); r = s.metres(a[1], env) if len(a) > 1 else None
        if not r: return None, 'bán kính do kịch bản tính ra'
        w = s.side_text(e, a, env, n); c.nums.append((r[2], 'm', 'distance'))
        some = OPS[op](1e9, k); c.zones.append(dict(kind='around', w=v, v=None, who=w, tw=t, r=r[1] if (r[1] or 0) < 150000 else None, op='<' if some else '>', nums=r[2], ok=ok))
        if not ok: return None, 'không rõ là đơn vị nào'
        place = ' trên cả bản đồ' if (r[1] or 0) >= 150000 else ' trong vòng %s quanh %s' % (r[0], t)
        if OPS[op](0, k) and not OPS[op](1, k): return 'không có ' + w + ' nào' + place, True
        if OPS[op](1, k) and not OPS[op](0, k) and OPS[op](1e9, k): return 'có ' + w + place, True
        return 'có ' + s.many(op, k) + ' ' + w + place, True

    def crowd(s, e, env):
        """the words for lists the engine makes: own units, ships around, recon[...]"""
        n, a = A.callee(e), e[3] if e[0] == 'invoke' else []
        if n in AROUND and a:
            r = s.metres(a[1], env) if len(a) > 1 else None; w = s.side_text(e, a, env, n)
            if not r: return None
            return w if (r[1] or 0) >= 150000 else '%s trong vòng %s quanh %s' % (w, r[0], s.spot(a[0], env, Ctx())[0])
        if n == 'luaGetOwnUnits':
            t = s.deref(a[0], env)[0] if a else None; p = s.const(a[1], env) if len(a) > 1 else None; side = PARTY.get(p[0]) if p else SIDE.get(s.player) if len(a) < 2 else None
            w = ('đơn vị' if not t or t[0] == 'nil' else KIND.get(t[2].lower()) or TYPE.get(t[2].lower())) if not t or t[0] in ('str', 'nil') else None
            return w and side and '%s phe %s' % (w, side)
        if n == 'luaGetNearestEnemy': return None
        if e[0] == 'index' and e[3][0] == 'str' and e[2][0] == 'index' and e[2][3][0] == 'str' and e[2][3][2] in ('own', 'enemy', 'neutral') and e[2][2][0] == 'index' and A.lua(e[2][2][2]) == 'recon':
            p = s.const(e[2][2][3], env); w = TYPE.get(e[3][2].lower())
            if w and p and p[0] in (0, 1): return '%s phe %s' % (w, PARTY[p[0] if e[2][3][2] == 'own' else 1 - p[0]]) if e[2][3][2] != 'neutral' else w + ' trung lập'

    def many(s, op, k): return {'>': 'hơn %s', '>=': 'ít nhất %s', '<': 'dưới %s', '<=': 'không quá %s', '==': 'đúng %s', '~=': 'khác %s'}[op] % num(k)

    def count(s, e, op, k, env, c):
        """the number of members of a table"""
        e, env = s.deref(e, env); n = A.callee(e); a = e
        if n in AROUND: return s.around(e, op, k, env, c)
        q = s.key(e, env) if e[0] in ('name', 'index') else None
        if q and q not in s.sets and q + '[*]' not in s.sets: return None, '%s: không thấy đặt ở đâu trong kịch bản' % q.split('.')[-1]
        clean = n in ('luaRemoveDeadsFromTable', 'luaRemoveEmptyPlanes', 'MK_GroupUnits') or n in s.fns and s.living(n) or q and any(A.callee(s.deref(x.node, x.env)[0]) in ('luaRemoveDeadsFromTable', 'luaRemoveEmptyPlanes') for x in s.sets.get(q, []))
        if q and len(s.sets.get(q, [])) and any(A.callee(s.deref(x.node, x.env)[0]) in AROUND for x in s.sets[q]):
            x = [y for y in s.sets[q] if A.callee(s.deref(y.node, y.env)[0]) in AROUND]
            if len(x) == 1 and not s.sets.get(q + '[*]'): return s.around(*s.deref(x[0].node, x[0].env)[:1], op, k, x[0].env, c)
        v = s.value(e, env)
        if v.word and v.many and not v.names and not v.new:
            some = OPS[op](1, k) and OPS[op](1e9, k)
            return (('không còn %s nào' if OPS[op](0, k) and not OPS[op](1, k) else 'có %s' if some and not OPS[op](0, k) else 'có ' + s.many(op, k) + ' %s') % v.word, True)
        if v.empty() and not v.label: return None, 'không rõ là nhóm nào'
        ct = CAT[s.cat(v)]; w = v.copy(); w.many, w.one = True, False; total = len(v.names) if not v.hole and not v.new and v.start else None
        none, some = OPS[op](0, k), OPS[op](1, k) and OPS[op](1e9, k)
        if not clean:                                                                          # nobody takes the dead out: the number of entries
            if total is not None and not (q and s.grows(q)): return OPS[op](total, k), True
            if q and s.grows(q) and not isinstance(k, str) and k == int(k):
                x = s.sets[q + '[*]']
                if len(x) <= 3 and not s.sets_other(q) and c.deep < 2:
                    t = join([s.told_by(y, c) for y in x], False)
                    if t[1] and isinstance(t[0], str): return s.times(op, k, flat(t[0]), x)
            return None, 'số phần tử của bảng %s' % (v.label or '')
        t, ok = s.subject(w)
        if not ok: return None, 'không rõ là nhóm nào'
        if none and total and total > 1 and not w.label and not OPS[op](1, k): return 'cả %d %s %s\x01đều %s' % (total, ct[0], s.list_of(w, 6), ct[1]), True
        if none and not OPS[op](1, k):
            if total == 1: return v.names[0] + '\x01' + ct[1], True
            if total: return 'mọi %s trong %s\x01đã %s' % (ct[0], t, ct[1]), True
            return t + '\x01không còn chiếc nào', True
        if some and not none:
            if total == 1: return v.names[0] + '\x01' + ct[2], True
            return t + '\x01còn ít nhất 1 ' + ct[0], True
        if total and k == total and op in ('==', '>='): return t + '\x01không mất chiếc nào', True
        if total and k == total and op in ('<', '~='): return 'ít nhất 1 %s trong %s\x01%s' % (ct[0], t, ct[1]), True
        return t + '\x01còn ' + s.many(op, k) + ' ' + ct[0], True

    def living(s, f):
        """the function gives back a table into which only living units go"""
        r = s.rets.get(f, []); q = s.key(r[0].node, r[0].env) if len(r) == 1 and r[0].node[0] == 'name' else None; x = s.sets.get(q + '[*]', []) if q else []
        def alive(e, pol, env):
            e = A.bare(e)
            if e[0] == 'un' and e[2] == 'not': return alive(e[3], not pol, env)
            if e[0] == 'bin' and e[2] == ('and' if pol else 'or'): return alive(e[3], pol, env) or alive(e[4], pol, env)
            if e[0] == 'index' and e[3][0] == 'str' and e[3][2] == 'Dead': return not pol
            g = A.callee(e); return pol and g in s.fns and len(s.rets.get(g, [])) == 1 and alive(s.rets[g][0].node, True, s.rets[g][0].env)
        return bool(x) and all(any(alive(g.cond, g.pol, g.env) for g in y.g) for y in x)

    def grows(s, q): return any(x.fn not in s.t0 for x in s.sets.get(q + '[*]', []))
    def sets_other(s, q): return [x for x in s.sets.get(q, []) if not s.is_start(x)]

    def times(s, op, k, t, sites):
        """t has happened op k times"""
        d = {s.const(e.delay, e.site.env)[0] if e.delay and s.const(e.delay, e.site.env) else None for x in sites for e in s.inc.get(x.fn, []) if e.site.fn == x.fn and e.how != 'call'}
        n = 'lượt của việc lặp lại cứ %s một lần (từ lúc %s)' % (secs(max(d)), t) if d and None not in d and max(d) > 5 and all(x.fn in s.poll and x.fn not in s.tick for x in sites) else 'lượt kiểm tra thấy' if any(x.fn in s.tick or x.fn in s.poll for x in sites) else 'lần:'
        if op == '>': op, k = '>=', k + 1
        if op == '<=': op, k = '<', k + 1
        if op == '>=' or op == '==': return ('đã đủ %s %s%s' % (num(k), n, '' if n.endswith(')') else ' ' + t) if k > 1 else 'đã có lúc ' + t if k == 1 else True if op == '>=' else 'chưa có lúc nào ' + t), True
        if op == '<': return ('chưa đủ %s %s%s' % (num(k), n, '' if n.endswith(')') else ' ' + t) if k > 1 else 'chưa có lúc nào ' + t if k == 1 else False), True
        return (None, False) if k else ('đã có lúc ' + t, True)

    def state(s, q, op, cb, b, c):
        """a variable compared with a number or a text: a counter or a state"""
        name = q.split('.')[-1].split(':')[-1].split('@')[0]; sets = s.sets.get(q, [])
        if q in c.skip: return None, True
        if name == 'TorpedoStock' and cb and cb[0] == 0 and op in ('==', '<=', '>', '~=') and q.count('.') > 1: return s.cond(A.parse_expr('GetProperty(%s, "TorpedoStock") %s 0' % (q.rsplit('.', 1)[0], op)), True, {}, c)
        if not sets: return None, '%s: không thấy đặt ở đâu trong kịch bản' % name
        step = [x for x in sets if x.node[0] == 'bin' and x.node[2] in '+-' and s.key(base(x.node[3]), x.env) == q]; rest = [x for x in sets if x not in step]
        if step and cb:
            one = [s.const(x.node[4], x.env) for x in step]
            if len(step) == 1 and one[0] and one[0][0] == 1 and step[0].node[2] == '-' and (step[0].fn in s.tick or step[0].fn in s.poll) and cb[0] == 0 and op in ('==', '<=', '>', '~='):
                n = [s.const(x.node, x.env) for x in rest if x.node[0] == 'num']; n = sorted({i[0] for i in n if i and i[0] > 0})
                if n and len(n) <= 3: c.nums += [(i[1], 'n', 'count') for i in [s.const(x.node, x.env) for x in rest if x.node[0] == 'num'] if i and i[0] > 0]; return 'bộ đếm lùi %s%s lượt kiểm tra %s hết' % ('/'.join(num(i) for i in n), ' (tuỳ độ khó)' if len(n) > 1 else '', 'đã' if op in ('==', '<=') else 'chưa'), True
            if any(o is None for o in one) or not all(x.node[2] == '+' and o[0] == 1 for x, o in zip(step, one)): return None, '%s: biến đếm không cộng từng một' % name
            init = [s.const(x.node, x.env) for x in rest if A.bare(x.node)[0] not in ('nil', 'false')]
            if any(i is None for i in init) or len({i[0] for i in init}) > 1: return None, '%s: biến đếm được đặt lại' % name
            k = cb[0] - (init[0][0] if init else 0); c.nums.append((cb[1], 'n', 'count'))
            if len(step) > 3 or c.deep >= 2: return None, '%s: đếm ở %d chỗ' % (name, len(step))
            if ':' in q and step and step[0].loop and step[0].loop[-1][0] == 'forin' and op in ('>=', '=='):
                e = A.bare(step[0].loop[-1][3][0]); w = s.value(e[3][0], step[0].env) if e[0] == 'invoke' and e[3] else None
                if w and w.many and not w.hole and not w.new and w.start and len(w.names) == k > 1 and len(step) == 1:
                    t, ok = s.told_by(step[0], c, True); t = flat(t)
                    if ok and isinstance(t, str) and t.startswith('một '): return 'cả %d ' % k + t[4:], True
            if ':' in q:                                                                       # a local counted in a loop: "at least 2 ships of ..."
                if len(step) != 1 or not step[0].loop: return None, '%s: đếm trong hàm' % name
                t, ok = s.told_by(step[0], c, True); t = flat(t)
                if not ok or not isinstance(t, str) or not t.startswith('một '): return None, '%s: đếm một điều không dịch được' % name
                if OPS[op](0, k) and not OPS[op](1, k): return 'không có ' + t[4:].replace(' trong ', ' nào trong ', 1), True
                if OPS[op](1, k) and not OPS[op](0, k) and OPS[op](1e9, k): return 'ít nhất 1 ' + t[4:], True
                return s.many(op, k) + ' ' + t[4:], True
            t = join([s.told_by(x, c) for x in step], False)
            return s.times(op, k, flat(t[0]), step) if t[1] and isinstance(t[0], str) else (None, '%s: đếm một điều không dịch được' % name)
        live = [x for x in sets if not s.is_start(x)]
        if len(live) == 1 and cb and not s.const(live[0].node, live[0].env) and live[0].node[0] != 'ret' and c.deep < 3:                  # Mission.Left = table.getn(...): the sum itself
            return s.compare(('bin', live[0].line, op, live[0].node, b), True, live[0].env, c.but(deep=c.deep + 1, skip=c.skip + (q,)))
        vals = []
        for x in sets:
            n = s.deref(x.node, x.env)[0]; v = s.const(x.node, x.env)
            if n[0] == 'str': vals.append((x, n[2]))
            elif v: vals.append((x, v[0]))
            elif n[0] in ('nil', 'false'): vals.append((x, None))
            else: return None, '%s: giá trị do kịch bản tính ra' % name
        want = cb[0] if cb else b[2]
        def hit(v):
            if op in ('==', '~='): return (v == want) == (op == '==')
            return isinstance(v, float) and OPS[op](v, want)
        on, off = [x for x, v in vals if hit(v)], [x for x, v in vals if not hit(v)]
        if not any(s.is_start(x) for x, _ in vals) and ':' not in q: return s.sets_say(q, name, on, off, True, c) if not hit(None) else (None, '%s: chưa đặt thì so thế nào' % name)
        return s.sets_say(q, name, on, off, True, c)

