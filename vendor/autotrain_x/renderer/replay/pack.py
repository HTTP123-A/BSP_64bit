# pack.py IN.rec OUT.bsptrace: plain records -> the packed trace format of bsp_r4host (XPRESS_HUFF pieces of whole records)
import sys,struct,ctypes as C
cab=C.WinDLL('cabinet'); h=C.c_void_p(); assert cab.CreateCompressor(4,None,C.byref(h)); d=open(sys.argv[1],'rb').read(); o=open(sys.argv[2],'wb'); o.write(b'\0'*64); at=0; raw=pk=fr=0; w=h_=0
while at<len(d):
    b=at
    while at<len(d) and at-b<8<<20:
        op,fl,n=struct.unpack_from('<HHI',d,at); fr+=op==2
        if op==3 and not w: w,h_=struct.unpack_from('<2I',d,at+8)
        at+=n
    p=d[b:at]; buf=C.create_string_buffer(len(p)+65536); n=C.c_size_t(); assert cab.Compress(h,p,C.c_size_t(len(p)),buf,C.c_size_t(len(buf)),C.byref(n)); o.write(struct.pack('<2I',len(p),n.value)+buf.raw[:n.value]); raw+=len(p); pk+=n.value+8
o.seek(0); o.write(struct.pack('<4s7I2Q4I',b'BSPT',1,3,64,0,fr,w,h_,raw,pk,0,0,0,0)); print(fr,'frames',raw>>20,'MB ->',pk>>10,'KB')
