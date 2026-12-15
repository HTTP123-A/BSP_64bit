"""gcc_order.py lua_types.h: moves BindingCall::read in front of the functions that use it (in a copy, for g++)"""
import sys
p=sys.argv[1]; t=open(p,encoding='utf8').read(); a=t.index('    template <class Read> auto read('); b=t.index('    }\n',a)+6; f=t[a:b]; t=t[:a]+t[b:]
c=t.index('    int32_t count() const { return argumentCount'); open(p,'w',encoding='utf8',newline='\n').write(t[:c]+f+t[c:])
