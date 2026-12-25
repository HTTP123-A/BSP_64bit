#include "rc_mem.h"   // apply_state.h + the two memory views (o_port_entry_cost G2)
#include "../render_misc/render_fields.h"
#include <initializer_list>
#include <cstring>
#include <algorithm>
#include <array>
#include <stdexcept>

namespace render_core {
namespace {
template<class Mem>   // ViaRuntime (callbacks) or ViaLinear (inline loads), rc_mem.h
struct Draw {
    Mem rt;
    Word get(Word p) const {
        Word v;
        std::memcpy(&v, rt.map(p), 4);
        return v;
    }
    void put(Word p, Word v) { std::memcpy(rt.map(p), &v, 4); }
    void add(Word p, Word n = 1) { put(p, get(p) + n); }
    int shortAt(Word p) const {
        std::int16_t v;
        std::memcpy(&v, rt.map(p), 2);
        return v;
    }
    Word call(Word fn, Word self, std::initializer_list<Word> args = {}) {
        return rt.invoke(fn, self, args.begin(), static_cast<Word>(args.size()));
    }
    Word renderer() const { return get(int(::game::exe::var::mission::renderer)); }
    Word method(Word p, Word offset) const { return get(get(p) + offset); }
    void ref(Word obj, bool retain) {
        if (!obj) return;
        Word result = call(get(retain ? int(::game::exe::var::imports::interlockedIncrement) : int(::game::exe::var::imports::interlockedDecrement)), 0, {obj+4});
        if (!retain && !result) call(method(obj,0),obj);
    }
    void block(Word r, Word obj, bool sampler) {
        Word slot=r+(sampler ? 0x3c : 0x34), old=get(slot);
        if (old==obj) return;
        put(slot,obj);
        ref(obj,true);
        ref(old,false);
        for (int i=0; obj && i<static_cast<int>(get(obj+12)); ++i) {
            Word entry=get(obj+8)+i*(sampler ? 12u : 8u);
            if (sampler)
                call(::game::exe::fn::d3D9Renderer::setSamplerStateCached,r,{get(entry),get(entry+4),get(entry+8)});
            else
                call(::game::exe::fn::d3D9Renderer::setRenderStateCached,r,{get(entry),get(entry+4)});
        }
        add(r+(sampler ? 0x1b9c : 0x1b94));
    }
    void shader(Word r, Word obj, bool pixel) {
        call(pixel ? ::game::exe::fn::render::BSP_D3D9Renderer_BindPixelShader : ::game::exe::fn::render::BSP_D3D9Renderer_BindVertexShader,r,{obj});
    }
    void upload(Word r, Word start, Word count, bool pixel) {
        Word data=(pixel ? int(::game::exe::var::data::data_108DBEC) : int(::game::exe::var::data::data_108EBF4))+16*start;
        call(pixel ? ::game::exe::fn::render::BSP_D3D9Renderer_SetPixelShaderConstantsF : ::game::exe::fn::render::BSP_D3D9Renderer_SetVertexShaderConstantsF,r,{start,data,count});
    }
    void constants(Word pass, Word packet);
    Word allocate(Word bytes,bool string) {
        Word p=string ? call(::game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock,call(::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton,0),{bytes,1}) : call(::game::exe::fn::crt::newMemory,0,{bytes});
        if (!p) throw std::bad_alloc();
        return p;
    }
    void release(Word p,Word bytes,bool string) {
        if (string) call(::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock,call(::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton,0),{p,bytes,1});
        else call(::game::exe::fn::ship::deleteSlot,0,{p});
    }
    void stats(Word manager, Word owner, Word kind, Word n, Word vertices, Word vs, Word ps);
    void bind(Word r, Word stage, Word texture);
    void drawPrimitive(Word r, Word section, bool indexed, Word offset);
    void textures(Word pass, Word section, Word only=~0u) {
        Word mask=get(get(pass+0x74)+0x84), count=get(pass+0x28);
        Word vertex=16, pixel=0;
        for (Word i=0;i<count;++i) {
            Word entry=get(pass+0x24)+8*i;
            if (!(mask & (1u<<(i%32))) && !*rt.map(entry+4)) {
                ++pixel;
                continue;
            }
            Word index=get(entry), tex=0;
            if (static_cast<int>(index)<0) {
                Word owner=get(pass+0x14);
                index=~index;
                if (static_cast<int>(index)<shortAt(owner+0x38)) tex=get(owner+12+4*index);
                if (!tex) {
                    if (only==~0u) call(get(int(::game::exe::var::imports::interlockedIncrement)),0,{get(owner+0x98)+4});   // (the exe's AddRef per draw; bind() holds its own reference)
                    tex=get(owner+0x98);
                }
            } else {
                Word material=get(section+0x20);
                if (static_cast<int>(index)<shortAt(material+0x34)) tex=get(material+16+4*index);
            }
            Word stage=*rt.map(get(pass+0x24)+8*i+4) ? vertex++ : pixel++;
            Word r=renderer();
            if (stage<32 && !(only>>stage&1)) continue;
            bind(r,stage,tex);
        }
    }
};
template<class Mem>
void Draw<Mem>::bind(Word r, Word stage, Word texture) {
    call(method(r,0x130),r,{stage,texture});
}

template<class Mem>
void Draw<Mem>::drawPrimitive(Word r, Word section, bool indexed, Word offset) {
    Word target=method(r,indexed ? 0x13c : 0x140);
    Word type=get(section+8), first=get(section+12), count=get(section+24);
    Word vertices=indexed ? get(section+16) : 0;
    Word start=indexed ? get(section+20)+offset : first+offset;
    if (indexed) call(target,r,{type,first,vertices,start,count});
    else call(target,r,{type,start,count});
}

using Matrix=std::array<float,16>;
Matrix product(const Matrix& a,const Matrix& b,bool affine=false) {
    Matrix out{};
    for (int row=0;row<4;++row) {
        for (int col=0;col<(affine ? 3 : 4);++col) {
            for (int k=0;k<(affine ? 3 : 4);++k)
                out[row*4+col]+=a[row*4+k]*b[k*4+col];
            if (affine && row==3) out[12+col]+=b[12+col];
        }
    }
    if (affine) out[15]=1;
    return out;
}

template<class Mem>
struct Constants {
    Draw<Mem>& d;
    Word pass,packet;
    static constexpr Word vs=::game::exe::var::data::data_108EBF4, ps=::game::exe::var::data::data_108DBEC;
    Word get(Word p) { return d.get(p); }
    unsigned char byte(Word p) { return *d.rt.map(p); }
    Word desc(bool pixel) { return get(pass+(pixel ? 0x74 : 0x70)); }
    Word section() { return get(packet+4); }
    Word node() { return get(packet+12); }
    Matrix matrix(Word p) {
        Matrix m;
        std::memcpy(m.data(),d.rt.map(p),64);
        return m;
    }
    void copy(Word to,Word from,Word size) {
        if (size) std::memmove(d.rt.map(to),d.rt.map(from),size);
    }
    void writeMatrix(Word dst,const Matrix& m,unsigned rows) {
        if (rows<2 || rows>4) return;
        float transposed[16];
        for (unsigned i=0;i<rows;++i)
            for (unsigned j=0;j<4;++j) transposed[4*i+j]=m[4*j+i];
        std::memcpy(d.rt.map(dst),transposed,16*rows);
    }
    Matrix world(Word obj) {
        if (!(byte(obj+0x5c)&2)) {
            Matrix m=matrix(obj+0xb0);
            if (Word parent=get(obj+0x30)) m=product(m,world(parent),true);
            std::memcpy(d.rt.map(obj+0xf0),m.data(),64);
            d.put(obj+0x5c,get(obj+0x5c)|2);
        }
        return matrix(obj+0xf0);
    }
    Matrix inverse(Word obj) {
        if (!(byte(obj+0x5c)&8)) {
            Matrix src=world(obj), m=src;
            for (int row=0;row<3;++row) {
                const float* v=src.data()+row*4;
                float length=v[0]*v[0]+v[1]*v[1]+v[2]*v[2];
                for (int col=0;col<3;++col) m[4*col+row]=v[col]/length;
            }
            for (int j=0;j<3;++j)
                m[12+j]=-(src[12]*m[j]+src[13]*m[4+j]+src[14]*m[8+j]);
            std::memcpy(d.rt.map(obj+0x60),m.data(),64);
            d.put(obj+0x5c,get(obj+0x5c)|8);
        }
        return matrix(obj+0x60);
    }
    void variables() {
        Word list=get(section()+0x20)+0x80, kind=get(get(packet+16)+0x198);
        for (Word i=0;i<get(list+0x80);++i) {
            Word var=get(list+i*4);
            for (bool pixel : {false,true}) {
                int reg=static_cast<int>(get(var+(pixel ? 0x4c : 0x14)+4*kind));
                if (reg<0) continue;
                Word dst=(pixel ? ps : vs)+16u*reg, src=get(var+8);
                if (!byte(var+16)) copy(dst,src,4*get(var+12));
                else {
                    Word rows=4;
                    if (!pixel) {
                        rows=0;
                        Word shader=desc(false);
                        for (Word j=0;j<get(shader+0x7c);++j) {
                            Word entry=get(shader+0x78)+32*j;
                            if (BSP_ShaderConstant_GetRegisterIndex(d.rt.map(entry))==static_cast<Word>(reg)) rows=get(entry+4);
                        }
                    }
                    if (rows>=2 && rows<=4) writeMatrix(dst,matrix(src),rows);
                }
            }
        }
    }
    // memreview: three of the 256 registers for a bone, and no more bones than fit behind the first one (hot_draw.cpp bonesThatFit)
    static int bonesThatFit(Word first, int count) { return std::min(count, static_cast<int>((256-first)/3)); }
    // returns the registers written from the bone array's start (render64_scne_1412: the frame packet checks them against the array)
    Word bones() {
        Word wrote=0;
        Word obj=node(), start=byte(desc(false)+0x30);
        if (start!=255) {
            int n=bonesThatFit(start,static_cast<int>(get(obj+0x188)));
            for (int i=0;i<n;++i)
                writeMatrix(vs+start*16+48*i,world(get(get(obj+0x184)+4*i)),3);
            if (n>0) wrote=3u*n;
        }
        start=byte(desc(false)+0x32);
        if (start==255) return wrote;
        Word dst=vs+16*start, skin=get(obj+0x130);
        if (skin && (d.call(d.method(skin,12),skin,{get(int(::game::exe::var::hotDraw::skinnedAnimator))})&255)) {
            if (Word src=get(obj+0x190)) { wrote=3*std::max(bonesThatFit(start,static_cast<int>(get(get(skin+0x34)+8))),0); copy(dst,src,16*wrote); }
        } else {
            int n=bonesThatFit(start,static_cast<int>(get(obj+0x188)));
            for (int i=0;i<n;++i) {
                Word record=get(obj+0x184)+96*i;
                Matrix absolute=world(get(record));
                Matrix inv=inverse(obj);
                writeMatrix(dst+48*i,product(product(matrix(record+32),absolute),inv),3);
            }
            if (n>0) wrote=3u*n;
        }
        return wrote;
    }
    void inverseWorld() {
        Word reg=byte(desc(false)+9);
        if (reg!=255) {
            unsigned rows=byte(desc(false)+0x3f);
            writeMatrix(vs+16*reg,inverse(node()),rows);
        }
    }
    void pairs() {
        Word a=byte(desc(false)+0x20), b=byte(desc(false)+0x21);
        if (a==255) return;
        Word remaining=b-a;
        Word owner=get(get(pass+0x14)+0xc4);
        Word budget=get(owner+(get(get(packet+16)+0x198)==2 ? 0x24 : 0x20));
        for (Word i=0;i<get(section()+0x4c) && remaining && budget;++i) {
            Word stream=get(section()+0x3c+4*i);
            bool populated=get(stream+0x50)!=0;
            Word getter=d.method(stream,0x24);
            Word layout=getter==0xb48ce0 ? BSP_D3D9LogicalVertexStream_GetDeclaration(d.rt.map(stream))
                                        : d.call(getter,stream);
            int count=std::min(static_cast<int>(get(layout+16)),static_cast<int>(b-a));
            if (count<=0) continue;
            Word dstA=vs+16*a,dstB=vs+16*b;
            a+=count;
            b+=count;
            for (int j=0;j<count;++j) {

                if (populated) {
                    Word src=get(stream+0x50)+32*j;
                    copy(dstA,src,16);
                    copy(dstB,src+16,16);
                } else {
                    for (int k=0;k<4;++k) d.put(dstA+4*k,0x3f800000);
                    std::memset(d.rt.map(dstB),0,16);
                }
                --budget;
                --remaining;

                dstA+=16;
                dstB+=16;
            }
        }
    }
    void scalar(Word dst,float x) {
        float value[4]={x,0,0,0};
        std::memcpy(d.rt.map(dst),value,16);
    }
    float number(Word p) {
        float x;
        std::memcpy(&x,d.rt.map(p),4);
        return x;
    }
    float fade() {
        Word obj=get(packet+8), n=get(obj+0x50);
        float farValue=n ? number(obj+4+16*n) : 0.995f;
        float nearValue=farValue*0.01f;
        float value=1-(number(packet)-(farValue-nearValue))*(1/nearValue);
        return std::clamp(value,0.f,1.f);
    }
    // (the parts of run() the frame packet also calls alone, render64_scne_1412)
    void materialColor() {
        for (bool pixel : {true,false}) {
            Word reg=byte(desc(pixel)+0x37);
            if (reg!=255) copy((pixel ? ps : vs)+16*reg,get(section()+0x20)+0x38,16);
        }
    }
    void shadowTexture() {
        d.bind(d.renderer(),get(pass+0x7c),BSP_ShadowTextureHolder_GetTexture(d.rt.map(get(get(int(::game::exe::var::ship::updateSubmarine))+0x3c))));
    }
    void lightTexture() {
        Word head=get(get(node()+0x170)+0x1c), it=get(head);
        if (it==head) throw std::out_of_range("empty scene light list");
        Word light=BSP_Light_GetShadowMapOwner(d.rt.map(get(it+8))), r=d.renderer();
        Word tex=light ? d.call(d.method(light,8),light) : get(pass+0x84);
        d.bind(r,get(pass+0x78),tex);
    }
    void run() {
        for (Word i=0;i<get(pass+0x6c);++i) {
            Word slot=pass+0x5c+4*i, obj=get(get(slot)+4), r=d.renderer();
            Word tex=d.call(d.method(obj,0x2c),obj);
            d.bind(r,get(get(slot)),tex);
            obj=get(get(slot)+4);
            d.call(d.method(obj,0x30),obj,{packet,desc(false),desc(true),vs-4,ps-4});
        }
        variables();
        bones();
        pairs();
        for (bool pixel : {false,true}) {
            Word reg=byte(desc(pixel)+8);
            if (reg!=255) {
                unsigned rows=byte(desc(false)+0x3e);
                writeMatrix((pixel ? ps : vs)+16*reg,world(node()),rows);
            }
        }
        for (bool pixel : {false,true}) {
            Word reg=byte(desc(pixel)+0x33);
            if (reg!=255) scalar((pixel ? ps : vs)+16*reg,number(packet+24));
        }
        Word reg=byte(desc(true)+0x34);
        if (reg!=255) {
            scalar(ps+16*reg,fade());
        }
        inverseWorld();
        materialColor();
        if (get(pass+0x7c)!=Word(-1)) shadowTexture();
        if (get(pass+0x78)!=Word(-1)) lightTexture();
        Word lights=node()+0x164;
        reg=byte(desc(false)+0x35);
        if (reg==255) return;
        Word n=static_cast<Word>(std::min(static_cast<int>(get(lights+4)),4));
        scalar(vs+16*reg,static_cast<float>(n));
        reg=byte(desc(false)+0x36);
        if (reg==255) return;
        for (Word i=0;i<n;++i) {
            Word light=get(get(lights)+4*i), dst=vs+16*reg+32*i;
            copy(dst,light+0x1ec,16);
            copy(dst+16,light+0x184,16);
        }
    }
};
template<class Mem>
void Draw<Mem>::constants(Word pass,Word packet) { Constants<Mem>{*this,pass,packet}.run(); }
template<class Mem>
void Draw<Mem>::stats(Word manager, Word owner, Word kind, Word n, Word vertices, Word vs, Word ps) {
    if (!*rt.map(manager+0x681)) return;
    constexpr Word stride=0x12c;
    Word key=manager+0x684, size=get(key), data=get(key+4);
    Word begin=get(manager+0x690), end=get(manager+0x694), row=0;
    for (Word p=begin;p!=end;p+=stride) {
        if (get(p)==owner && get(p+0x11c)==size &&
            (!size || !std::strcmp(reinterpret_cast<char*>(rt.map(get(p+0x120))),
                                   reinterpret_cast<char*>(rt.map(data))))) row=p;
    }
    if (!row) {
        Word count=(end-begin)/stride, cap=(get(manager+0x698)-begin)/stride;
        if (count==::game::exe::var::rdata::rdata_DA740D) throw std::length_error("draw statistics");
        Word suffix=get(owner+0xb8);
        if (suffix>=Word(-1)-size) throw std::length_error("draw statistic name");
        Word keyCopy=0,nameCopy=0,newBegin=0;
        try {
            if (size) {
                keyCopy=allocate(size+1,true);
                std::memcpy(rt.map(keyCopy),rt.map(data),size);
                *rt.map(keyCopy+size)=0;
            }
            if (size+suffix) {
                nameCopy=allocate(size+suffix+1,true);
                if (size) std::memcpy(rt.map(nameCopy),rt.map(keyCopy),size);
                if (suffix) std::memcpy(rt.map(nameCopy+size),rt.map(get(owner+0xbc)),suffix);
                *rt.map(nameCopy+size+suffix)=0;
            }
            if (count==cap) {
                Word grown=cap+cap/2;
                cap=std::max(count+1,grown>int(::game::exe::var::rdata::rdata_DA740D) ? 0u : grown);
                newBegin=allocate(cap*stride,false);
            }
        } catch (...) {
            if (nameCopy) release(nameCopy,size+suffix+1,true);
            if (keyCopy) release(keyCopy,size+1,true);
            throw;
        }
        if (newBegin) {
            if (count) std::memcpy(rt.map(newBegin),rt.map(begin),count*stride);
            Word oldCap=get(manager+0x698)-begin;
            if (begin) release(begin,oldCap,false);
            begin=newBegin;
            end=begin+count*stride;
            put(manager+0x690,begin);
            put(manager+0x698,begin+cap*stride);
        }
        row=end;
        std::memset(rt.map(row),0,stride);
        put(row,owner);
        put(row+0x11c,size);
        put(row+0x120,keyCopy);
        put(row+0x124,size+suffix);
        put(row+0x128,nameCopy);
        put(manager+0x694,end+stride);
    }
    Word bank=row+4*kind;
    add(bank+4);
    add(bank+0x3c,n);
    add(bank+0x74,vertices);
    add(bank+0xac,vs);
    add(bank+0xe4,ps);
}
Word vertexCount(Word type, Word n) {
    switch (type) {
    case 1: return n;
    case 2: return n*2;
    case 3: return n+1;
    case 4: return n*3;
    case 5: case 6: return n+2;
    default: return 0;
    }
}
// The entry logic, once for both memory views (o_port_entry_cost G2: was ApplyStateAndDraw's body, unchanged
// except rt->map(x) -> d.rt.map(x)).
template<class Mem>
void applyStateAndDraw(Mem memory, Word pass, const Word args[6]) {
    Draw<Mem> d{memory};
    Word r=d.renderer(), packet=args[0], section=d.get(packet+4);
    d.block(r,d.get(pass+0x18),false);
    d.block(r,d.get(pass+0x20),true);
    Word material=d.get(d.get(packet+4)+0x20);
    Word state=BSP_Material_GetWord104(d.rt.map(material));
    if (static_cast<int>(state)>=0) {
        Word live=d.renderer();
        d.call(::game::exe::fn::d3D9Renderer::setRenderStateCached,live,{0x39,state});
    }
    d.shader(r,d.get(pass+0x54),false);
    d.shader(r,d.get(pass+0x58),true);
    d.textures(pass,section);
    d.constants(pass,packet);
    Word start=d.get(int(::game::exe::var::data::data_E13078));
    Word vs=*d.rt.map(d.get(pass+0x70)+0x74)-start;
    Word ps=*d.rt.map(d.get(pass+0x74)+0x74)-start;
    if (static_cast<int>(vs)>0) {
        d.upload(d.renderer(),start,vs,false);
        start=d.get(int(::game::exe::var::data::data_E13078));
    }
    if (static_cast<int>(*d.rt.map(d.get(pass+0x74)+0x74)-start)>0)
        d.upload(d.renderer(),start,ps,true);
    Word callback=d.get(d.get(d.get(packet+4)+0x20)+8);
    if (callback) d.call(callback,packet);
    r=d.renderer();
    Word n, vertices;
    const bool indexed=(args[2]&255)!=0;
    d.drawPrimitive(r,section,indexed,args[indexed ? 4 : 5]);
    n=d.get(section+24);
    vertices=indexed ? d.get(section+16) : vertexCount(d.get(section+8),n);
    d.stats(d.get(int(::game::exe::var::ship::updateSubmarine)),BSP_RenderChild_GetMaterial14(d.rt.map(pass)),
            d.get(d.get(packet+16)+0x198),n,vertices,vs,ps);
}
}
void ApplyStateAndDraw(Runtime* rt, Word pass, const Word args[6]) {
    applyStateAndDraw(ViaRuntime(*rt), pass, args);
}
void ApplyStateAndDrawLinear(const LinearRuntime* rt, Word pass, const Word args[6]) {
    applyStateAndDraw(ViaLinear(*rt), pass, args);
}
void ApplyStateOnlyLinear(const LinearRuntime* rt, Word pass, Word packet, Word stages) {   // render64_scne_1412: the state half of applyStateAndDraw
    Draw<ViaLinear> d{ViaLinear(*rt)};
    const Word r=d.renderer(), section=d.get(packet+4);
    d.block(r,d.get(pass+0x18),false);
    d.block(r,d.get(pass+0x20),true);
    const Word state=BSP_Material_GetWord104(d.rt.map(d.get(section+0x20)));
    // B24460's own cache test first (valid byte, value): no call when nothing changes
    if (static_cast<int>(state)>=0 && !(*d.rt.map(r+0x40+0x39) && d.get(r+0x114+4*0x39)==state)) d.call(::game::exe::fn::d3D9Renderer::setRenderStateCached,r,{0x39,state});
    if (stages>>28&1) { d.shader(r,d.get(pass+0x54),false); d.shader(r,d.get(pass+0x58),true); }
    if (stages&0xfffff) d.textures(pass,section,stages&0xfffff);
    if (stages>>29) {   // the shadow map (bit 30) / the light's shadow texture (bit 29) on a stage above 7
        Constants<ViaLinear> c{d,pass,packet};
        if (stages>>30&1) c.shadowTexture();
        if (stages>>29&1) c.lightTexture();
    }
}
Word EntryFadeLinear(const LinearRuntime* rt, Word packet) {
    Draw<ViaLinear> d{ViaLinear(*rt)};
    const float value=Constants<ViaLinear>{d, 0, packet}.fade();
    Word bits;
    std::memcpy(&bits,&value,4);
    return bits;
}
Word EntryBlocksLinear(const LinearRuntime* rt, Word pass, Word packet, Word pairs) {   // render64_scne_1412: material variables, bones, inverse world, material colour, into the mirrors
    Draw<ViaLinear> d{ViaLinear(*rt)};
    Constants<ViaLinear> c{d, pass, packet};
    c.variables();
    const Word wrote=c.bones();
    if (pairs) c.pairs();   // vertex element scale / offset (dynamic meshes: not in the element table)
    c.inverseWorld();
    c.materialColor();
    return wrote;
}
void NodeWorldLinear(const LinearRuntime* rt, Word node, Word out[16]) {   // parallel_frame_1312 frame_packet (CHUA THU)
    Draw<ViaLinear> d{ViaLinear(*rt)};
    Constants<ViaLinear> c{d, 0, 0};
    const Matrix m = c.world(node);
    std::memcpy(out, m.data(), 64);
}
}
