// loading_queue.h - loading queue
#pragma once
#include "../gui_common.h"
#include "screens.h"
#include "library_screen.h"

namespace gui::tactical_library {

// ---------------------------------------------------------------- loading queue

// new places hold 0
inline void __fastcall resizeJobs(PtrArray<LoadingJob>* self, int /*edx*/, int32_t count) {
    if (self->capacity < count) game::reserveNativeLoadingJobPointers(self, count);
    for (int32_t i = self->size; i < count; ++i) self->data[i] = nullptr;
    self->size = count;
}

inline void __fastcall pushJob(PtrArray<LoadingJob>* self, int /*edx*/, const Ptr32<LoadingJob>* job) {
    if (self->size == self->capacity) game::reserveNativeLoadingJobPointers(self, self->capacity * 2 > 1 ? self->capacity * 2 : 1);
    const uint32_t place = addressOf(static_cast<Ptr32<LoadingJob>*>(self->data)) + static_cast<uint32_t>(self->size) * 4;
    if (place != 0) *ptr<Ptr32<LoadingJob>>(place) = *job;
    self->size += 1;
}

// made at the first call, under the lock of the singletons
inline LoadingQueue* __cdecl loadingQueue() {
    Ptr32<LoadingQueue>& instance = global<Ptr32<LoadingQueue>>(game::kLoadingQueue);
    return singleton(instance, [&instance] {
        void* const memory = allocate(sizeof(LoadingQueue));
        instance = memory != nullptr ? game::loadingQueueConstruct(memory) : nullptr;
        game::singletonLifetimeRegister(singletonManager(), static_cast<LoadingQueue*>(instance));
    });
}

// the worker thread: waits, loads the resource of the job's first item, says it is done
inline uint32_t __stdcall loadingWorkerMain(LoadingWorker* worker) {
    vcall<void, 8>(worker->signal);
    while (worker->stop == 0) {
        {
            const TempString name(textOf(&worker->job->items->resourceName));
            LoadingWorkItem* const item = worker->job->items;
            item->resource = game::resourceLoadWithGameFactory(&name);
        }
        vcall<void, 0xC>(worker->signal);
        vcall<void, 8>(worker->signal);
    }
    return 1;
}

// destructor
inline void __fastcall destroyAwardRecord(AwardRecord* self, int /*edx*/) {
    if (uint32_t* const values = self->values.first) game::freeObject(values);
    self->values.first = nullptr;
    self->values.last = nullptr;
    self->values.capacityEnd = nullptr;
    game::awardIndexListDestroyActualStorage(self->indexList);
    releaseString(self->text28);
    releaseString(self->text1C);
    releaseString(self->text14);
    releaseString(self->text0C);
    releaseString(self->text00);
}

// asks for the job's file; OnFileStoreReady is told when it is there
inline bool requestFile(const Ptr32<LoadingJob>* slot) {
    void* const factory = game::fileStoreFactoryGetSingleton<void*>();
    const NativeString* const name = &(*slot)->fileName;
    void* const store = game::fileStoreFactoryGetOrCreate<void*>(factory);
    return game::fileStoreRequestFile(store, name, game::kLoadingQueueOnFileStoreReady) != 0;
}

// one step of the first job
inline void __fastcall updateLoadingQueue(LoadingQueue* self, int /*edx*/) {
    if (self->jobs.size == 0) return;
    const LoadingJob* const first = self->jobs.data[0];
    if (first->cancelled != 0 && (first->state == Waiting || first->state == FileReady)) retireFrontJob(self);
    if (self->jobs.size == 0) return;
    const Ptr32<LoadingJob>* const slot = self->jobs.data;
    LoadingJob* const job = *slot;
    switch (job->state) {
    case Waiting:
        if (global<Ptr32<const uint8_t>>(game::kFileSystem)[0x78] != 0) {            // the file system works by itself (guess): the answer comes later
            if (requestFile(slot)) job->state = Requested;
            else job->cancelled = 1;
        } else {
            job->state = requestFile(slot) ? Requested : FileReady;
        }
        break;
    case FileReady:
        game::loadingJobEnsureFileBlock(job);
        job->state = Working;
        startWork(self, job);
        break;
    case Working:
        if (vcall<bool, 0x10>(self->worker)) break;                                 // still busy
        if (job->cancelled != 0) {
            game::releaseNativeResourceSlot(&job->items->resource);
            while (self->jobs.size != 0) retireFrontJob(self);
            break;
        }
        if (const uint32_t finished = job->finished) {
            const LoadingWorkItem* const item = job->items;
            icall<void>(finished, ptr<void>(finished), item->resource, item->userData);
        }
        game::loadingWorkItemsErase(&job->items, 0);                                   // the first item is done
        if (job->itemCount == 0) retireFrontJob(self);
        else startWork(self, job);
        break;
    default:
        break;
    }
}

// destructor
inline void __fastcall destroyLoadingQueue(LoadingQueue* self, int /*edx*/) {
    self->vtable = game::kLoadingQueueVtable;
    game::loadingQueueStopAndWait(self);
    game::resizeNativeLoadingJobPointers(&self->jobs, 0);
    game::freeArray(static_cast<Ptr32<LoadingJob>*>(self->jobs.data));
    if (self->worker != nullptr) {
        vcall<void, 0>(self->worker, 1);                            // delete
        self->worker = nullptr;
    }
    global<uint32_t>(game::kLoadingQueue) = 0;
    self->vtable = game::kSingletonBaseVtable;                                        // base class
}

}  // namespace gui::tactical_library
