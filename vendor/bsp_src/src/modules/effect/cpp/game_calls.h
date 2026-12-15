// game_calls.h - every function and variable of the game the effects use, by name. The only place with addresses (and the tables *.inc: what we replace).
// Functions we replaced are called through the game's address too: a switched-off one then still works.
#pragma once
#include "sound_types.h"

namespace effect {
// ---- memory, strings, locks
inline void* allocate(uint32_t bytes) { return cdecl_<void*, 0xBF681B>(bytes); }                  // operator new
inline void* allocateArray(uint32_t bytes) { return cdecl_<void*, 0xBF55BE>(bytes); }
inline void freeObject(void* p) { cdecl_<void, 0xBF65AC>(p); }
inline void freeArray(void* p) { cdecl_<void, 0xBF6989>(p); }
template <class T> inline T* allocate() { return static_cast<T*>(allocate(static_cast<uint32_t>(sizeof(T)))); }
inline int32_t interlockedIncrement(int32_t* value) { return icall<int32_t>(global<uint32_t>(0xCE221C), nullptr, value); }
inline int32_t interlockedDecrement(int32_t* value) { return icall<int32_t>(global<uint32_t>(0xCE2220), nullptr, value); }
inline void enterSection(CountedLock* lock) { icall<void>(global<uint32_t>(0xCE2218), nullptr, lock); }
inline void leaveSection(CountedLock* lock) { icall<void>(global<uint32_t>(0xCE2210), nullptr, lock); }
inline void destroyRefCountedBase(void* object) { thiscall<void, 0xBD30F0>(object); }
inline int32_t compareNoCase(const char* a, const char* b) { return cdecl_<int32_t, 0xBF7FBF>(a, b); }
inline void makeLowerCase(NativeString* text) { thiscall<void, 0x4BCC00>(text); }
inline void makeString(NativeString* to, const char* text) { thiscall<void*, 0x41E870>(to, text); }
inline const NativeString* joinStrings(const NativeString* first, NativeString* out, const NativeString* second) { return thiscall<const NativeString*, 0x4261A0>(first, out, second); }
struct LifetimeManager { uint8_t unknown00[0x10]; Ptr32<CountedLock> lock; };                     // deletes the singletons at the end of the program
inline LifetimeManager* lifetimeManager() { return cdecl_<LifetimeManager*, 0x415350>(); }
inline void registerLifetime(LifetimeManager* manager, void* object) { thiscall<void, 0xBD0C30>(manager, object); }
constexpr uint32_t kSingletonBaseVtable = 0xCE3818;

// ---- random numbers: one generator for the whole simulation
inline uint32_t nextRandom() { return thiscall<uint32_t, 0xBD2FC0>(nullptr); }
inline float randomUnit() { return thiscall<float, 0xBD2F40>(nullptr); }                          // 0 .. 1
inline float randomBetween(float low, float high) { return fastcall<float, 0xBD2F10>(nullptr, 0, low, high); }

// ---- scene
inline Scene* scene() { return global<Ptr32<Scene>>(0xE188A8); }
inline void computeWorld(Node* node) { thiscall<void, 0xB6DB70>(node); }
inline void unlinkNode(Node* node) { thiscall<void, 0xB6DFA0>(node); }
inline void propagateRoot(Node* node, uint32_t root) { thiscall<void*, 0xB6D890>(node, root); }
inline const Vec3* localPosition(const Node* node, Vec3* scratch) { return thiscall<const Vec3*, 0xB6E0A0>(node, scratch); }
inline const Matrix* localMatrix(const Node* node) { return thiscall<const Matrix*, 0xB6DB60>(node); }
inline const Matrix* inverseWorld(const Node* node) { return thiscall<const Matrix*, 0xB6E0D0>(node); }
inline void attachTo(Node* node, Node* parent) { thiscall<void, 0xB6E680>(node, parent); }
inline Node* newNode(const NativeString* name) {
    void* const memory = fastcall<void*, 0xB6ED70>(ptr<void>(0x174), 0);
    return memory ? thiscall<Node*, 0xB6F5A0>(memory, name) : nullptr;
}
inline void moveNode(Node* node, const Vec3* place) { vcall<void, 0x30>(node, place); }
inline void placeNode(Node* node, const Matrix* world) { vcall<void, 0x34>(node, world); }
inline void setLocalMatrix(Node* node, const Matrix* local) { vcall<void, 0x38>(node, local); }
inline void* meshOf(const Node* model) { return thiscall<void*, 0xB74640>(model, 0); }
inline void* elementOf(const void* mesh) { return thiscall<void*, 0xB732C0>(mesh, 0); }
inline void setModelBounds(Node* model, const void* sphere) { thiscall<void, 0xB74390>(model, sphere); }
inline void setMeshBounds(void* mesh, const Sphere* sphere) { thiscall<void, 0xB72650>(mesh, sphere); }
inline void setElementBounds(void* element, const Sphere* sphere) { thiscall<void, 0xB855B0>(element, sphere); }
inline const Vec3& wind() { return global<Vec3>(0xE13028); }
inline float length(const Vec3& v) { return thiscall<float, 0x419440>(&v); }
inline Matrix* multiply(const Matrix* left, Matrix* out, const Matrix* right) { return thiscall<Matrix*, 0x413920>(left, out, right); }
inline const Vec3* transformPoint(const Vec3* point, Vec3* out, const Matrix* matrix) { return thiscall<const Vec3*, 0x4142E0>(point, out, matrix); }
inline const Matrix* lookAt(Matrix* out, const Vec3* eye, const Vec3* target, float upX, float upY, float upZ) { return fastcall<const Matrix*, 0xB63F10>(out, addressOf(eye), target, upX, upY, upZ); }

// ---- effects
constexpr uint32_t kPointEffectVtable = 0xD0D3EC, kPartVtable = 0xD0C88C, kPartEventVtable = 0xD0C888, kComponentVtable = 0xD0D570;
struct PartVtables { uint32_t object, events; };
inline constexpr PartVtables kModelVtables = {0xD0DE18, 0xD0DE14}, kSoundVtables = {0xD0DD78, 0xD0DD74}, kSplashVtables = {0xD0DC28, 0xD0DC24}, kDropsVtables = {0xD0DBB8, 0xD0DBB4};
inline constexpr PartVtables kStormVtables = {0xD0DDD0, 0xD0DDCC}, kTraceLineVtables = {0xD0C98C, 0xD0C988};
inline CountedLock* effectLock() { return cdecl_<LockOwner*, 0x866440>()->lock; }                 // every change of an effect takes it
inline CountedLock* deletionLock() { return cdecl_<LockOwner*, 0x866500>()->lock; }
inline LiveEffects* liveEffects() { return cdecl_<LiveEffects*, 0x4D1100>(); }
inline int32_t& liveEffectCount() { return global<int32_t>(0xF87600); }
inline int32_t& madeEffectCount() { return global<int32_t>(0xF87604); }
inline float& jobStep() { return global<float>(0xF87608); }                                       // step and camera for the job threads
inline Ptr32<Camera>& jobCamera() { return global<Ptr32<Camera>>(0xF8760C); }
constexpr uint32_t kLockOwnerSlot = 0xF87650, kLiveEffectsSlot = 0xF8765C, kEffectJobSlot = 0xF87658, kClockSlot = 0xF8D420, kOptionsSlot = 0xF8C27C;
constexpr uint32_t kEffectJobVtable = 0xD0D3E8, kEffectJobLifetimeVtable = 0xD0D3E4, kClockVtable = 0xCE7D38, kClockLifetimeVtable = 0xCE7D24, kOptionsVtable = 0xCECA14;
inline void* constructLockOwner(void* memory) { return thiscall<void*, 0x866230>(memory); }
inline void* constructLiveEffects(void* memory) { return thiscall<void*, 0x4CF700>(memory); }
inline EffectJob* effectJob() { return cdecl_<EffectJob*, 0x8667F0>(); }
struct JobQueue { uint32_t vtable; };
struct JobQueueOwner { uint32_t unknown00; JobQueue queue; };
inline JobQueue* jobQueue() { return &cdecl_<JobQueueOwner*, 0x4C1130>()->queue; }
inline void addJob(JobQueue* queue, EffectJob* job, EffectInstance* instance) { vcall<void, 4>(queue, job, instance); }
inline void waitForJobs(JobQueue* queue) { vcall<void, 8>(queue, 1); }                            // ?
inline bool jobsAreRunning(JobQueue* queue) { return vcall<bool, 0x10>(queue); }

inline PointEffect* constructEffectAt(PointEffect* memory, EffectTemplate* definition, Node* parent, uint32_t root, const Matrix* matrix, uint32_t isRelative, uint32_t startStopped, int32_t value24) {
    return thiscall<PointEffect*, 0x8680B0>(memory, definition, parent, root, matrix, isRelative, startStopped, value24);
}
inline PointEffect* createEffectAt(Ptr32<PointEffect>* out, uint32_t root, EffectTemplate* definition, const Matrix* matrix) { return *fastcall<Ptr32<PointEffect>*, 0x868420>(out, root, definition, matrix, 0, 0); }
inline void destructEffect(PointEffect* effect) { thiscall<void, 0x867680>(effect); }
inline void deleteEffectNow(PointEffect* effect) { vcall<void, 4>(effect, 1); }
inline bool isWorthShowingAt(EffectTemplate* definition, const Vec3* point, Camera* camera) { return thiscall<bool, 0x86A650>(definition, point, camera); }
inline void stopParts(PointEffect* effect) { thiscall<void, 0x867B10>(effect); }
inline void restartParts(PointEffect* effect) { thiscall<void, 0x866F50>(effect); }
inline void updateParts(PointEffect* effect, float dt, Camera* camera) { thiscall<void, 0x867790>(effect, dt, camera); }
inline void advanceEffect(PointEffect* effect, float dt, Camera* camera) { thiscall<void, 0x867D00>(effect, dt, camera); }
inline void startJobs(LiveEffects* all, float dt, Camera* camera) { thiscall<void, 0x866C60>(all, dt, camera); }
inline void deleteDeferred(LiveEffects* all) { thiscall<void, 0x8671A0>(all); }
inline void deferDeletion(LiveEffects* all, PointEffect* effect) { thiscall<void, 0x868010>(all, effect); }
inline void addLiveEffect(LiveEffects* all, PointEffect* effect) { thiscall<void, 0x867500>(all, effect); }
inline void addJobInstance(LiveEffects* all, EffectInstance* instance) { thiscall<void, 0x866A10>(all, instance); }
inline void setEffectWorldMatrix(PointEffect* effect, const Matrix* world) { thiscall<void, 0x53D9C0>(effect, world); }
inline void setEffectRelativeMatrix(PointEffect* effect, const Matrix* relative) { thiscall<void, 0x72AA80>(effect, relative); }
inline bool isEffectFinished(PointEffect* effect) { return thiscall<bool, 0x865FE0>(effect); }
inline void getEffectPlace(const PointEffect* effect, Vec3* out) { thiscall<void, 0x6E0CD0>(effect, out); }
inline void dropParent(Ptr32<Node>* parent) { thiscall<void, 0x42D9A0>(parent, nullptr); }
inline void appendInstance(InstanceList* list, Ptr32<EffectInstance>* instance) { thiscall<void, 0x867320>(list, instance); }
inline void eraseInstanceAt(InstanceList* list, Ptr32<Ptr32<EffectInstance>>* cursor) { thiscall<void, 0x867210>(list, cursor); }
inline void eraseEffectAt(Array<Ptr32<PointEffect>>* list, Ptr32<Ptr32<PointEffect>>* cursor) { thiscall<void, 0x81B010>(list, cursor); }
inline void resizeInstanceList(InstanceList* list, int32_t count) { thiscall<void, 0x8672A0>(list, count); }
inline void assignInstance(Ptr32<EffectInstance>* to, const Ptr32<EffectInstance>* from) { thiscall<void, 0x6FBEB0>(to, from); }
constexpr uint32_t kReserveInstances = 0x8670A0, kReserveSamples = 0x5B8EA0;                      // the functions a resize calls for more room
inline void clearEffectList(void* list) { thiscall<void, 0x4C9550>(list, 0); }
inline void clearSampleList(void* list) { thiscall<void, 0x5B8FA0>(list, 0); }
inline DeletionNode* newDeletionNode(DeletionList* list, DeletionNode* next, DeletionNode* previous, const Ptr32<PointEffect>* effect) { return thiscall<DeletionNode*, 0x8665F0>(list, next, previous, effect); }
inline void growDeletions(DeletionList* list) { thiscall<void, 0x8675E0>(list, 1u); }
inline void clearDeletions(void* list) { thiscall<void, 0x4C5940>(list); }
inline void tellFrameTime(void* listener, float dt) { vcall<void, 0x18>(listener, dt); }
inline void* deleteClock(void* clock, uint32_t flags) { return thiscall<void*, 0x4DE340>(clock, flags); }

// ---- virtual functions of the parts of an effect and of what they are made from
inline bool isPartFinished(EffectInstance* part) { return vcall<bool, 8>(part); }
inline void setPartIntensity(EffectInstance* part, float value) { vcall<void, 0x14>(part, value); }
inline void updatePart(EffectInstance* part, float dt, Camera* camera) { vcall<void, 0x28>(part, dt, camera); }
inline void stopPart(EffectInstance* part) { vcall<void, 0x30>(part); }
inline bool startsAnyTime(EffectComponent* component) { return vcall<bool, 8>(component); }
inline EffectInstance* createPart(EffectComponent* component, PointEffect* effect) { return vcall<EffectInstance*, 0x18>(component, effect); }
inline bool isSeenFrom(EffectComponent* component, const Vec3* point, Camera* camera) { return vcall<bool, 0x1C>(component, point, camera); }
inline void* constructSoundPart(void* memory, const void* definition, PointEffect* effect) { return thiscall<void*, 0x873AE0>(memory, definition, effect); }
inline void* constructFlarePart(void* memory, const void* definition, PointEffect* effect) { return thiscall<void*, 0x873010>(memory, definition, effect); }
inline void* constructSplashPart(void* memory, const void* definition, PointEffect* effect) { return thiscall<void*, 0x8739A0>(memory, definition, effect); }

// ---- particles
inline float straightValueAt(const Curve* curve, float share) { return thiscall<float, 0xAFFA70>(curve, share); }
inline float cubicValueAt(const Curve* curve, float share) { return thiscall<float, 0xAFFAE0>(curve, share); }
inline float straightAreaUntil(const Curve* curve, float share) { return thiscall<float, 0xAFFD20>(curve, share); }
inline float cubicAreaUntil(const Curve* curve, float share) { return thiscall<float, 0xAFFCB0>(curve, share); }
inline float nextPictureOf(Emission* emission) { return thiscall<float, 0xB0C8B0>(emission); }
inline ModelEffectOptions* modelOptions() { return cdecl_<ModelEffectOptions*, 0x51F6B0>(); }
inline ParticleModel* newParticleModel(void* file) {
    void* const memory = fastcall<void*, 0xAF6B60>(ptr<void>(sizeof(ParticleModel)), 0);
    return memory ? thiscall<ParticleModel*, 0xAF74A0>(memory, file) : nullptr;
}
inline void updateParticleModel(ParticleModel* model, float dt, uint32_t specialView) { thiscall<void, 0xAF6DD0>(model, dt, specialView); }
inline void setParticleOpacity(ParticleModel* model, const char* name, float value) { thiscall<void, 0xAF6790>(model, name, value); }
inline const void* getParticleBounds(const ModelDefinition* definition, Sphere* scratch) { return thiscall<const void*, 0xAF3F50>(definition, scratch); }
inline Particle* newParticle(ParticleDefinition* definition, ParticleModel* model, float time) { return vcall<Particle*, 8>(definition, model, time); }
inline void chooseEmissionStart(ParticleDefinition* definition, const Particle* particle, Vec3* point, Vec3* speed) { vcall<void, 0xC>(definition, particle, point, speed); }
inline void stepParticles(ParticlePool* pool, float time, bool emits) { thiscall<void, 0xAFD7A0>(pool, time, static_cast<uint32_t>(emits)); }
inline bool stepParticle(Particle* particle, float time, float dt, uint32_t emits) { return thiscall<bool, 0xAFE290>(particle, time, dt, emits); }
inline void addParticle(ParticlePool* pool, const Particle* particle) { thiscall<void, 0xAFD410>(pool, particle); }                         // copies it
inline void destructParticle(Particle* particle) { thiscall<void, 0xAFD9F0>(particle); }
inline int32_t makeChildren(ParticlePool* pool, ParticleModel* model, const ParticleDefinition* kind, Particle* parent, float wanted, float time, float step) { return thiscall<int32_t, 0xAFD440>(pool, model, kind, parent, wanted, time, step); }
inline const Vec3* placeOfModel(const ParticleModel* model, Vec3* scratch) { return thiscall<const Vec3*, 0xAFE030>(model, scratch); }

inline void stepEmitter(Emitter* emitter, float dt) { thiscall<void, 0xAFF640>(emitter, dt); }
inline void stopEmitter(Emitter* emitter) { thiscall<void, 0xAFF570>(emitter); }
inline EmissionContainer* containerOf(Emitter* emitter) { return thiscall<EmissionContainer*, 0xAFF690>(emitter); }                         // made at the first call
inline EmissionContainer* constructContainer(void* memory, ParticleModel* model, Emitter* emitter, uint32_t capacity) { return thiscall<EmissionContainer*, 0xB053D0>(memory, model, emitter, capacity); }
inline void deleteContainer(EmissionContainer* container) { vcall<void, 4>(container, 1); }
inline int32_t stepContainer(EmissionContainer* container, float dt) { return thiscall<int32_t, 0xB05110>(container, dt); }
inline int32_t makeEmissions(EmissionContainer* container, const EmissionDefinition* kind, const Particle* particle, float wanted, float time, float step) { return thiscall<int32_t, 0xB04C80>(container, kind, particle, wanted, time, step); }
inline void findEmissionStart(const Particle* particle, Vec3* point, Vec3* speed, int32_t number, float part) { thiscall<void, 0xAFDAF0>(particle, point, speed, number, part); }
inline void beginEmission(Emission* emission, const EmissionDefinition* kind, float birth, Emitter* emitter, const Vec3* point, const Vec3* speed, const Particle* particle) { thiscall<void, 0xB0CA40>(emission, kind, birth, emitter, point, speed, particle); }
inline void fillEmission(EmissionDefinition* kind, Emission* emission, const Particle* particle) { vcall<void, 0x18>(kind, emission, particle); }
inline uint8_t mayEmissionGo(EmissionDefinition* kind, Emission* emission, uint32_t argument) { return vcall<uint8_t, 0x1C>(kind, emission, argument); }
inline bool endEmission(Emission* emission) { return thiscall<bool, 0xB04F00>(emission, 0); }
inline void moveRow(Ptr32<EmissionRow>* rows, int32_t from, int32_t to) { thiscall<void, 0xB04990>(rows, from, to); }
inline int32_t& spriteCount() { return global<int32_t>(0xF8D388); }

inline CountedLock* lightLock() { return cdecl_<LockOwner*, 0x72B740>()->lock; }
constexpr uint32_t kLightLockSlot = 0x108FF50, kLightLockVtable = 0xCFDEB4;
inline void* constructLightLock(void* memory) { return thiscall<void*, 0x72A4F0>(memory); }
inline CountedLock* newCountedLock() { return cdecl_<CountedLock*, 0xBD1860>(); }
inline void deleteCountedLock(Ptr32<CountedLock>* lock) { thiscall<void, 0x41CC80>(lock); }
inline PointLight* allocateLight() { return static_cast<PointLight*>(thiscall<void*, 0xB7BD30>(ptr<void>(sizeof(PointLight)))); }
inline PointLight* constructLight(PointLight* memory, const NativeString* name) { return thiscall<PointLight*, 0xB7C710>(memory, name); }
inline void switchOffLight(PointLight* light) { thiscall<void, 0xB7C160>(light); }
inline void addLight(PointLight* light, uint32_t root) { thiscall<void, 0xB7B090>(light, root); }
inline void setLightColour(PointLight* light, const Vec4* colour) { thiscall<void, 0x4B62E0>(light, colour); }

struct Scenery { uint8_t unknown00[0x1C]; Ptr32<Camera> camera; };
inline Camera* drawingCamera() { return global<Ptr32<Scenery>>(0xF8C274)->camera; }
inline void computeInverse(Camera* camera) { thiscall<void*, 0xB6FCB0>(camera); }

// ---- ribbons and trace lines
inline RibbonModel* allocateTraceLine() { return static_cast<RibbonModel*>(fastcall<void*, 0xAF3430>(ptr<void>(sizeof(RibbonModel)), 0)); }
inline void constructRibbon(RibbonModel* memory, const NativeString* name) { thiscall<void, 0x858260>(memory, name); }
constexpr uint32_t kTraceLineModelVtable = 0xD0C928, kTraceLineDefinitionVtable = 0xD0D5B0, kTraceLineComponentVtable = 0xD0D590;
inline void startTraceLine(RibbonModel* line, const TraceLineDefinition* definition, uint32_t root) { vcall<void, 0x5C>(line, definition, root); }
inline void addTracePoint(RibbonModel* line, const Vec3* at, float dt) { thiscall<void, 0xAF2630>(line, at, dt); }
inline void stepRibbon(RibbonModel* ribbon, float dt) { thiscall<void, 0xAF1EB0>(ribbon, dt); }
inline TraceLineInstance* createTraceLinePart(const TraceLineDefinition* definition, PointEffect* effect) { return fastcall<TraceLineInstance*, 0x859240>(definition, addressOf(effect)); }

// ---- foam
inline CountedLock* foamLock() { return ptr<CountedLock>(0xF87684); }
inline FoamTrail* newFoamTrail(const WaveField* waves, uint32_t root, const FoamDefinition* definition) {
    void* const memory = thiscall<void*, 0xBAC660>(ptr<void>(sizeof(FoamTrail)));
    return memory ? thiscall<FoamTrail*, 0xBAD6F0>(memory, waves, root, definition->value98, definition->value9C, definition->valueA4) : nullptr;
}
inline void setBones(FoamTrail* trail, float value) { thiscall<void, 0xBA9900>(trail, value); }
inline void setTextureRate(FoamTrail* trail, float value) { thiscall<void, 0xBA9920>(trail, value); }
inline void setAlphaScale(FoamTrail* trail, float value) { thiscall<void, 0xBA9940>(trail, value); }
inline void setAlpha(FoamTrail* trail, float value) { thiscall<void, 0xBA9960>(trail, value); }
inline void setWidthScale(FoamTrail* trail, float value) { thiscall<void, 0xBA99C0>(trail, value); }
inline void setWidthScaler(FoamTrail* trail, float value) { thiscall<void, 0xBA99E0>(trail, value); }
inline void setWidthOffset(FoamTrail* trail, float value) { thiscall<void, 0xBA9A00>(trail, value); }
inline void setBoneLength(FoamTrail* trail, float value) { thiscall<void, 0xBA9A20>(trail, value); }
inline void setHeightScale(FoamTrail* trail, float value) { thiscall<void, 0xBA9A40>(trail, value); }
inline void setLocalSpace(FoamTrail* trail, uint32_t value) { thiscall<void, 0xBA9A60>(trail, value); }
inline void setFadeIn(FoamTrail* trail, float value) { thiscall<void, 0xBA9A70>(trail, value); }
inline void setWidths(FoamTrail* trail, float atStart, float atEnd) { thiscall<void, 0xBA9A90>(trail, atStart, atEnd); }
inline void stepFoam(FoamTrail* trail, const Matrix* world, float time, const Vec3* place, const Vec3* movement, float strength, float value) { thiscall<void, 0xBAABB0>(trail, world, time, place, movement, strength, value); }
inline bool isFoamAlive(FoamTrail* trail) { return thiscall<bool, 0xBAA510>(trail); }
inline float valueAt(SampledCurve* curve, float time) { return vcall<float, 8>(curve, time); }

// ---- splash, drops, storm, definitions
inline WaterRing* addWaterRing(WaveField* waves, const Vec3* at, const float (&values)[3]) { return thiscall<WaterRing*, 0xB9E3F0>(waves, at, values[0], values[1], values[2]); }
inline void removeWaterRing(WaveField* waves, WaterRing* ring) { thiscall<void, 0xB9E4A0>(waves, ring); }
inline bool dropsAreAllowed() { return global<uint8_t>(0xF889FC) != 0; }
inline Node* followedUnit() { return global<Ptr32<Node>>(0xE188DC); }                             // ? the unit the player steers
inline CameraDrops* cameraDrops() { return cdecl_<CameraDrops*, 0xBC2D00>(); }
inline void startDrops(CameraDrops* drops, const DropsDefinition* d, uint32_t count, uint32_t root, Camera* camera) {
    thiscall<void, 0xBC1160>(drops, d->size[0], d->size[1]);
    thiscall<void, 0xBC1180>(drops, d->life[0], d->life[1]);
    thiscall<void, 0xBC11B0>(drops, d->gravity);
    thiscall<void, 0xBC1990>(drops, d->texture);
    thiscall<void, 0xBC11A0>(drops, count);
    thiscall<void, 0xBC11D0>(drops, d->stickyPart);
    thiscall<void, 0xBC11F0>(drops, static_cast<uint32_t>(d->bottomOnly));
    thiscall<void, 0xBC1200>(drops, static_cast<uint32_t>(d->startAboveScreen));
    thiscall<void, 0xBC1210>(drops, static_cast<uint32_t>(d->topOnly));
    thiscall<void, 0xBC1220>(drops, static_cast<uint32_t>(d->ignoreCameraMove));
    thiscall<void, 0xBC1A20>(drops, root, camera);
}
inline void stepDrops(CameraDrops* drops, Camera* camera, const Vec3& unit, float dt) { thiscall<void, 0xBC12F0>(drops, camera, unit.x, unit.y, unit.z, dt); }
struct Atlases;
inline Atlases* textureAtlases() { return global<Ptr32<Atlases>>(0xF8C26C); }
inline void useAtlas(Atlases* atlases, const NativeString* name) { thiscall<void, 0xAF0060>(atlases, name); }
inline void releaseAtlas(Atlases* atlases, const NativeString* name) { thiscall<void, 0xAEFA30>(atlases, name); }
inline void* addStormLight(Node* node, const void* description) { return vcall<void*, 0x10>(static_cast<void*>(global<Ptr32<void>>(0x10909B0)), node, description); }
inline Lightning* constructLightning(Lightning* memory, Node* node) { return thiscall<Lightning*, 0xBC0D40>(memory, node); }
inline void destructLightning(Lightning* lightning) { thiscall<void, 0xBC04C0>(lightning); }

struct LuaObject { uint32_t words[5]; };
inline void readComponent(EffectComponent* component, const LuaObject* table) { thiscall<void, 0x868EC0>(component, table); }
inline const LuaObject* getField(const LuaObject* table, LuaObject* out, const char* name) { return thiscall<const LuaObject*, 0xB67800>(table, out, name); }
inline float toFloat(const LuaObject* value) { return thiscall<float, 0xB66270>(value); }
inline void destruct(LuaObject* value) { thiscall<void, 0xB67700>(value); }
constexpr uint32_t kSlopeRumbleVtable = 0xD0D78C, kFlareDefinitionVtable = 0xD0D614, kParticleFileVtable = 0xD0D418;
inline void destroyStrings(NativeString* first, int32_t count) { stdcall_<void, 0xBF7C6E>(first, static_cast<uint32_t>(sizeof(NativeString)), count, ptr<void>(0x41DD20)); }
inline void clearFlares(void* list) { thiscall<void, 0x86AA10>(list, 0); }
inline uint32_t& definitionsSingleton() { return global<uint32_t>(0xF87664); }
inline uint32_t& particleFilesSingleton() { return global<uint32_t>(0xF87668); }
inline void destroyParticleFileCache(void* cache) { thiscall<void, 0x871480>(cache); }
inline void clearNamedRecords(void* records) { thiscall<void, 0x86E6F0>(records, 0); }
struct NameNode { Ptr32<NameNode> next, previous; };
struct NameList { uint32_t unknown00; Ptr32<NameNode> head; uint32_t count; };                  // std::list of names
struct FileEntry { NativeString name; NameList aliases; uint32_t values[6]; };                  // of the cache of particle files
static_assert(sizeof(FileEntry) == 0x2C);
inline void clearNames(NameList* list) { thiscall<void, 0x4D05E0>(list); }
inline void insertNames(NameList* to, const NameList* from) {
    const NameNode* const end = from->head;
    thiscall<void, 0x4D26A0>(to, to, static_cast<NameNode*>(to->head->next), from, static_cast<NameNode*>(end->next), from, end, end);
}
inline void copyFileEntry(FileEntry* memory, const FileEntry* from) { thiscall<void, 0x86FF50>(memory, from); }
inline void destructFileEntry(FileEntry* entry) { thiscall<void, 0x86FCF0>(entry); }
struct ParticleFile { uint32_t vtable; uint8_t unknown04[0x8C]; };
struct TextReader { uint32_t words[7]; };
inline void constructReader(TextReader* reader) { thiscall<void*, 0xAF5600>(reader); }
inline void openText(TextReader* reader, const char* path) { thiscall<void, 0xAF5850>(reader, path); }
inline void destructReader(TextReader* reader) { thiscall<void, 0xAF5620>(reader); }
inline void constructParticleFile(ParticleFile* memory, const NativeString* path) { thiscall<void, 0xAF45D0>(memory, path); }
inline void readParticleFile(ParticleFile* file, TextReader* reader) { thiscall<void, 0xAF4BA0>(file, reader); }

// ---- sounds. Virtual functions of every kind of sound first
inline void stopSoundSoon(Sound* sound) { vcall<void, 8>(sound, 0); }
inline void stopSoundNow(Sound* sound) { vcall<void, 8>(sound, 1); }
inline uint8_t isSoundCompleted(Sound* sound) { return vcall<uint8_t, 0xC>(sound); }
inline void refreshEnded(Sound* sound) { vcall<void, 0x10>(sound); }
inline bool isAudible(Sound* sound) { return vcall<bool, 0x14>(sound); }
inline void getParameterRange(Sound* sound, ParameterRange* out, const char* name) { vcall<void, 0x28>(sound, out, name); }
inline void setParameter(Sound* sound, uint32_t index, float value) { vcall<void, 0x2C>(sound, index, value); }
inline void setSoundPlace(Sound* sound, const Vec3& at, const Vec3& speed) { vcall<void, 0x34>(sound, at.x, at.y, at.z, speed.x, speed.y, speed.z); }

inline SoundSystem* soundSystem() { return global<Ptr32<SoundSystem>>(0xF8BBD8); }
inline uint32_t& nextSoundNumber() { return global<uint32_t>(0xF8BBD4); }
constexpr uint32_t kSoundVtable = 0xD5ABB8;
inline const SoundOptions* optionsOf(const SoundSample* sample) { return thiscall<const SoundOptions*, 0xA81860>(sample); }
inline uint32_t sampleLength(const SoundSample* sample) { return thiscall<uint32_t, 0xA81870>(sample); }
inline void* fmodSoundOf(const SoundSample* sample) { return thiscall<void*, 0xA818E0>(sample); }
inline const Ptr32<Sound>* makeSound(Ptr32<Sound>* out, const SoundSample* sample, const SoundDefinition* definition) {
    return thiscall<const Ptr32<Sound>*, 0xA7E490>(soundSystem(), out, sample, definition->value30, definition->value34, static_cast<uint32_t>(definition->flag2C));
}
inline void assignSound(Ptr32<Sound>* to, const Ptr32<Sound>* from) { thiscall<void, 0x54D4C0>(to, from); }
inline void logFmodMemory() { thiscall<void, 0xA7A460>(soundSystem(), "Out of sounjd memory:"); }
inline float mixedVolume(const Sound* sound) { return thiscall<float, 0xA7AAA0>(sound); }
inline void stepFade(Sound* sound, float dt) { thiscall<void, 0xA7A2E0>(sound, dt); }
inline void moveTowards(float* value, float target, float step) { thiscall<void, 0x42AC60>(value, target, step); }
inline void openChannel(SoundChannel* sound) { thiscall<void, 0xA7A4C0>(sound); }
inline void stepChannel(SoundChannel* sound, float dt, const void* listener) { thiscall<void, 0xA7AF10>(sound, dt, listener); }
inline void destructSound(Sound* sound) { thiscall<void, 0xA7BD90>(sound); }
inline void destructChannel(SoundChannel* sound) { thiscall<void, 0xA7BF40>(sound); }
inline void destructSource(RetainedSource* source) { thiscall<void, 0x4C7FA0>(source); }
constexpr uint32_t kSoundEventVtable = 0xD5B480;
inline void destructEvent(SoundEvent* event) { thiscall<void, 0xA89C80>(event); }
inline void resizeEventParameters(Array<EventParameter>* parameters, int32_t count) { thiscall<void, 0xA899E0>(parameters, count); }
inline int32_t indexOfListener(const ListenerTable* table, const char* name) { return thiscall<int32_t, 0xA7AE00>(table, name); }
inline void selectListener(ListenerTable* table, const char* name) { thiscall<void, 0xA7AE80>(table, name); }
inline void resizeGroups(Array<uint32_t>* groups, int32_t count) { thiscall<void, 0xA7B3D0>(groups, count); }
inline void resizeClasses(Array<Ptr32<SoundClass>>* classes, int32_t count) { thiscall<void, 0xA7C2C0>(classes, count); }
inline void stepSounds(SoundSystem* system, const void* listener, const Vec3& speed) { thiscall<void, 0xA7E630>(system, listener, speed.x, speed.y, speed.z); }
inline void updateSystem(SoundSystem* system, const Matrix* listener, const Vec3& speed) { vcall<void, 4>(system, listener, speed.x, speed.y, speed.z); }
inline void reserveDsps(Array<uint32_t>* dsps, int32_t wanted) { thiscall<void, 0xA7A8B0>(dsps, wanted); }
inline void clearGroupEffects(Array<uint32_t>* effects) { thiscall<void, 0xA7A930>(effects, 0); }
inline void clearRecords(Array<uint32_t>* records) { thiscall<void, 0x468050>(records, 0); }
inline void reserveParameterRanges(Array<ParameterRange>* ranges, int32_t wanted) { thiscall<void, 0x93F6E0>(ranges, wanted); }
inline void stepBack(Ptr32<SampleTreeNode>* place) { thiscall<void, 0xA81B80>(place); }
inline SoundSample* constructSample(SoundSample* memory, const void* name) { return thiscall<SoundSample*, 0xA84D70>(memory, name); }
constexpr uint32_t kSoundRequestsSlot = 0xF89B34;
inline void* constructSoundRequests(void* memory) { return thiscall<void*, 0x940DD0>(memory); }
inline GameScreens* gameScreens() { return global<Ptr32<GameScreens>>(0xE198C4); }
inline void getListener(GameScreens* screens, Matrix* listener, Vec3* speed) { thiscall<void, 0x68A670>(screens, listener, speed); }
inline int32_t voiceState(const VoiceSlot* slot) { return thiscall<int32_t, 0x7027B0>(slot); }                        // 0 = silent
inline void speak(VoiceManager* voices, uint32_t line) { thiscall<void, 0x5B9300>(voices, line); }
inline void* findMessage(Messages* messages, const void* name) { return thiscall<void*, 0x705E00>(messages, name, 0); }
inline void requestSpeech(VoiceManager* voices, uint32_t line, void* message, float duration) { thiscall<void, 0x5B94D0>(voices, line, message, duration); }
inline float overlayOrder(const void* overlay) { return vcall<float, 0x1C>(overlay); }

// ---- FMOD: its functions stand at the import stubs of the program; names read from the arguments ?
namespace fmod {
enum Result : int32_t { kInvalidHandle = 0xB, kChannelStolen = 0x24, kOutOfMemory = 0x2B };
inline int32_t memoryUse(int32_t* now, int32_t* most) { return stdcall_<int32_t, 0xC2DDEE>(now, most); }
inline int32_t isPlaying(uint32_t channel, uint8_t* playing) { return stdcall_<int32_t, 0xC2DDE8>(channel, playing); }
inline int32_t setSpeakers(uint32_t channel, float front, float others) { return stdcall_<int32_t, 0xC2DDF4>(channel, front, front, front, front, others, others, others, others); }
inline int32_t setLoops(uint32_t channel, int32_t count) { return stdcall_<int32_t, 0xC2DDFA>(channel, count); }
inline int32_t playPaused(uint32_t system, void* sound, uint32_t* channel) { return stdcall_<int32_t, 0xC2DE00>(system, -1, sound, 1, channel); }
inline int32_t setLoopPoints(uint32_t channel, uint32_t from, uint32_t to) { return stdcall_<int32_t, 0xC2DE06>(channel, from, 2, to, 2); }      // in samples
inline int32_t stop(uint32_t channel) { return stdcall_<int32_t, 0xC2DE0C>(channel); }
inline int32_t isVirtual(uint32_t channel, uint8_t* silent) { return stdcall_<int32_t, 0xC2DE12>(channel, silent); }
inline int32_t setPaused(uint32_t channel, uint32_t paused) { return stdcall_<int32_t, 0xC2DE36>(channel, paused); }
inline int32_t setLevel(uint32_t channel, float level) { return stdcall_<int32_t, 0xC2DE3C>(channel, level); }
inline int32_t setVolume(uint32_t channel, float volume) { return stdcall_<int32_t, 0xC2DE42>(channel, volume); }
inline int32_t setFrequency(uint32_t channel, float frequency) { return stdcall_<int32_t, 0xC2DE48>(channel, frequency); }
// events. The groups are an object of FMOD that gets itself as the first stack argument
inline int32_t getEvent(EventGroups* groups, const char* path, uint32_t* event) { return vcall<int32_t, 0x48>(groups, groups, path, 2, event); }
inline int32_t startEvent(uint32_t event) { return stdcall_<int32_t, 0xC2DFA4>(event); }
inline int32_t stopEvent(uint32_t event, uint32_t atOnce) { return stdcall_<int32_t, 0xC2DF86>(event, atOnce); }
inline int32_t eventState(uint32_t event, uint32_t* state) { return stdcall_<int32_t, 0xC2DF9E>(event, state); }
inline int32_t findParameter(uint32_t event, const char* name, uint32_t* parameter) { return stdcall_<int32_t, 0xC2DF92>(event, name, parameter); }
inline int32_t parameterNumber(uint32_t event, int32_t number, uint32_t* parameter) { return stdcall_<int32_t, 0xC2DF74>(event, number, parameter); }
inline int32_t setParameterValue(uint32_t parameter, float value) { return stdcall_<int32_t, 0xC2DFAA>(parameter, value); }
inline int32_t releaseLoop(uint32_t parameter) { return stdcall_<int32_t, 0xC2DF8C>(parameter); }
}  // namespace fmod

// ---- full screen effects
struct RenderTarget;
inline void drawFullscreen(RefCounted* target) { thiscall<void, 0xB4DCC0>(target, 0); }
inline void copyTexture(void* to, const void* from) { thiscall<void, 0xB3CDA0>(to, from); }
inline void setColourSurface(RefCounted* target, int32_t number, void* surface) { thiscall<void, 0xB1FAB0>(target, number, surface); }
inline void* textureIn(const void* holder) { return thiscall<void*, 0xB4CB10>(holder); }
inline void* materialOf(const RefCounted* target) { return thiscall<void*, 0xB4CBA0>(target); }
inline void setTexture(void* material, int32_t number, void* texture) { thiscall<void, 0xB189F0>(material, number, texture); }
inline void writeRectangleCorners(void* vertices, int32_t first, uint32_t count, const void* rectangles) { stdcall_<void, 0xB4D2D0>(vertices, first, count, rectangles); }
inline void* lockVertices(void* buffer, uint32_t count) { return vcall<void*, 0x10>(buffer, count, 0, 0); }
inline void unlockVertices(void* buffer) { vcall<void, 0x14>(buffer); }
constexpr uint32_t kDecalListVtable = 0xCFF230;
inline void reserveDecalLists(void* lists, int32_t wanted) { thiscall<void, 0x73E940>(lists, wanted); }
}  // namespace effect
