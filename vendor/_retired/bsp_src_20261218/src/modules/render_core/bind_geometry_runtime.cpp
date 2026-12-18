#include "bind_geometry_runtime.h"
#include "bind_geometry.h"
#include "rc_mem.h"   // o_port_entry_cost G2: ViaRuntime / ViaLinear
#include <initializer_list>
#include <cstring>
#include <algorithm>
#include <stdexcept>
#include "../render_misc/render_fields.h"

namespace render_core {
namespace {
template<class Mem>   // ViaRuntime (callbacks) or ViaLinear (inline loads), rc_mem.h
struct AdapterT final : bindgeom::Host {
    Mem rt;
    Word scratch;
    AdapterT(Mem memory, Word plane) : rt(memory), scratch(plane) {}
    unsigned char* resolve(Word p) override { return rt.map(p); }
    Word read(Word p) { Word v; std::memcpy(&v,resolve(p),4); return v; }
    void write(Word p, Word v) { std::memcpy(resolve(p),&v,4); }
    void add(Word p, Word delta) { write(p,read(p)+delta); }
    Word call(Word target, Word self, std::initializer_list<Word> args) {
        return rt.invoke(target,self,args.begin(),static_cast<Word>(args.size()));
    }
    Word slot(Word object,Word offset) { return read(read(object)+offset); }
    Word renderer() override { return read(::game::exe::var::mission::renderer); }
    Word& lastMaterial() override { return *reinterpret_cast<Word*>(resolve(::game::exe::var::hotDraw::drawCounter)); }
    Word streamStatus(Word stream) override { return call(slot(stream,0x28),stream,{}); }
    Word vertexCount(Word stream) override { return call(slot(stream,0x20),stream,{}); }
    void bindStream(Word r,Word i,Word stream) override { call(slot(r,0x134),r,{i,stream}); }
    void frequency(Word r,Word i,Word value) override { call(::game::exe::fn::render::BSP_D3D9Renderer_SetStreamFrequencyCached,r,{i,value}); }
    Word allocate(Word bytes) {
        Word p=call(::game::exe::fn::crt::newMemory,0,{bytes});
        if (!p) throw std::bad_alloc();
        return p;
    }
    void release(Word p) { call(::game::exe::fn::ship::deleteSlot,0,{p}); }
    Word registry() { // 415350 -> BD0960, BD0600, BD1860
        Word reg=read(::game::exe::var::shared::singletons);
        if (reg) return reg;
        reg=allocate(0x14);
        Word entries=0, lock=0;
        try {
            entries=allocate(0x400);
            write(reg+4,entries);
            write(reg+8,entries);
            write(reg+12,entries+0x400);
            lock=allocate(0x1c);
            call(read(::game::exe::var::scene::startLock),0,{lock});
            write(lock+0x18,0);
            write(reg+16,lock);
        } catch (...) {
            if (lock) release(lock);
            if (entries) release(entries);
            release(reg);
            throw;
        }
        write(::game::exe::var::shared::singletons,reg);
        return reg;
    }
    void appendManager(Word reg,Word manager) { // BD0C30 -> BD0BC0
        Word first=read(reg+4), end=read(reg+8), limit=read(reg+12);
        if (end==limit) {
            Word count=(end-first)/4;
            if (count==0x3fffffff) throw std::length_error("scene manager registry");
            Word grown=count+count/2;
            Word capacity=std::max(count+1,grown>0x3fffffff ? 0u : grown);
            Word buffer=allocate(4*capacity);
            if (count) std::memcpy(resolve(buffer),resolve(first),4*count);
            write(buffer+4*count,manager);
            if (first) release(first);
            write(reg+4,buffer);
            write(reg+12,buffer+4*capacity);
            end=buffer+4*count;
        } else write(end,manager);
        write(reg+8,end+4);
    }
    Word sceneManager() override { // 4C11F0, B1F280
        Word manager=read(::game::exe::var::data::data_F8D440);
        if (manager) return manager;
        Word lock=read(registry()+16);
        if (lock) {
            call(read(::game::exe::var::imports::enterCriticalSection),0,{lock});
            add(lock+0x18,1);
        }
        try {
            if (!read(::game::exe::var::data::data_F8D440)) {
                manager=allocate(0x34);
                write(manager,::game::exe::var::rdata::rdata_D5E5F4);
                for (Word offset : {8u,0x10u,0x14u,0x18u,0x1cu,0x24u,0x28u,0x2cu,0x30u})
                    write(manager+offset,0);
                *resolve(manager+4)=0;
                *resolve(manager+12)=0;
                if (read(manager+0x20)==2) {
                    Word r=read(::game::exe::var::mission::renderer);
                    call(slot(r,0x11c),r,{});
                }
                write(manager+0x20,0);
                *resolve(manager+4)=1;
                *resolve(manager+12)=1;
                write(::game::exe::var::data::data_F8D440,manager);
                appendManager(registry(),manager);
            }
        } catch (...) {
            if (lock) {
                add(lock+0x18,Word(-1));
                call(read(::game::exe::var::imports::leaveCriticalSection),0,{lock});
            }
            throw;
        }
        if (lock) {
            add(lock+0x18,Word(-1));
            call(read(::game::exe::var::imports::leaveCriticalSection),0,{lock});
        }
        return read(::game::exe::var::data::data_F8D440);
    }
    void enablePlane(Word r,const float plane[4]) override {
        std::memcpy(resolve(scratch),plane,16);
        call(::game::exe::fn::planes::Renderer_AppendClipPlane,r,{scratch});
    }
    void disablePlane(Word r) override { call(::game::exe::fn::planes::Renderer_RestorePendingClipPlanes,r,{}); }
    void bindLayout(Word r,Word layout) override { call(slot(r,0xe0),r,{layout}); }
    void bindIndices(Word r,Word indices,Word base) override { call(slot(r,0x138),r,{indices,base}); }
    void applyDraw(Word self,Word packet,Word arg,Word indexed,Word indices,Word count,Word base) override {
        const Word args[] = {packet,arg,indexed,indices,count,base};
        rt.invoke(0xb44af7u + read(0xb44af3),self,args,6);
    }
};
using Adapter = AdapterT<ViaRuntime>;   // today's adapter (Runtime callbacks); the module tests use this name
}
void BindGeometryAndDraw(Runtime* runtime,Word pass,Word packet,Word arg,Word scratchPlane) {
    Adapter adapter(*runtime,scratchPlane);
    bindgeom::bindGeometryAndDraw(adapter,pass,packet,arg);
}
void ApplyPassStateLinear(const LinearRuntime* runtime,Word pass,Word packet,Word stages,Word scratchPlane) {
    AdapterT<ViaLinear> adapter(*runtime,scratchPlane);
    // (applyClip does the same test; the common case "same effect" costs two loads here)
    if (adapter.read(pass+0x14)!=adapter.read(::game::exe::var::hotDraw::drawCounter)) bindgeom::applyClip(adapter,pass,packet);
    ApplyStateOnlyLinear(runtime,pass,packet,stages);
}
Word BindMeshLinear(const LinearRuntime* runtime,Word packet,Word scratchPlane) {
    AdapterT<ViaLinear> adapter(*runtime,scratchPlane);
    return bindgeom::bindMesh(adapter,packet);
}
void BindGeometryAndDrawLinear(const LinearRuntime* runtime,Word pass,Word packet,Word arg,Word scratchPlane) {
    AdapterT<ViaLinear> adapter(*runtime,scratchPlane);
    bindgeom::bindGeometryAndDraw(adapter,pass,packet,arg);
}
}
