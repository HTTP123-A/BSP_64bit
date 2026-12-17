// game_calls.h - every function and variable of the game the effects use, by name. The only place with addresses (and the tables *.inc: what we replace).
// Functions we replaced are called through the game's address too: a switched-off one then still works.
#pragma once
#include "sound_types.h"

namespace effect {
// ---- memory, strings, locks
inline void* allocate(uint32_t bytes) { return cdecl_<void*, ::game::exe::fn::crt::newMemory>(bytes); }                  // operator new
inline void* allocateArray(uint32_t bytes) { return cdecl_<void*, ::game::exe::fn::memory::takeBytes>(bytes); }
inline void freeObject(void* p) { cdecl_<void, ::game::exe::fn::ship::deleteSlot>(p); }
inline void freeArray(void* p) { cdecl_<void, ::game::exe::fn::crt::free>(p); }
template <class T> inline T* allocate() { return static_cast<T*>(allocate(static_cast<uint32_t>(sizeof(T)))); }
inline int32_t interlockedIncrement(int32_t* value) { return icall<int32_t>(global<uint32_t>(::game::exe::var::imports::interlockedIncrement), nullptr, value); }
inline int32_t interlockedDecrement(int32_t* value) { return icall<int32_t>(global<uint32_t>(::game::exe::var::imports::interlockedDecrement), nullptr, value); }
inline void enterSection(CountedLock* lock) { icall<void>(global<uint32_t>(::game::exe::var::imports::enterCriticalSection), nullptr, lock); }
inline void leaveSection(CountedLock* lock) { icall<void>(global<uint32_t>(::game::exe::var::imports::leaveCriticalSection), nullptr, lock); }
inline void destroyRefCountedBase(void* object) { thiscall<void, ::game::exe::fn::counted::end>(object); }
inline int32_t compareNoCase(const char* a, const char* b) { return cdecl_<int32_t, ::game::exe::fn::other::stricmp>(a, b); }
inline void makeLowerCase(NativeString* text) { thiscall<void, ::game::exe::fn::other::BSP_String_LowercaseAscii>(text); }
inline void makeString(NativeString* to, const char* text) { thiscall<void*, ::game::exe::fn::other::BSP_NativeString_Assign>(to, text); }
inline const NativeString* joinStrings(const NativeString* first, NativeString* out, const NativeString* second) { return thiscall<const NativeString*, ::game::exe::fn::other::BSP_NativeString_Concat>(first, out, second); }
struct LifetimeManager { uint8_t unknown00[0x10]; Ptr32<CountedLock> lock; };                     // deletes the singletons at the end of the program
inline LifetimeManager* lifetimeManager() { return cdecl_<LifetimeManager*, ::game::exe::fn::shared::getSingletons>(); }
inline void registerLifetime(LifetimeManager* manager, void* object) { thiscall<void, ::game::exe::fn::scene::endSingleton>(manager, object); }
constexpr uint32_t kSingletonBaseVtable = ::game::exe::vtable::NoTable;

// ---- random numbers: one generator for the whole simulation
inline uint32_t nextRandom() { return thiscall<uint32_t, ::game::exe::fn::random::bits>(nullptr); }
inline float randomUnit() { return thiscall<float, ::game::exe::fn::effects::randomFraction>(nullptr); }                          // 0 .. 1
inline float randomBetween(float low, float high) { return fastcall<float, ::game::exe::fn::random::between>(nullptr, 0, low, high); }

// ---- scene
inline Scene* scene() { return global<Ptr32<Scene>>(::game::exe::var::theGame); }
inline void computeWorld(Node* node) { thiscall<void, ::game::exe::fn::node::refreshWorld>(node); }
inline void unlinkNode(Node* node) { thiscall<void, ::game::exe::fn::effects::endNode>(node); }
inline void propagateRoot(Node* node, uint32_t root) { thiscall<void*, ::game::exe::fn::ship::initModel>(node, root); }
inline const Vec3* localPosition(const Node* node, Vec3* scratch) { return thiscall<const Vec3*, ::game::exe::fn::planes::placeOfPart>(node, scratch); }
inline const Matrix* localMatrix(const Node* node) { return thiscall<const Matrix*, ::game::exe::fn::ship::movePeriscope>(node); }
inline const Matrix* inverseWorld(const Node* node) { return thiscall<const Matrix*, ::game::exe::fn::physics::matrixToPart>(node); }
inline void attachTo(Node* node, Node* parent) { thiscall<void, ::game::exe::fn::node::putBelow>(node, parent); }
inline Node* newNode(const NativeString* name) {
    void* const memory = fastcall<void*, ::game::exe::fn::node::memory>(ptr<void>(0x174), 0);
    return memory ? thiscall<Node*, ::game::exe::fn::node::construct>(memory, name) : nullptr;
}
inline void moveNode(Node* node, const Vec3* place) { vcall<void, 0x30>(node, place); }
inline void placeNode(Node* node, const Matrix* world) { vcall<void, 0x34>(node, world); }
inline void setLocalMatrix(Node* node, const Matrix* local) { vcall<void, 0x38>(node, local); }
inline void* meshOf(const Node* model) { return thiscall<void*, ::game::exe::fn::effects::geometry>(model, 0); }
inline void* elementOf(const void* mesh) { return thiscall<void*, ::game::exe::fn::effects::part>(mesh, 0); }
inline void setModelBounds(Node* model, const void* sphere) { thiscall<void, ::game::exe::fn::render::modelBounds>(model, sphere); }
inline void setMeshBounds(void* mesh, const Sphere* sphere) { thiscall<void, ::game::exe::fn::effects::BSP_NativeParticleGeometry_SetBounds>(mesh, sphere); }
inline void setElementBounds(void* element, const Sphere* sphere) { thiscall<void, ::game::exe::fn::models::BSP_MeshElement_SetBounds>(element, sphere); }
inline const Vec3& wind() { return global<Vec3>(::game::exe::var::effects::wind); }
inline float length(const Vec3& v) { return thiscall<float, ::game::exe::fn::other::BSP_Vector3f_Length>(&v); }
inline Matrix* multiply(const Matrix* left, Matrix* out, const Matrix* right) { return thiscall<Matrix*, ::game::exe::fn::ship::multiplied>(left, out, right); }
inline const Vec3* transformPoint(const Vec3* point, Vec3* out, const Matrix* matrix) { return thiscall<const Vec3*, ::game::exe::fn::ship::showImpact>(point, out, matrix); }
inline const Matrix* lookAt(Matrix* out, const Vec3* eye, const Vec3* target, float upX, float upY, float upZ) { return fastcall<const Matrix*, ::game::exe::fn::cameraInput::lookAt>(out, addressOf(eye), target, upX, upY, upZ); }

// ---- effects
constexpr uint32_t kPointEffectVtable = ::game::exe::var::rdata::pointEffectVtable, kPartVtable = ::game::exe::vtable::EffectsPart, kPartEventVtable = ::game::exe::vtable::PartEvent, kComponentVtable = ::game::exe::vtable::PartKind;
struct PartVtables { uint32_t object, events; };
inline constexpr PartVtables kModelVtables = {::game::exe::vtable::EffectRunningPartsModel, ::game::exe::var::rdata::rdata_D0DE14}, kSoundVtables = {::game::exe::var::rdata::rdata_D0DD78, ::game::exe::var::rdata::rdata_D0DD74}, kSplashVtables = {::game::exe::vtable::EffectsSplash, ::game::exe::var::rdata::rdata_D0DC24}, kDropsVtables = {::game::exe::vtable::EffectsDrops, ::game::exe::var::rdata::rdata_D0DBB4};
inline constexpr PartVtables kStormVtables = {::game::exe::var::rdata::rdata_D0DDD0, ::game::exe::var::rdata::rdata_D0DDCC}, kTraceLineVtables = {::game::exe::var::rdata::rdata_D0C98C, ::game::exe::var::rdata::rdata_D0C988};
inline CountedLock* effectLock() { return cdecl_<LockOwner*, ::game::exe::fn::effects::effectLock>()->lock; }                 // every change of an effect takes it
inline CountedLock* deletionLock() { return cdecl_<LockOwner*, ::game::exe::fn::effects::jobLock>()->lock; }
inline LiveEffects* liveEffects() { return cdecl_<LiveEffects*, ::game::exe::fn::effects::allEffects>(); }
inline int32_t& liveEffectCount() { return global<int32_t>(::game::exe::var::data::data_F87600); }
inline int32_t& madeEffectCount() { return global<int32_t>(::game::exe::var::data::data_F87604); }
inline float& jobStep() { return global<float>(::game::exe::var::data::data_F87608); }                                       // step and camera for the job threads
inline Ptr32<Camera>& jobCamera() { return global<Ptr32<Camera>>(::game::exe::var::data::data_F8760C); }
constexpr uint32_t kLockOwnerSlot = ::game::exe::var::effects::effectLockObject, kLiveEffectsSlot = ::game::exe::var::effects::liveEffectsSlot, kEffectJobSlot = ::game::exe::var::effects::jobObject, kClockSlot = ::game::exe::var::data::data_F8D420, kOptionsSlot = ::game::exe::var::hotScene::effectOptions;
constexpr uint32_t kEffectJobVtable = ::game::exe::var::rdata::effectJobVtable, kEffectJobLifetimeVtable = ::game::exe::var::rdata::rdata_D0D3E4, kClockVtable = ::game::exe::var::rdata::rdata_CE7D38, kClockLifetimeVtable = ::game::exe::var::rdata::rdata_CE7D24, kOptionsVtable = ::game::exe::var::rdata::rdata_CECA14;
inline void* constructLockOwner(void* memory) { return thiscall<void*, ::game::exe::fn::other::BSP_EffectManager_Construct_00866230>(memory); }
inline void* constructLiveEffects(void* memory) { return thiscall<void*, ::game::exe::fn::effects::EffectManager_Construct>(memory); }
inline EffectJob* effectJob() { return cdecl_<EffectJob*, ::game::exe::fn::app::BSP_EffectJob_GetSingleton>(); }
struct JobQueue { uint32_t vtable; };
struct JobQueueOwner { uint32_t unknown00; JobQueue queue; };
inline JobQueue* jobQueue() { return &cdecl_<JobQueueOwner*, ::game::exe::fn::app::BSP_FrameJobPool_GetSingleton>()->queue; }
inline void addJob(JobQueue* queue, EffectJob* job, EffectInstance* instance) { vcall<void, 4>(queue, job, instance); }
inline void waitForJobs(JobQueue* queue) { vcall<void, 8>(queue, 1); }                            // ?
inline bool jobsAreRunning(JobQueue* queue) { return vcall<bool, 0x10>(queue); }

inline PointEffect* constructEffectAt(PointEffect* memory, EffectTemplate* definition, Node* parent, uint32_t root, const Matrix* matrix, uint32_t isRelative, uint32_t startStopped, int32_t value24) {
    return thiscall<PointEffect*, ::game::exe::fn::effects::effectConstruct>(memory, definition, parent, root, matrix, isRelative, startStopped, value24);
}
inline PointEffect* createEffectAt(Ptr32<PointEffect>* out, uint32_t root, EffectTemplate* definition, const Matrix* matrix) { return *fastcall<Ptr32<PointEffect>*, ::game::exe::fn::effect::startAtMatrix>(out, root, definition, matrix, 0, 0); }
inline void destructEffect(PointEffect* effect) { thiscall<void, ::game::exe::fn::other::BSP_PointEffectInstance_Destroy_Provisional>(effect); }
inline void deleteEffectNow(PointEffect* effect) { vcall<void, 4>(effect, 1); }
inline bool isWorthShowingAt(EffectTemplate* definition, const Vec3* point, Camera* camera) { return thiscall<bool, ::game::exe::fn::effects::isNearEnough>(definition, point, camera); }
inline void stopParts(PointEffect* effect) { thiscall<void, ::game::exe::fn::pointEffect::stopAllParts>(effect); }
inline void restartParts(PointEffect* effect) { thiscall<void, ::game::exe::fn::other::BSP_PointEffect_RestartGatedRows>(effect); }
inline void updateParts(PointEffect* effect, float dt, Camera* camera) { thiscall<void, ::game::exe::fn::other::BSP_Effect_UpdateChildren>(effect, dt, camera); }
inline void advanceEffect(PointEffect* effect, float dt, Camera* camera) { thiscall<void, ::game::exe::fn::other::BSP_Effect_AdvanceTransform>(effect, dt, camera); }
inline void startJobs(LiveEffects* all, float dt, Camera* camera) { thiscall<void, ::game::exe::fn::other::BSP_EffectManager_DispatchEntries>(all, dt, camera); }
inline void deleteDeferred(LiveEffects* all) { thiscall<void, ::game::exe::fn::effects::EffectManager_FlushPendingDeletes>(all); }
inline void deferDeletion(LiveEffects* all, PointEffect* effect) { thiscall<void, ::game::exe::fn::other::BSP_LiveEffectManager_EnqueueDeletion>(all, effect); }
inline void addLiveEffect(LiveEffects* all, PointEffect* effect) { thiscall<void, ::game::exe::fn::other::BSP_LiveEffectManager_Insert>(all, effect); }
inline void addJobInstance(LiveEffects* all, EffectInstance* instance) { thiscall<void, ::game::exe::fn::effectManager::registerEvent>(all, instance); }
inline void setEffectWorldMatrix(PointEffect* effect, const Matrix* world) { thiscall<void, ::game::exe::fn::shot::splash>(effect, world); }
inline void setEffectRelativeMatrix(PointEffect* effect, const Matrix* relative) { thiscall<void, ::game::exe::fn::effect::moveEffect>(effect, relative); }
inline bool isEffectFinished(PointEffect* effect) { return thiscall<bool, ::game::exe::fn::other::BSP_PointEffect_IsFinished>(effect); }
inline void getEffectPlace(const PointEffect* effect, Vec3* out) { thiscall<void, ::game::exe::fn::weapons::BSP_BombProjectile_TrailLastPoint>(effect, out); }
inline void dropParent(Ptr32<Node>* parent) { thiscall<void, ::game::exe::fn::effects::PointEffect_ConsumeParentReference>(parent, nullptr); }
inline void appendInstance(InstanceList* list, Ptr32<EffectInstance>* instance) { thiscall<void, ::game::exe::fn::other::BSP_PointEffectReferenceArray_Append>(list, instance); }
inline void eraseInstanceAt(InstanceList* list, Ptr32<Ptr32<EffectInstance>>* cursor) { thiscall<void, ::game::exe::fn::other::BSP_PointEffectReferenceArray_EraseUnordered>(list, cursor); }
inline void eraseEffectAt(Array<Ptr32<PointEffect>>* list, Ptr32<Ptr32<PointEffect>>* cursor) { thiscall<void, ::game::exe::fn::other::BSP_LiveEffectReferenceArray_EraseUnordered>(list, cursor); }
inline void resizeInstanceList(InstanceList* list, int32_t count) { thiscall<void, ::game::exe::fn::other::BSP_PointEffectReferenceArray_Resize_Provisional>(list, count); }
inline void assignInstance(Ptr32<EffectInstance>* to, const Ptr32<EffectInstance>* from) { thiscall<void, ::game::exe::fn::other::BSP_RetainedReference_AssignFromSlot>(to, from); }
constexpr uint32_t kReserveInstances = ::game::exe::fn::other::BSP_PointEffectReferenceArray_Reserve_Provisiona, kReserveSamples = ::game::exe::fn::sound::BSP_EffectSoundSamples_Reserve;                      // the functions a resize calls for more room
inline void clearEffectList(void* list) { thiscall<void, ::game::exe::fn::other::BSP_LiveEffectReferences_Resize>(list, 0); }
inline void clearSampleList(void* list) { thiscall<void, ::game::exe::fn::sound::BSP_EffectSoundSamples_Resize>(list, 0); }
inline DeletionNode* newDeletionNode(DeletionList* list, DeletionNode* next, DeletionNode* previous, const Ptr32<PointEffect>* effect) { return thiscall<DeletionNode*, ::game::exe::fn::effects::EffectDeletionList_CreateNode>(list, next, previous, effect); }
inline void growDeletions(DeletionList* list) { thiscall<void, ::game::exe::fn::other::BSP_EffectDeletionList_GrowCount>(list, 1u); }
inline void clearDeletions(void* list) { thiscall<void, ::game::exe::fn::other::BSP_EffectDeletionList_DestroyStorage>(list); }
inline void tellFrameTime(void* listener, float dt) { vcall<void, 0x18>(listener, dt); }
inline void* deleteClock(void* clock, uint32_t flags) { return thiscall<void*, ::game::exe::fn::effects::BSP_ParticleClock_ScalarDeletingDestructor>(clock, flags); }

// ---- virtual functions of the parts of an effect and of what they are made from
inline bool isPartFinished(EffectInstance* part) { return vcall<bool, 8>(part); }
inline void setPartIntensity(EffectInstance* part, float value) { vcall<void, 0x14>(part, value); }
inline void updatePart(EffectInstance* part, float dt, Camera* camera) { vcall<void, 0x28>(part, dt, camera); }
inline void stopPart(EffectInstance* part) { vcall<void, 0x30>(part); }
inline bool startsAnyTime(EffectComponent* component) { return vcall<bool, 8>(component); }
inline EffectInstance* createPart(EffectComponent* component, PointEffect* effect) { return vcall<EffectInstance*, 0x18>(component, effect); }
inline bool isSeenFrom(EffectComponent* component, const Vec3* point, Camera* camera) { return vcall<bool, 0x1C>(component, point, camera); }
inline void* constructSoundPart(void* memory, const void* definition, PointEffect* effect) { return thiscall<void*, ::game::exe::fn::sound::BSP_EffectSoundInstance_Construct>(memory, definition, effect); }
inline void* constructFlarePart(void* memory, const void* definition, PointEffect* effect) { return thiscall<void*, ::game::exe::fn::other::BSP_EffectFlareInstance_Construct>(memory, definition, effect); }
inline void* constructSplashPart(void* memory, const void* definition, PointEffect* effect) { return thiscall<void*, ::game::exe::fn::ocean::BSP_EffectSplashInstance_Construct>(memory, definition, effect); }

// ---- particles
inline float straightValueAt(const Curve* curve, float share) { return thiscall<float, ::game::exe::fn::script::BSP_ParticleCurve_EvaluateLinear>(curve, share); }
inline float cubicValueAt(const Curve* curve, float share) { return thiscall<float, ::game::exe::fn::script::BSP_ParticleCurve_EvaluateCubic>(curve, share); }
inline float straightAreaUntil(const Curve* curve, float share) { return thiscall<float, ::game::exe::fn::effects::BSP_ParticleParameter_IntegrateLinear>(curve, share); }
inline float cubicAreaUntil(const Curve* curve, float share) { return thiscall<float, ::game::exe::fn::effects::BSP_ParticleParameter_IntegrateHermite>(curve, share); }
inline float nextPictureOf(Emission* emission) { return thiscall<float, ::game::exe::fn::effects::nextPictures>(emission); }
inline ModelEffectOptions* modelOptions() { return cdecl_<ModelEffectOptions*, ::game::exe::fn::effects::modelOptions>(); }
inline ParticleModel* newParticleModel(void* file) {
    void* const memory = fastcall<void*, ::game::exe::fn::models::BSP_ParticleModel_AllocateStorage>(ptr<void>(sizeof(ParticleModel)), 0);
    return memory ? thiscall<ParticleModel*, ::game::exe::fn::effects::NativeParticleModel_Construct>(memory, file) : nullptr;
}
inline void updateParticleModel(ParticleModel* model, float dt, uint32_t specialView) { thiscall<void, ::game::exe::fn::models::BSP_ParticleModel_Update>(model, dt, specialView); }
inline void setParticleOpacity(ParticleModel* model, const char* name, float value) { thiscall<void, ::game::exe::fn::models::BSP_ParticleModel_SetEmitterValue>(model, name, value); }
inline const void* getParticleBounds(const ModelDefinition* definition, Sphere* scratch) { return thiscall<const void*, ::game::exe::fn::effects::BSP_ParticleDefinition_CopyBounds>(definition, scratch); }
inline Particle* newParticle(ParticleDefinition* definition, ParticleModel* model, float time) { return vcall<Particle*, 8>(definition, model, time); }
inline void chooseEmissionStart(ParticleDefinition* definition, const Particle* particle, Vec3* point, Vec3* speed) { vcall<void, 0xC>(definition, particle, point, speed); }
inline void stepParticles(ParticlePool* pool, float time, bool emits) { thiscall<void, ::game::exe::fn::effects::BSP_UpdateNativeParticleRecords>(pool, time, static_cast<uint32_t>(emits)); }
inline bool stepParticle(Particle* particle, float time, float dt, uint32_t emits) { return thiscall<bool, ::game::exe::fn::effects::BSP_UpdateNativeParticleRecord>(particle, time, dt, emits); }
inline void addParticle(ParticlePool* pool, const Particle* particle) { thiscall<void, ::game::exe::fn::effects::BSP_AppendNativeParticleRecord>(pool, particle); }                         // copies it
inline void destructParticle(Particle* particle) { thiscall<void, ::game::exe::fn::scene::ParticleTemporary_Destroy>(particle); }
inline int32_t makeChildren(ParticlePool* pool, ParticleModel* model, const ParticleDefinition* kind, Particle* parent, float wanted, float time, float step) { return thiscall<int32_t, ::game::exe::fn::effects::BSP_NativeParticleRecords_GenerateDescendants>(pool, model, kind, parent, wanted, time, step); }
inline const Vec3* placeOfModel(const ParticleModel* model, Vec3* scratch) { return thiscall<const Vec3*, ::game::exe::fn::models::BSP_CopyNativeParticleModelPosition>(model, scratch); }

inline void stepEmitter(Emitter* emitter, float dt) { thiscall<void, ::game::exe::fn::effects::BSP_NativeParticleEmitter_Update>(emitter, dt); }
inline void stopEmitter(Emitter* emitter) { thiscall<void, ::game::exe::fn::effects::BSP_ParticleEmitter_Stop>(emitter); }
inline EmissionContainer* containerOf(Emitter* emitter) { return thiscall<EmissionContainer*, ::game::exe::fn::effects::BSP_NativeParticleEmitter_AcquireContainer>(emitter); }                         // made at the first call
inline EmissionContainer* constructContainer(void* memory, ParticleModel* model, Emitter* emitter, uint32_t capacity) { return thiscall<EmissionContainer*, ::game::exe::fn::effects::BSP_NativeParticleEmitterContainer_Construct>(memory, model, emitter, capacity); }
inline void deleteContainer(EmissionContainer* container) { vcall<void, 4>(container, 1); }
inline int32_t stepContainer(EmissionContainer* container, float dt) { return thiscall<int32_t, ::game::exe::fn::effects::BSP_NativeParticleEmitterContainer_Update>(container, dt); }
inline int32_t makeEmissions(EmissionContainer* container, const EmissionDefinition* kind, const Particle* particle, float wanted, float time, float step) { return thiscall<int32_t, ::game::exe::fn::script::BSP_NativeParticleEmission_Spawn>(container, kind, particle, wanted, time, step); }
inline void findEmissionStart(const Particle* particle, Vec3* point, Vec3* speed, int32_t number, float part) { thiscall<void, ::game::exe::fn::effects::BSP_NativeParticleRecord_GenerateSpawnVectors>(particle, point, speed, number, part); }
inline void beginEmission(Emission* emission, const EmissionDefinition* kind, float birth, Emitter* emitter, const Vec3* point, const Vec3* speed, const Particle* particle) { thiscall<void, ::game::exe::fn::script::BSP_NativeParticleEmission_InitializeState>(emission, kind, birth, emitter, point, speed, particle); }
inline void fillEmission(EmissionDefinition* kind, Emission* emission, const Particle* particle) { vcall<void, 0x18>(kind, emission, particle); }
inline uint8_t mayEmissionGo(EmissionDefinition* kind, Emission* emission, uint32_t argument) { return vcall<uint8_t, 0x1C>(kind, emission, argument); }
inline bool endEmission(Emission* emission) { return thiscall<bool, ::game::exe::fn::effects::endParticle>(emission, 0); }
inline void moveRow(Ptr32<EmissionRow>* rows, int32_t from, int32_t to) { thiscall<void, ::game::exe::fn::effects::BSP_NativeParticleEmitterRows_Rotate>(rows, from, to); }
inline int32_t& spriteCount() { return global<int32_t>(::game::exe::var::effects::livingSprites); }

inline CountedLock* lightLock() { return cdecl_<LockOwner*, ::game::exe::fn::effect::lockOwner>()->lock; }
constexpr uint32_t kLightLockSlot = ::game::exe::var::data::lightLockSlot, kLightLockVtable = ::game::exe::var::rdata::rdata_CFDEB4;
inline void* constructLightLock(void* memory) { return thiscall<void*, ::game::exe::fn::effects::BSP_NativeParticlePopulationLock_Construct>(memory); }
inline CountedLock* newCountedLock() { return cdecl_<CountedLock*, ::game::exe::fn::effects::newLock>(); }
inline void deleteCountedLock(Ptr32<CountedLock>* lock) { thiscall<void, ::game::exe::fn::effects::endLock>(lock); }
inline PointLight* allocateLight() { return static_cast<PointLight*>(thiscall<void*, ::game::exe::fn::effects::newLight>(ptr<void>(sizeof(PointLight)))); }
inline PointLight* constructLight(PointLight* memory, const NativeString* name) { return thiscall<PointLight*, ::game::exe::fn::effects::lightConstruct>(memory, name); }
inline void switchOffLight(PointLight* light) { thiscall<void, ::game::exe::fn::effects::switchOffLight>(light); }
inline void addLight(PointLight* light, uint32_t root) { thiscall<void, ::game::exe::fn::effects::addLight>(light, root); }
inline void setLightColour(PointLight* light, const Vec4* colour) { thiscall<void, ::game::exe::fn::effects::lightColour>(light, colour); }

struct Scenery { uint8_t unknown00[0x1C]; Ptr32<Camera> camera; };
inline Camera* drawingCamera() { return global<Ptr32<Scenery>>(::game::exe::var::effects::particleWorld)->camera; }
inline void computeInverse(Camera* camera) { thiscall<void*, ::game::exe::fn::cameraInput::viewOfCamera>(camera); }

// ---- ribbons and trace lines
inline RibbonModel* allocateTraceLine() { return static_cast<RibbonModel*>(fastcall<void*, ::game::exe::fn::effects::newTrace>(ptr<void>(sizeof(RibbonModel)), 0)); }
inline void constructRibbon(RibbonModel* memory, const NativeString* name) { thiscall<void, ::game::exe::fn::effects::traceConstruct>(memory, name); }
constexpr uint32_t kTraceLineModelVtable = ::game::exe::vtable::EffectsTrace, kTraceLineDefinitionVtable = ::game::exe::var::rdata::rdata_D0D5B0, kTraceLineComponentVtable = ::game::exe::var::rdata::rdata_D0D590;
inline void startTraceLine(RibbonModel* line, const TraceLineDefinition* definition, uint32_t root) { vcall<void, 0x5C>(line, definition, root); }
inline void addTracePoint(RibbonModel* line, const Vec3* at, float dt) { thiscall<void, ::game::exe::fn::effects::setTracePoint>(line, at, dt); }
inline void stepRibbon(RibbonModel* ribbon, float dt) { thiscall<void, ::game::exe::fn::models::BSP_NativeParticleSubmodel_Update>(ribbon, dt); }
inline TraceLineInstance* createTraceLinePart(const TraceLineDefinition* definition, PointEffect* effect) { return fastcall<TraceLineInstance*, ::game::exe::fn::other::BSP_EffectTraceLine_CreateInstance>(definition, addressOf(effect)); }

// ---- foam
inline CountedLock* foamLock() { return ptr<CountedLock>(::game::exe::var::data::data_F87684); }
inline FoamTrail* newFoamTrail(const WaveField* waves, uint32_t root, const FoamDefinition* definition) {
    void* const memory = thiscall<void*, ::game::exe::fn::effects::BSP_NativeTracerPool_AllocateStaticRawSlot>(ptr<void>(sizeof(FoamTrail)));
    return memory ? thiscall<FoamTrail*, ::game::exe::fn::effects::BSP_NativeTracer_Construct>(memory, waves, root, definition->value98, definition->value9C, definition->valueA4) : nullptr;
}
inline void setBones(FoamTrail* trail, float value) { thiscall<void, ::game::exe::fn::effects::BSP_RegisteredType4Tracer_SetReciprocal>(trail, value); }
inline void setTextureRate(FoamTrail* trail, float value) { thiscall<void, ::game::exe::fn::render::BSP_RegisteredType4Tracer_SetTextureRate>(trail, value); }
inline void setAlphaScale(FoamTrail* trail, float value) { thiscall<void, ::game::exe::fn::effects::BSP_RegisteredType4Tracer_SetAlphaScale>(trail, value); }
inline void setAlpha(FoamTrail* trail, float value) { thiscall<void, ::game::exe::fn::fx::trailSetAlpha>(trail, value); }
inline void setWidthScale(FoamTrail* trail, float value) { thiscall<void, ::game::exe::fn::effects::BSP_RegisteredType4Tracer_SetWidthScale>(trail, value); }
inline void setWidthScaler(FoamTrail* trail, float value) { thiscall<void, ::game::exe::fn::effects::BSP_RegisteredType4Tracer_SetWidthScaler>(trail, value); }
inline void setWidthOffset(FoamTrail* trail, float value) { thiscall<void, ::game::exe::fn::effects::BSP_RegisteredType4Tracer_SetWidthOffset>(trail, value); }
inline void setBoneLength(FoamTrail* trail, float value) { thiscall<void, ::game::exe::fn::models::BSP_RegisteredType4Tracer_SetBoneLength>(trail, value); }
inline void setHeightScale(FoamTrail* trail, float value) { thiscall<void, ::game::exe::fn::effects::BSP_RegisteredType4Tracer_SetHeightScale>(trail, value); }
inline void setLocalSpace(FoamTrail* trail, uint32_t value) { thiscall<void, ::game::exe::fn::effects::BSP_RegisteredType4Tracer_SetLocalSpace>(trail, value); }
inline void setFadeIn(FoamTrail* trail, float value) { thiscall<void, ::game::exe::fn::effects::BSP_RegisteredType4Tracer_SetFadeIn>(trail, value); }
inline void setWidths(FoamTrail* trail, float atStart, float atEnd) { thiscall<void, ::game::exe::fn::effects::BSP_RegisteredType4Tracer_SetWidthEndpoints>(trail, atStart, atEnd); }
inline void stepFoam(FoamTrail* trail, const Matrix* world, float time, const Vec3* place, const Vec3* movement, float strength, float value) { thiscall<void, ::game::exe::fn::models::BSP_SkinedWaterTracer_Update>(trail, world, time, place, movement, strength, value); }
inline bool isFoamAlive(FoamTrail* trail) { return thiscall<bool, ::game::exe::fn::models::BSP_SkinedWaterTracer_IsComplete>(trail); }
inline float valueAt(SampledCurve* curve, float time) { return vcall<float, 8>(curve, time); }

// ---- splash, drops, storm, definitions
inline WaterRing* addWaterRing(WaveField* waves, const Vec3* at, const float (&values)[3]) { return thiscall<WaterRing*, ::game::exe::fn::ocean::BSP_OceanWaveField_AddWaterRing>(waves, at, values[0], values[1], values[2]); }
inline void removeWaterRing(WaveField* waves, WaterRing* ring) { thiscall<void, ::game::exe::fn::effects::removeRing>(waves, ring); }
inline bool dropsAreAllowed() { return global<uint8_t>(::game::exe::var::effects::dropsAreOn) != 0; }
inline Node* followedUnit() { return global<Ptr32<Node>>(::game::exe::var::shipUnit::controlledUnit); }                             // ? the unit the player steers
inline CameraDrops* cameraDrops() { return cdecl_<CameraDrops*, ::game::exe::fn::effects::Waterdrops_Create>(); }
inline void startDrops(CameraDrops* drops, const DropsDefinition* d, uint32_t count, uint32_t root, Camera* camera) {
    thiscall<void, ::game::exe::fn::ocean::BSP_Waterdrops_SetSizeRange>(drops, d->size[0], d->size[1]);
    thiscall<void, ::game::exe::fn::ocean::BSP_Waterdrops_SetLifeRange>(drops, d->life[0], d->life[1]);
    thiscall<void, ::game::exe::fn::ocean::BSP_Waterdrops_SetGravity>(drops, d->gravity);
    thiscall<void, ::game::exe::fn::render::BSP_Waterdrops_SetTexture>(drops, d->texture);
    thiscall<void, ::game::exe::fn::scene::Waterdrops_SetCount>(drops, count);
    thiscall<void, ::game::exe::fn::ocean::BSP_Waterdrops_SetStickyPercent>(drops, d->stickyPart);
    thiscall<void, ::game::exe::fn::ocean::BSP_Waterdrops_SetApplyAtBottomOnly>(drops, static_cast<uint32_t>(d->bottomOnly));
    thiscall<void, ::game::exe::fn::ocean::BSP_Waterdrops_SetStartTopOffScreen>(drops, static_cast<uint32_t>(d->startAboveScreen));
    thiscall<void, ::game::exe::fn::ocean::BSP_Waterdrops_SetApplyAtTopOnly>(drops, static_cast<uint32_t>(d->topOnly));
    thiscall<void, ::game::exe::fn::camera::BSP_Waterdrops_SetNoCameraMove>(drops, static_cast<uint32_t>(d->ignoreCameraMove));
    thiscall<void, ::game::exe::fn::ocean::BSP_Waterdrops_Spawn>(drops, root, camera);
}
inline void stepDrops(CameraDrops* drops, Camera* camera, const Vec3& unit, float dt) { thiscall<void, ::game::exe::fn::ocean::BSP_Waterdrops_Update>(drops, camera, unit.x, unit.y, unit.z, dt); }
struct Atlases;
inline Atlases* textureAtlases() { return global<Ptr32<Atlases>>(::game::exe::var::effects::atlas); }
inline void useAtlas(Atlases* atlases, const NativeString* name) { thiscall<void, ::game::exe::fn::scene::loadAtlas>(atlases, name); }
inline void releaseAtlas(Atlases* atlases, const NativeString* name) { thiscall<void, ::game::exe::fn::scene::unloadAtlas>(atlases, name); }
inline void* addStormLight(Node* node, const void* description) { return vcall<void*, 0x10>(static_cast<void*>(global<Ptr32<void>>(::game::exe::var::effects::puffFactory)), node, description); }
inline Lightning* constructLightning(Lightning* memory, Node* node) { return thiscall<Lightning*, ::game::exe::fn::effects::LightningStorm_Construct>(memory, node); }
inline void destructLightning(Lightning* lightning) { thiscall<void, ::game::exe::fn::render::BSP_LightningStorm_Destroy>(lightning); }

struct LuaObject { uint32_t words[5]; };
inline void readComponent(EffectComponent* component, const LuaObject* table) { thiscall<void, ::game::exe::fn::script::BSP_EffectRumble_ReadLuaBase>(component, table); }
inline const LuaObject* getField(const LuaObject* table, LuaObject* out, const char* name) { return thiscall<const LuaObject*, ::game::exe::fn::lua::byName>(table, out, name); }
inline float toFloat(const LuaObject* value) { return thiscall<float, ::game::exe::fn::scriptArgs::toNumber>(value); }
inline void destruct(LuaObject* value) { thiscall<void, ::game::exe::fn::lua::end>(value); }
constexpr uint32_t kSlopeRumbleVtable = ::game::exe::var::rdata::slopeRumbleVtable, kFlareDefinitionVtable = ::game::exe::vtable::FlareKind, kParticleFileVtable = ::game::exe::vtable::LoadedSystem;
inline void destroyStrings(NativeString* first, int32_t count) { stdcall_<void, ::game::exe::fn::other::fn_BF7C6E>(first, static_cast<uint32_t>(sizeof(NativeString)), count, ptr<void>(::game::exe::fn::other::BSP_NativeString_DestroyStorage)); }
inline void clearFlares(void* list) { thiscall<void, ::game::exe::fn::other::BSP_NativeDwordVector_ResizeZeroFill_0086AA10>(list, 0); }
inline uint32_t& definitionsSingleton() { return global<uint32_t>(::game::exe::var::effects::theKinds); }
inline uint32_t& particleFilesSingleton() { return global<uint32_t>(::game::exe::var::effects::particleFilesObject); }
inline void destroyParticleFileCache(void* cache) { thiscall<void, ::game::exe::fn::files::BSP_ParticleResourceCache_Destroy>(cache); }
inline void clearNamedRecords(void* records) { thiscall<void, ::game::exe::fn::other::BSP_EffectNamedRecord14Array_Resize>(records, 0); }
struct NameNode { Ptr32<NameNode> next, previous; };
struct NameList { uint32_t unknown00; Ptr32<NameNode> head; uint32_t count; };                  // std::list of names
struct FileEntry { NativeString name; NameList aliases; uint32_t values[6]; };                  // of the cache of particle files
static_assert(sizeof(FileEntry) == 0x2C);
inline void clearNames(NameList* list) { thiscall<void, ::game::exe::fn::other::BSP_PooledStringList_ClearStorage>(list); }
inline void insertNames(NameList* to, const NameList* from) {
    const NameNode* const end = from->head;
    thiscall<void, ::game::exe::fn::render::BSP_RenderAliasList_InsertRange>(to, to, static_cast<NameNode*>(to->head->next), from, static_cast<NameNode*>(end->next), from, end, end);
}
inline void copyFileEntry(FileEntry* memory, const FileEntry* from) { thiscall<void, ::game::exe::fn::files::BSP_ParticleResourceRecord_CopyConstruct>(memory, from); }
inline void destructFileEntry(FileEntry* entry) { thiscall<void, ::game::exe::fn::files::BSP_ParticleResourceRecord_Destroy>(entry); }
struct ParticleFile { uint32_t vtable; uint8_t unknown04[0x8C]; };
struct TextReader { uint32_t words[7]; };
inline void constructReader(TextReader* reader) { thiscall<void*, ::game::exe::fn::scene::beginFile>(reader); }
inline void openText(TextReader* reader, const char* path) { thiscall<void, ::game::exe::fn::scene::readFile>(reader, path); }
inline void destructReader(TextReader* reader) { thiscall<void, ::game::exe::fn::scene::endFile>(reader); }
inline void constructParticleFile(ParticleFile* memory, const NativeString* path) { thiscall<void, ::game::exe::fn::files::ParticleResource_Construct_00AF45D0>(memory, path); }
inline void readParticleFile(ParticleFile* file, TextReader* reader) { thiscall<void, ::game::exe::fn::files::BSP_ParticleResource_Parse>(file, reader); }

// ---- sounds. Virtual functions of every kind of sound first
inline void stopSoundSoon(Sound* sound) { vcall<void, 8>(sound, 0); }
inline void stopSoundNow(Sound* sound) { vcall<void, 8>(sound, 1); }
inline uint8_t isSoundCompleted(Sound* sound) { return vcall<uint8_t, 0xC>(sound); }
inline void refreshEnded(Sound* sound) { vcall<void, 0x10>(sound); }
inline bool isAudible(Sound* sound) { return vcall<bool, 0x14>(sound); }
inline void getParameterRange(Sound* sound, ParameterRange* out, const char* name) { vcall<void, 0x28>(sound, out, name); }
inline void setParameter(Sound* sound, uint32_t index, float value) { vcall<void, 0x2C>(sound, index, value); }
inline void setSoundPlace(Sound* sound, const Vec3& at, const Vec3& speed) { vcall<void, 0x34>(sound, at.x, at.y, at.z, speed.x, speed.y, speed.z); }

inline SoundSystem* soundSystem() { return global<Ptr32<SoundSystem>>(::game::exe::var::mission::sounds); }
inline uint32_t& nextSoundNumber() { return global<uint32_t>(::game::exe::var::data::data_F8BBD4); }
constexpr uint32_t kSoundVtable = ::game::exe::var::rdata::soundVtable;
inline const SoundOptions* optionsOf(const SoundSample* sample) { return thiscall<const SoundOptions*, ::game::exe::fn::sound::BSP_SoundSample_GetOptions>(sample); }
inline uint32_t sampleLength(const SoundSample* sample) { return thiscall<uint32_t, ::game::exe::fn::sound::BSP_SoundSample_GetPcmLength>(sample); }
inline void* fmodSoundOf(const SoundSample* sample) { return thiscall<void*, ::game::exe::fn::sound::SoundSample_GetFmodSound>(sample); }
inline const Ptr32<Sound>* makeSound(Ptr32<Sound>* out, const SoundSample* sample, const SoundDefinition* definition) {
    return thiscall<const Ptr32<Sound>*, ::game::exe::fn::sound::BSP_SoundManager_CreateTrackedSound>(soundSystem(), out, sample, definition->value30, definition->value34, static_cast<uint32_t>(definition->flag2C));
}
inline void assignSound(Ptr32<Sound>* to, const Ptr32<Sound>* from) { thiscall<void, ::game::exe::fn::sound::BSP_VoiceSoundReference_Assign>(to, from); }
inline void logFmodMemory() { thiscall<void, ::game::exe::fn::sound::BSP_SoundSystem_SampleFmodMemoryStats>(soundSystem(), "Out of sounjd memory:"); }
inline float mixedVolume(const Sound* sound) { return thiscall<float, ::game::exe::fn::sound::BSP_SoundInstance_GetMixedVolume>(sound); }
inline void stepFade(Sound* sound, float dt) { thiscall<void, ::game::exe::fn::sound::BSP_SoundInstance_AdvanceFade>(sound, dt); }
inline void moveTowards(float* value, float target, float step) { thiscall<void, ::game::exe::fn::math::stepTowards>(value, target, step); }
inline void openChannel(SoundChannel* sound) { thiscall<void, ::game::exe::fn::sound::BSP_SoundChannel_CreatePaused>(sound); }
inline void stepChannel(SoundChannel* sound, float dt, const void* listener) { thiscall<void, ::game::exe::fn::sound::SoundChannel_Update>(sound, dt, listener); }
inline void destructSound(Sound* sound) { thiscall<void, ::game::exe::fn::sound::BSP_SoundInstance_Destruct>(sound); }
inline void destructChannel(SoundChannel* sound) { thiscall<void, ::game::exe::fn::sound::BSP_SoundChannel_Destruct>(sound); }
inline void destructSource(RetainedSource* source) { thiscall<void, ::game::exe::fn::sound::BSP_SoundRetainedSourceRecord_Destruct>(source); }
constexpr uint32_t kSoundEventVtable = ::game::exe::var::rdata::soundEventVtable;
inline void destructEvent(SoundEvent* event) { thiscall<void, ::game::exe::fn::sound::BSP_SoundEvent_Destruct>(event); }
inline void resizeEventParameters(Array<EventParameter>* parameters, int32_t count) { thiscall<void, ::game::exe::fn::sound::SoundEventParameters_Resize>(parameters, count); }
inline int32_t indexOfListener(const ListenerTable* table, const char* name) { return thiscall<int32_t, ::game::exe::fn::sound::BSP_SoundListenerTable_FindIndexOrZero>(table, name); }
inline void selectListener(ListenerTable* table, const char* name) { thiscall<void, ::game::exe::fn::sound::BSP_SoundListenerTable_SelectByName>(table, name); }
inline void resizeGroups(Array<uint32_t>* groups, int32_t count) { thiscall<void, ::game::exe::fn::sound::BSP_SoundSamplePointers_Resize>(groups, count); }
inline void resizeClasses(Array<Ptr32<SoundClass>>* classes, int32_t count) { thiscall<void, ::game::exe::fn::sound::BSP_SoundClassTable_Resize>(classes, count); }
inline void stepSounds(SoundSystem* system, const void* listener, const Vec3& speed) { thiscall<void, ::game::exe::fn::sound::BSP_SoundSystem_UpdateBase>(system, listener, speed.x, speed.y, speed.z); }
inline void updateSystem(SoundSystem* system, const Matrix* listener, const Vec3& speed) { vcall<void, 4>(system, listener, speed.x, speed.y, speed.z); }
inline void reserveDsps(Array<uint32_t>* dsps, int32_t wanted) { thiscall<void, ::game::exe::fn::sound::BSP_SoundSystemDspPointers_Reserve>(dsps, wanted); }
inline void clearGroupEffects(Array<uint32_t>* effects) { thiscall<void, ::game::exe::fn::sound::BSP_SoundGroupEffectPointers_Resize>(effects, 0); }
inline void clearRecords(Array<uint32_t>* records) { thiscall<void, ::game::exe::fn::other::BSP_PodPointerArray_Resize>(records, 0); }
inline void reserveParameterRanges(Array<ParameterRange>* ranges, int32_t wanted) { thiscall<void, ::game::exe::fn::sound::BSP_SoundSampleParameters_Reserve>(ranges, wanted); }
inline void stepBack(Ptr32<SampleTreeNode>* place) { thiscall<void, ::game::exe::fn::sound::STL_SoundSampleTree_DecrementCheckedIterator>(place); }
inline SoundSample* constructSample(SoundSample* memory, const void* name) { return thiscall<SoundSample*, ::game::exe::fn::sound::BSP_SoundSample_Construct>(memory, name); }
constexpr uint32_t kSoundRequestsSlot = ::game::exe::var::data::soundRequestsSlot;
inline void* constructSoundRequests(void* memory) { return thiscall<void*, ::game::exe::fn::hud::BSP_GuiSoundSet_Construct>(memory); }
inline GameScreens* gameScreens() { return global<Ptr32<GameScreens>>(::game::exe::var::view); }
inline void getListener(GameScreens* screens, Matrix* listener, Vec3* speed) { thiscall<void, ::game::exe::fn::gameInterface::getSoundListener>(screens, listener, speed); }
inline int32_t voiceState(const VoiceSlot* slot) { return thiscall<int32_t, ::game::exe::fn::voice::state>(slot); }                        // 0 = silent
inline void speak(VoiceManager* voices, uint32_t line) { thiscall<void, ::game::exe::fn::sound::BSP_VoiceManager_StartScheduledRecord>(voices, line); }
inline void* findMessage(Messages* messages, const void* name) { return thiscall<void*, ::game::exe::fn::mission::findVoice>(messages, name, 0); }
inline void requestSpeech(VoiceManager* voices, uint32_t line, void* message, float duration) { thiscall<void, ::game::exe::fn::sound::VoicePanel_BeginRecord>(voices, line, message, duration); }
inline float overlayOrder(const void* overlay) { return vcall<float, 0x1C>(overlay); }

// ---- FMOD: its functions stand at the import stubs of the program; names read from the arguments ?
namespace fmod {
enum Result : int32_t { kInvalidHandle = 0xB, kChannelStolen = 0x24, kOutOfMemory = 0x2B };
inline int32_t memoryUse(int32_t* now, int32_t* most) { return stdcall_<int32_t, ::game::exe::fn::other::fn_C2DDEE>(now, most); }
inline int32_t isPlaying(uint32_t channel, uint8_t* playing) { return stdcall_<int32_t, ::game::exe::fn::other::fn_C2DDE8>(channel, playing); }
inline int32_t setSpeakers(uint32_t channel, float front, float others) { return stdcall_<int32_t, ::game::exe::fn::other::fn_C2DDF4>(channel, front, front, front, front, others, others, others, others); }
inline int32_t setLoops(uint32_t channel, int32_t count) { return stdcall_<int32_t, ::game::exe::fn::other::fn_C2DDFA>(channel, count); }
inline int32_t playPaused(uint32_t system, void* sound, uint32_t* channel) { return stdcall_<int32_t, ::game::exe::fn::other::fn_C2DE00>(system, -1, sound, 1, channel); }
inline int32_t setLoopPoints(uint32_t channel, uint32_t from, uint32_t to) { return stdcall_<int32_t, ::game::exe::fn::other::fn_C2DE06>(channel, from, 2, to, 2); }      // in samples
inline int32_t stop(uint32_t channel) { return stdcall_<int32_t, ::game::exe::fn::other::fn_C2DE0C>(channel); }
inline int32_t isVirtual(uint32_t channel, uint8_t* silent) { return stdcall_<int32_t, ::game::exe::fn::other::fn_C2DE12>(channel, silent); }
inline int32_t setPaused(uint32_t channel, uint32_t paused) { return stdcall_<int32_t, ::game::exe::fn::other::fn_C2DE36>(channel, paused); }
inline int32_t setLevel(uint32_t channel, float level) { return stdcall_<int32_t, ::game::exe::fn::other::fn_C2DE3C>(channel, level); }
inline int32_t setVolume(uint32_t channel, float volume) { return stdcall_<int32_t, ::game::exe::fn::other::fn_C2DE42>(channel, volume); }
inline int32_t setFrequency(uint32_t channel, float frequency) { return stdcall_<int32_t, ::game::exe::fn::other::fn_C2DE48>(channel, frequency); }
// events. The groups are an object of FMOD that gets itself as the first stack argument
inline int32_t getEvent(EventGroups* groups, const char* path, uint32_t* event) { return vcall<int32_t, 0x48>(groups, groups, path, 2, event); }
inline int32_t startEvent(uint32_t event) { return stdcall_<int32_t, ::game::exe::fn::other::fn_C2DFA4>(event); }
inline int32_t stopEvent(uint32_t event, uint32_t atOnce) { return stdcall_<int32_t, ::game::exe::fn::other::fn_C2DF86>(event, atOnce); }
inline int32_t eventState(uint32_t event, uint32_t* state) { return stdcall_<int32_t, ::game::exe::fn::other::fn_C2DF9E>(event, state); }
inline int32_t findParameter(uint32_t event, const char* name, uint32_t* parameter) { return stdcall_<int32_t, ::game::exe::fn::other::fn_C2DF92>(event, name, parameter); }
inline int32_t parameterNumber(uint32_t event, int32_t number, uint32_t* parameter) { return stdcall_<int32_t, ::game::exe::fn::other::fn_C2DF74>(event, number, parameter); }
inline int32_t setParameterValue(uint32_t parameter, float value) { return stdcall_<int32_t, ::game::exe::fn::other::fn_C2DFAA>(parameter, value); }
inline int32_t releaseLoop(uint32_t parameter) { return stdcall_<int32_t, ::game::exe::fn::other::fn_C2DF8C>(parameter); }
}  // namespace fmod

// ---- full screen effects
struct RenderTarget;
inline void drawFullscreen(RefCounted* target) { thiscall<void, ::game::exe::fn::postEffect::drawFullscreenPrimitive>(target, 0); }
inline void copyTexture(void* to, const void* from) { thiscall<void, ::game::exe::fn::d3D9Surface::stretchFrom>(to, from); }
inline void setColourSurface(RefCounted* target, int32_t number, void* surface) { thiscall<void, ::game::exe::fn::render::colourTarget>(target, number, surface); }
inline void* textureIn(const void* holder) { return thiscall<void*, ::game::exe::fn::render::BSP_ShadowTextureHolder_GetTexture>(holder); }
inline void* materialOf(const RefCounted* target) { return thiscall<void*, ::game::exe::fn::render::BSP_RenderChild_GetMaterial14>(target); }
inline void setTexture(void* material, int32_t number, void* texture) { thiscall<void, ::game::exe::fn::material::setTextureSlot>(material, number, texture); }
inline void writeRectangleCorners(void* vertices, int32_t first, uint32_t count, const void* rectangles) { stdcall_<void, ::game::exe::fn::other::BSP_PostEffectGeometry_WriteVertices>(vertices, first, count, rectangles); }
inline void* lockVertices(void* buffer, uint32_t count) { return vcall<void*, 0x10>(buffer, count, 0, 0); }
inline void unlockVertices(void* buffer) { vcall<void, 0x14>(buffer); }
constexpr uint32_t kDecalListVtable = ::game::exe::var::rdata::decalListVtable;
inline void reserveDecalLists(void* lists, int32_t wanted) { thiscall<void, ::game::exe::fn::other::BSP_NativeDwordVector_Reserve_0073e940>(lists, wanted); }
}  // namespace effect
