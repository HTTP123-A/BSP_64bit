"""Check direct step callbacks and the ordering that protects queued removals.
Virtual targets require separate source review. Plants only change in-memory copies.
"""
import argparse
from pathlib import Path
import re

SRC = Path(__file__).resolve().parents[2] / "src"
OWN = SRC / "x64/clean/own"
FILES = dict(step=OWN / "scene/step_jobs.cpp", tick=OWN / "hot_tick.cpp",
             queue=OWN / "shared/frame_queue.h", pool=OWN / "shared/frame_jobs.cpp",
             world=SRC / "game/world/game_world/src/gw_world.h",
             store=OWN / "files/file_store.cpp", vfs=OWN / "files/file_system.cpp",
             boot=OWN / "generated_mixed/xshared73d410f_01.cpp",
             kill=OWN / "generated_scene/xscene925c90e_01.cpp")


def body(source, name):
    match = re.search(r"\b" + name + r"\s*\([^;{}]*\)\s*\{", source)
    if not match:
        raise ValueError("missing " + name)
    depth = 1
    for i in range(match.end(), len(source)):
        depth += (source[i] == "{") - (source[i] == "}")
        if not depth:
            return re.sub(r"\s+", "", source[match.end():i])
    raise ValueError("unclosed " + name)


def review(files):
    errors = []
    src = {k: re.sub(r"//[^\n]*|/\*.*?\*/", "", v, flags=re.S) for k, v in files.items()}

    def ordered(key, fn, *parts):
        code = body(src[key], fn)
        pos = 0
        for part in parts:
            if code.count(part) != 1 or code.find(part, pos) < 0:
                errors.append(f"{fn}: missing, repeated or out of order: {part}")
                return
            pos = code.index(part, pos) + len(part)

    ordered("queue", "take", "job(int(unsigned(word))-1);", "left.fetch_sub(1)")
    ordered("queue", "run", "left.store(count);", "take(number,job);", "for(intn;(n=left.load())!=0;)")
    ordered("pool", "start", "board.queue.run(", "list->isRunning=0;")
    ordered("step", "runWave", "callVirtual(pool,1,{call(job,0),node});",
            "}if(jobs)callVirtual(jobPool(),2,")
    ordered("step", "runFixedSteps", "Wave1_GetDescriptor", "Wave2_GetDescriptor",
            "Wave3_GetDescriptor", "BSP_MissionLuaHost_DrainQueuedCalls",
            "BSP_TickRegistry_FlushPendingGroups", "BSP_EntityEventQueues_FlushPending",
            "BSP_World_ReleaseExpiredObjects", "runWave(fn::script::BSP_StepJobInterpolation")
    ordered("kill", "MissionEntity_Kill", "self->field_5F=1;", "g_F899B8.get()", "STL_list_BuyNodeEntityPtr(")
    ordered("boot", "Application_Initialize", "VFS_RegisterProviderFactory(vfs2,exe::FileStoreFactory_GetSingleton",
            "NativeString_Assign(&string3,kText_filestore);exe::VFS_MountSystemPath(g_109CEEC,&string3,",
            "Threading_CreateGlobalLock()", "Game_ConstructActualStorage(")

    ordered("vfs", "mountSystemName", "kMakePlace=6;", "callVirtual<FilePlace*>(files,kMakePlace,")
    ordered("vfs", "makePlace", "kMake=1;", "callVirtual<FilePlace*>(factory.get(),kMake,")
    ordered("store", "open", "equalsCStringInsensitive", "exe::var::text::filestore", "returnstore(f);")
    ordered("store", "store", "if(!f->store)f->store.address=call(", "returnf->store.get();")

    # Existing owner retirement is immediate. Permit only this exact block.
    retire = ("if(element->isLeaving){{constListLockheld(c);takeOut(list,*element);"
              "element->list=0;}callVirtual(c,element,0,{1});if(list.count==0)return;}")
    for key, fn in (("step", "moveWave"), ("step", "tickWave"), ("step", "stepWave"),
                    ("step", "refreshWorld"), ("tick", "runAll"), ("world", "stepjob_interp_run_875160"),
                    ("kill", "MissionEntity_Kill"), ("pool", "execute")):
        code = body(src[key], fn)
        if fn == "execute":
            # Slot zero on the descriptor invokes the job.
            code = code.replace("callVirtual(job.target.get(),0,{job.argument});", "", 1)
        if fn == "runAll":
            code = code.replace(retire, "", 1)
        if re.search(r"destroy|destruct|unlink|moveUnder\(|step::move\b|reparent|requeue|"
                     r"takeOut\(|putIn\(|BaseCleanup|ClearSubList|delete|free\(|release\(|remove\(|FlushPending|"
                     r"ReleaseExpired|callVirtual\([^;]*?,0[,)]|vfn\(e,\w+,0\)", code, re.I):
            errors.append(fn + ": direct lifetime operation needs review")
    return errors


PLANTS = [
    ("queue", "left.fetch_sub(1)", "left.load()"),
    ("step", "if (jobs) callVirtual", "if (false) callVirtual"),
    ("step", "callVirtual(thing, 1,", "destroy(thing); callVirtual(thing, 1,"),
    ("step", "callVirtual(thing, 2,", "callVirtual(thing, 0,"),
    ("step", "call(exe::fn::other::BSP_TickElement_RunSubNodes", "unlink(list); call(run"),
    ("tick", "element = next;", "takeOut(list, *next); element = next;"),
    ("kill", "self->field_5F = 1;", "self->field_5F = 1; callVirtual(self, 0, {1});"),
    ("step", "BSP_EntityEventQueues_FlushPending", "skip"),
    ("store", "return store(f);", "return nullptr;"),
    ("vfs", "kMakePlace = 6", "kMakePlace = 5"),
    ("boot", "kText_filestore", "anotherPlace"),
    ("world", "vfn(e, job, 4)", "vfn(e, job, 0)"),
]


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--selftest", action="store_true")
    args = parser.parse_args()
    files = {key: path.read_text(encoding="utf-8") for key, path in FILES.items()}
    errors = review(files)
    if args.selftest and not errors:
        for key, old, bad in PLANTS:
            if files[key].count(old) != 1 or not review({**files, key: files[key].replace(old, bad)}):
                errors.append("missing or undetected plant: " + old)
    if errors:
        raise SystemExit("\n".join(errors))
    print("step_lifetime OK", len(PLANTS) if args.selftest else 0, "plants")
