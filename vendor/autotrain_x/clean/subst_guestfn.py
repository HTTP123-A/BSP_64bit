# subst_guestfn.py : typed calls to guest addresses, every file of the overlay, after the asm blocks; see guestfn.h
import re
GFN_CC={'__fastcall':'CC_FASTCALL','__thiscall':'CC_THISCALL','__stdcall':'CC_STDCALL','__cdecl':'CC_CDECL'}
GFN_HEAD=re.compile(r'(reinterpret_cast<|\bAt<|\bget<|\busing\s+(\w+)\s*=\s*)\s*([A-Za-z_][\w:]*(?:\s+[A-Za-z_]\w*)?[\s*&]*?)\(\s*(__fastcall|__thiscall|__stdcall|__cdecl)\s*\*\s*\)\s*\(')
def gfn_rewrite(s):
    if '__' not in s: return s,0
    o=[];p=0;n=0;names=set()
    for m in GFN_HEAD.finditer(s):
        if m.start()<p or '//' in s[s.rfind('\n',0,m.start())+1:m.start()]: continue
        d=1;k=m.end()
        while d: d+=(s[k]=='(')-(s[k]==')'); k+=1
        z=s[k:k+40].lstrip()
        if m[2]:
            if not z.startswith(';'): continue
            names.add(m[2]); head=m[1]; end=k
        else:
            if not z.startswith('>'): continue
            head='' if m[1].startswith('rein') else m[1]; end=k+s[k:].index('>')+(1 if not head else 0)
        t='x32::GuestFn<x32::%s, %s(%s)>'%(GFN_CC[m[4]],m[3].strip(),s[m.end():k-1])
        o+=[s[p:m.start()],head,t if head else 'x32::fn_cast<%s>'%t,'\n'*s.count('\n',m.start(),end)]; p=end; n+=1
    s=''.join(o)+s[p:]
    for x in names: s=re.sub(r'reinterpret_cast<\s*%s\s*>\s*\('%x,'x32::fn_cast<%s>('%x,s)
    return s,n
POST=globals().get("POST",[])+[lambda rel,s: gfn_rewrite(s)[0]]
POST+=[lambda rel,s: re.sub(r'(?<![\w:>.])(?:::)?VirtualProtect\(','x32::port_protect(__FILE__, __LINE__, ',s)]
