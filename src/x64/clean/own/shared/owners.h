// The caller chooses the original slot type. Returning a reference keeps writes and late reads intact.
#pragma once
#include "../exe/addresses.h"

namespace owners {
// Place() supplies a template address. Place<T>() exposes the same slot for mutation.
namespace slots = ::game::exe::var;

template<class T> inline T& slot(std::uint32_t address) {
    return *reinterpret_cast<T*>(static_cast<std::uintptr_t>(address));
}

// Current game session (theGame).
inline constexpr std::uint32_t gamePlace() { return slots::theGame; }
template<class T> inline T& game() { return slot<T>(gamePlace()); }

// Rendering device (mission::renderer).
template<class T> inline T& renderer() { return slot<T>(slots::mission::renderer); }

// In-game interface (view).
inline constexpr std::uint32_t viewPlace() { return slots::view; }
template<class T> inline T& view() { return slot<T>(viewPlace()); }

// Mission events (missionEvents).
template<class T> inline T& missionEvents() { return slot<T>(slots::missionEvents); }

// File system (mission::fileSystem).
inline constexpr std::uint32_t fileSystemPlace() { return slots::mission::fileSystem; }
template<class T> inline T& fileSystem() { return slot<T>(fileSystemPlace()); }

// Render service (ship::updateSubmarine).
inline constexpr std::uint32_t renderServicePlace() { return slots::ship::updateSubmarine; }
template<class T> inline T& renderService() { return slot<T>(renderServicePlace()); }

// Local player selection (playerObject).
inline constexpr std::uint32_t playerObjectPlace() { return slots::playerObject; }
template<class T> inline T& playerObject() { return slot<T>(playerObjectPlace()); }
template<class T> inline T& playerObjectPlace() { return playerObject<T>(); }

// Powerup manager (modifiers).
template<class T> inline T& modifiers() { return slot<T>(slots::modifiers); }
template<class T> inline T& modifiersPlace() { return modifiers<T>(); }

// Application (application).
inline constexpr std::uint32_t applicationPlace() { return slots::application; }
template<class T> inline T& application() { return slot<T>(applicationPlace()); }

// Render entries (render::entries).
inline constexpr std::uint32_t renderEntriesPlace() { return slots::render::entries; }
template<class T> inline T& renderEntries() { return slot<T>(renderEntriesPlace()); }

// Translator (mission::translator).
inline constexpr std::uint32_t translatorPlace() { return slots::mission::translator; }
template<class T> inline T& translator() { return slot<T>(translatorPlace()); }

// Timer (timer).
inline constexpr std::uint32_t timerPlace() { return slots::timer; }
template<class T> inline T& timer() { return slot<T>(timerPlace()); }

// Head of the object pool list (scene::newestPool).
template<class T> inline T& newestPool() { return slot<T>(slots::scene::newestPool); }
template<class T> inline T& newestPoolPlace() { return newestPool<T>(); }

// Unit stock (mission::unitStock).
template<class T> inline T& unitStock() { return slot<T>(slots::mission::unitStock); }

// Spawn manager (units::spawnManager).
template<class T> inline T& spawnManager() { return slot<T>(slots::units::spawnManager); }

// Physics engine (physics::engine).
template<class T> inline T& physics() { return slot<T>(slots::physics::engine); }
template<class T> inline T& physicsPlace() { return physics<T>(); }

// Main menu (menus::main).
template<class T> inline T& mainMenu() { return slot<T>(slots::menus::main); }

// Particle world (effects::particleWorld).
inline constexpr std::uint32_t particleWorldPlace() { return slots::effects::particleWorld; }
template<class T> inline T& particleWorld() { return slot<T>(particleWorldPlace()); }

// Controlled unit (shipUnit::controlledUnit).
template<class T> inline T& controlledUnit() { return slot<T>(slots::shipUnit::controlledUnit); }
template<class T> inline T& controlledUnitPlace() { return controlledUnit<T>(); }

// Decals (ship::initModel).
inline constexpr std::uint32_t decalsPlace() { return slots::ship::initModel; }
template<class T> inline T& decals() { return slot<T>(decalsPlace()); }

// Singleton registry (shared::singletons).
template<class T> inline T& singletonRegistry() { return slot<T>(slots::shared::singletons); }

// Storage (mission::storage).
inline constexpr std::uint32_t storagePlace() { return slots::mission::storage; }
template<class T> inline T& storage() { return slot<T>(storagePlace()); }

// Sounds (mission::sounds).
inline constexpr std::uint32_t soundsPlace() { return slots::mission::sounds; }
template<class T> inline T& sounds() { return slot<T>(soundsPlace()); }

// Please wait (menu::pleaseWait).
template<class T> inline T& pleaseWait() { return slot<T>(slots::menu::pleaseWait); }

// Input devices (inputDevices).
inline constexpr std::uint32_t inputDevicesPlace() { return slots::inputDevices; }
template<class T> inline T& inputDevices() { return slot<T>(inputDevicesPlace()); }

// Picture atlas (effects::atlas).
inline constexpr std::uint32_t atlasPlace() { return slots::effects::atlas; }
template<class T> inline T& atlas() { return slot<T>(atlasPlace()); }

// Sized storage pool (shared::pool).
inline constexpr std::uint32_t poolPlace() { return slots::shared::pool; }
template<class T> inline T& pool() { return slot<T>(poolPlace()); }
template<class T> inline T& poolPlace() { return pool<T>(); }

// Dialogs (mission::dialogs).
inline constexpr std::uint32_t dialogsPlace() { return slots::mission::dialogs; }
template<class T> inline T& dialogs() { return slot<T>(dialogsPlace()); }

// Awards (mission::awards).
template<class T> inline T& awards() { return slot<T>(slots::mission::awards); }

// Input manager (input::manager).
inline constexpr std::uint32_t inputManagerPlace() { return slots::input::manager; }
template<class T> inline T& inputManager() { return slot<T>(inputManagerPlace()); }

// Foliage (hotScene::detailOptions).
inline constexpr std::uint32_t foliagePlace() { return slots::hotScene::detailOptions; }
template<class T> inline T& foliage() { return slot<T>(foliagePlace()); }

// Help bar (helpBar).
template<class T> inline T& helpBar() { return slot<T>(slots::helpBar); }

// Puff factory (effects::puffFactory).
inline constexpr std::uint32_t puffFactoryPlace() { return slots::effects::puffFactory; }
template<class T> inline T& puffFactory() { return slot<T>(puffFactoryPlace()); }

// Water renderer (data::waterRenderer).
inline constexpr std::uint32_t waterRendererPlace() { return slots::data::waterRenderer; }
template<class T> inline T& waterRenderer() { return slot<T>(waterRendererPlace()); }

// Render locale facet (data::data_F8A2F0).
template<class T> inline T& secondFacet() { return slot<T>(slots::data::data_F8A2F0); }

// Scene locale facet (data::data_F8A2EC).
template<class T> inline T& firstFacet() { return slot<T>(slots::data::data_F8A2EC); }

// Metrics (data::data_E1AED4).
inline constexpr std::uint32_t metricsPlace() { return slots::data::data_E1AED4; }
template<class T> inline T& metrics() { return slot<T>(metricsPlace()); }

// Group on the AI debug screen (ai::onValue).
template<class T> inline T& shownGroup() { return slot<T>(slots::ai::onValue); }
template<class T> inline T& shownGroupPlace() { return shownGroup<T>(); }

// Map allocator (data::data_F8AF18).
template<class T> inline T& mapAllocator() { return slot<T>(slots::data::data_F8AF18); }

// Movie player (moviePlayer).
template<class T> inline T& moviePlayer() { return slot<T>(slots::moviePlayer); }

// Options (menus::options).
template<class T> inline T& options() { return slot<T>(slots::menus::options); }

// Logo sequence (menu::logoMovieDoneValue).
template<class T> inline T& logoSequence() { return slot<T>(slots::menu::logoMovieDoneValue); }

// Effect kinds (effects::theKinds).
inline constexpr std::uint32_t effectKindsPlace() { return slots::effects::theKinds; }
template<class T> inline T& effectKinds() { return slot<T>(effectKindsPlace()); }
template<class T> inline T& effectKindsPlace() { return effectKinds<T>(); }

// App registration (data::data_109CF00).
inline constexpr std::uint32_t appRegistrationPlace() { return slots::data::data_109CF00; }

// Runtime registration (data::data_F8AEFC).
inline constexpr std::uint32_t runtimeRegistrationPlace() { return slots::data::data_F8AEFC; }

// Frame hook (data::data_F88C20).
inline constexpr std::uint32_t frameHookPlace() { return slots::data::data_F88C20; }

// File access log (data::data_109CEE8).
inline constexpr std::uint32_t fileAccessLogPlace() { return slots::data::data_109CEE8; }

// Sound samples (data::soundSamples).
inline constexpr std::uint32_t soundSamplesPlace() { return slots::data::soundSamples; }

// Foliage types (data::data_F8C264).
inline constexpr std::uint32_t foliageTypesPlace() { return slots::data::data_F8C264; }

// Terrain renderer (data::data_F8C218).
inline constexpr std::uint32_t terrainRendererPlace() { return slots::data::data_F8C218; }

// Particle shaders (data::data_F8C280).
inline constexpr std::uint32_t particleShadersPlace() { return slots::data::data_F8C280; }

// Renderer lua (data::data_F8D434).
inline constexpr std::uint32_t rendererLuaPlace() { return slots::data::data_F8D434; }

// Shader states (data::data_108FE90).
inline constexpr std::uint32_t shaderStatesPlace() { return slots::data::data_108FE90; }

// System constants (data::data_108FE94).
inline constexpr std::uint32_t systemConstantsPlace() { return slots::data::data_108FE94; }

// Lifetime client (data::data_108FED8).
inline constexpr std::uint32_t lifetimeClientPlace() { return slots::data::data_108FED8; }

// Allocation stats (data::data_109CEFC).
inline constexpr std::uint32_t allocationStatsPlace() { return slots::data::data_109CEFC; }

// App instance (data::data_E1AE90).
inline constexpr std::uint32_t appInstancePlace() { return slots::data::data_E1AE90; }

// Avoid zones (data::data_E17624).
inline constexpr std::uint32_t avoidZonesPlace() { return slots::data::data_E17624; }

// Avoid zone registry (deleteSingleton::at).
inline constexpr std::uint32_t avoidZoneRegistryPlace() { return slots::deleteSingleton::at; }

// Ship globals (data::shipGlobals).
inline constexpr std::uint32_t shipGlobalsPlace() { return slots::data::shipGlobals; }

// Profile hints (data::data_E17664).
inline constexpr std::uint32_t profileHintsPlace() { return slots::data::data_E17664; }

// Global config (data::data_F878E4).
inline constexpr std::uint32_t globalConfigPlace() { return slots::data::data_F878E4; }

// Spatial index (spatialIndex::at).
inline constexpr std::uint32_t spatialIndexPlace() { return slots::spatialIndex::at; }

// Profiles (data::data_E17680).
inline constexpr std::uint32_t profilesPlace() { return slots::data::data_E17680; }

// Vehicle classes (data::data_F8A0B8).
inline constexpr std::uint32_t vehicleClassesPlace() { return slots::data::data_F8A0B8; }

// Class client (data::data_E17BF4).
inline constexpr std::uint32_t classClientPlace() { return slots::data::data_E17BF4; }

// Anim classes (scene::animClassRegistry).
inline constexpr std::uint32_t animClassesPlace() { return slots::scene::animClassRegistry; }

// Bullet visual classes (data::data_E18690).
inline constexpr std::uint32_t bulletVisualClassesPlace() { return slots::data::data_E18690; }

// Buoy classes (data::data_E18698).
inline constexpr std::uint32_t buoyClassesPlace() { return slots::data::data_E18698; }

// Cloud classes (data::data_E186A0).
inline constexpr std::uint32_t cloudClassesPlace() { return slots::data::data_E186A0; }

// Vehicle visual classes (vehicleVisualClassRegistry::at).
inline constexpr std::uint32_t vehicleVisualClassesPlace() { return slots::vehicleVisualClassRegistry::at; }

// Soldier settings (deleteSingleton::at2).
inline constexpr std::uint32_t soldierSettingsPlace() { return slots::deleteSingleton::at2; }

// Game classes (data::data_E187BC).
inline constexpr std::uint32_t gameClassesPlace() { return slots::data::data_E187BC; }

// Ship part classes (data::data_E187E8).
inline constexpr std::uint32_t shipPartClassesPlace() { return slots::data::data_E187E8; }

// Soldiers (data::data_E187F0).
inline constexpr std::uint32_t soldiersPlace() { return slots::data::data_E187F0; }

// Wreck classes (data::data_E187F8).
inline constexpr std::uint32_t wreckClassesPlace() { return slots::data::data_E187F8; }

// Award tracker (data::presenceInstance).
inline constexpr std::uint32_t awardTrackerPlace() { return slots::data::presenceInstance; }

// Mission record (data::data_F8998C).
inline constexpr std::uint32_t missionRecordPlace() { return slots::data::data_F8998C; }

// Render client (data::data_F8D420).
inline constexpr std::uint32_t renderClientPlace() { return slots::data::data_F8D420; }

// World view job (data::data_E18AD8).
inline constexpr std::uint32_t worldViewJobPlace() { return slots::data::data_E18AD8; }

// Camera update job (data::data_E18ADC).
inline constexpr std::uint32_t cameraUpdateJobPlace() { return slots::data::data_E18ADC; }

// Game record (data::data_F8A71C).
inline constexpr std::uint32_t gameRecordPlace() { return slots::data::data_F8A71C; }

// Registered game object (data::data_E19A64).
inline constexpr std::uint32_t gameInstancePlace() { return slots::data::data_E19A64; }

// Frame jobs (data::data_109CF08).
inline constexpr std::uint32_t frameJobsPlace() { return slots::data::data_109CF08; }

// Diagnostic sink (data::data_109CF14).
inline constexpr std::uint32_t diagnosticSinkPlace() { return slots::data::data_109CF14; }

// Mission entity lock (missionEntityLock::at).
inline constexpr std::uint32_t missionEntityLockPlace() { return slots::missionEntityLock::at; }

// Live effects (effects::liveEffectsSlot).
inline constexpr std::uint32_t liveEffectsPlace() { return slots::effects::liveEffectsSlot; }
template<class T> inline T& liveEffects() { return slot<T>(liveEffectsPlace()); }
template<class T> inline T& liveEffectsPlace() { return liveEffects<T>(); }

// Loading queue (data::loadingQueue).
inline constexpr std::uint32_t loadingQueuePlace() { return slots::data::loadingQueue; }

// Screen client (data::data_E18D80).
inline constexpr std::uint32_t screenClientPlace() { return slots::data::data_E18D80; }

// Effect options (hotScene::effectOptions).
inline constexpr std::uint32_t effectOptionsPlace() { return slots::hotScene::effectOptions; }

// Prompt screen (data::promptScreen).
inline constexpr std::uint32_t promptScreenPlace() { return slots::data::promptScreen; }

// Observer dispatch (observerDispatchOwnerBase::at).
inline constexpr std::uint32_t observerDispatchPlace() { return slots::observerDispatchOwnerBase::at; }

// Observer lock (observerLockOwner::at).
inline constexpr std::uint32_t observerLockPlace() { return slots::observerLockOwner::at; }

// Input settings (data::data_E198E8).
inline constexpr std::uint32_t inputSettingsPlace() { return slots::data::data_E198E8; }

// Mission functions (data::data_E198F0).
inline constexpr std::uint32_t missionFunctionsPlace() { return slots::data::data_E198F0; }

// Air field lock (data::data_E19954).
inline constexpr std::uint32_t airFieldLockPlace() { return slots::data::data_E19954; }

// Mission client (data::data_E199A8).
inline constexpr std::uint32_t missionClientPlace() { return slots::data::data_E199A8; }

// Debug client (data::data_109DB7C).
inline constexpr std::uint32_t debugClientPlace() { return slots::data::data_109DB7C; }

// Library client (data::data_E19AAC).
inline constexpr std::uint32_t libraryClientPlace() { return slots::data::data_E19AAC; }

// Geom mesh parser (geomMeshResourceParser::keptAt).
inline constexpr std::uint32_t geomMeshParserPlace() { return slots::geomMeshResourceParser::keptAt; }

// Convex parser (physics::parserInUse).
inline constexpr std::uint32_t convexParserPlace() { return slots::physics::parserInUse; }
template<class T> inline T& convexParser() { return slot<T>(convexParserPlace()); }
template<class T> inline T& convexParserPlace() { return convexParser<T>(); }

// Note parser (noteResourceParser::keptAt).
inline constexpr std::uint32_t noteParserPlace() { return slots::noteResourceParser::keptAt; }

// Zone parser (zoneDescResourceParser::keptAt).
inline constexpr std::uint32_t zoneParserPlace() { return slots::zoneDescResourceParser::keptAt; }

// Aux parser (auxResourceParser::keptAt).
inline constexpr std::uint32_t auxParserPlace() { return slots::auxResourceParser::keptAt; }

// Resource factory (data::data_E19B90).
inline constexpr std::uint32_t resourceFactoryPlace() { return slots::data::data_E19B90; }

// Population lock (data::lightLockSlot).
inline constexpr std::uint32_t populationLockPlace() { return slots::data::lightLockSlot; }

// Mpkg factory (mpkgFactory::keptAt).
inline constexpr std::uint32_t mpkgFactoryPlace() { return slots::mpkgFactory::keptAt; }

// Mpak factory (mpakProviderFactory::keptAt).
inline constexpr std::uint32_t mpakFactoryPlace() { return slots::mpakProviderFactory::keptAt; }

// Msar factory (singleton010904F8::at).
inline constexpr std::uint32_t msarFactoryPlace() { return slots::singleton010904F8::at; }

// Animation channels parser (animationChannelsParser::keptAt).
inline constexpr std::uint32_t animationChannelsParserPlace() { return slots::animationChannelsParser::keptAt; }

// Bone parser (boneParser::keptAt).
inline constexpr std::uint32_t boneParserPlace() { return slots::boneParser::keptAt; }

// Firing guns (data::data_F87294).
inline constexpr std::uint32_t firingGunsPlace() { return slots::data::data_F87294; }

// Plane tuning (data::data_F87440).
inline constexpr std::uint32_t planeTuningPlace() { return slots::data::data_F87440; }

// Recon classes (data::data_F874C8).
inline constexpr std::uint32_t reconClassesPlace() { return slots::data::data_F874C8; }

// Tuning client (data::data_F874E4).
inline constexpr std::uint32_t tuningClientPlace() { return slots::data::data_F874E4; }

// Effect job (effects::jobObject).
inline constexpr std::uint32_t effectJobPlace() { return slots::effects::jobObject; }

// Effect lock (effects::effectLockObject).
inline constexpr std::uint32_t effectLockPlace() { return slots::effects::effectLockObject; }

// Job lock (effects::jobLockObject).
inline constexpr std::uint32_t jobLockPlace() { return slots::effects::jobLockObject; }

// Particle files (effects::particleFilesObject).
inline constexpr std::uint32_t particleFilesPlace() { return slots::effects::particleFilesObject; }
template<class T> inline T& particleFiles() { return slot<T>(particleFilesPlace()); }
template<class T> inline T& particleFilesPlace() { return particleFiles<T>(); }

// Fixed step callbacks (singleton::keptAt2).
inline constexpr std::uint32_t fixedStepCallbacksPlace() { return slots::singleton::keptAt2; }

// Wave three job (data::data_F878D0).
inline constexpr std::uint32_t waveThreeJobPlace() { return slots::data::data_F878D0; }

// Wave one job (data::data_F878D4).
inline constexpr std::uint32_t waveOneJobPlace() { return slots::data::data_F878D4; }

// Interpolation job (data::data_F878D8).
inline constexpr std::uint32_t interpolationJobPlace() { return slots::data::data_F878D8; }

// Wave two job (data::data_F878DC).
inline constexpr std::uint32_t waveTwoJobPlace() { return slots::data::data_F878DC; }

// Pending registry (singleton::keptAt).
inline constexpr std::uint32_t pendingRegistryPlace() { return slots::singleton::keptAt; }

// Perf timing (data::data_F87908).
inline constexpr std::uint32_t perfTimingPlace() { return slots::data::data_F87908; }

// Weak owner mutex (singleton::keptAt3).
inline constexpr std::uint32_t weakOwnerMutexPlace() { return slots::singleton::keptAt3; }

// Pending init lock (entityRegistry::at).
inline constexpr std::uint32_t pendingInitLockPlace() { return slots::entityRegistry::at; }

// Pending entity lock (pendingEntityLock::at).
inline constexpr std::uint32_t pendingEntityLockPlace() { return slots::pendingEntityLock::at; }

// Registry client (singleton::keptAt4).
inline constexpr std::uint32_t registryClientPlace() { return slots::singleton::keptAt4; }

// Scene lock (entityRegistry::at2).
inline constexpr std::uint32_t sceneLockPlace() { return slots::entityRegistry::at2; }

// Entity client (data::data_F89B24).
inline constexpr std::uint32_t entityClientPlace() { return slots::data::data_F89B24; }

// Gui sounds (data::soundRequestsSlot).
inline constexpr std::uint32_t guiSoundsPlace() { return slots::data::soundRequestsSlot; }

// Bot path lock (data::data_F8A724).
inline constexpr std::uint32_t botPathLockPlace() { return slots::data::data_F8A724; }

// Bot paths (data::data_F8A720).
inline constexpr std::uint32_t botPathsPlace() { return slots::data::data_F8A720; }

// Ai client (data::data_F8AAFC).
inline constexpr std::uint32_t aiClientPlace() { return slots::data::data_F8AAFC; }

// Menu client (data::data_F8AEF8).
inline constexpr std::uint32_t menuClientPlace() { return slots::data::data_F8AEF8; }

// Sound query lock (data::data_F8BBDC).
inline constexpr std::uint32_t soundQueryLockPlace() { return slots::data::data_F8BBDC; }

// Shadow job (data::data_E18AD4).
inline constexpr std::uint32_t shadowJobPlace() { return slots::data::data_E18AD4; }

// Gui manager (data::data_F8BC5C).
inline constexpr std::uint32_t guiManagerPlace() { return slots::data::data_F8BC5C; }

// Delayed loads (data::delayedLoadsInstance).
inline constexpr std::uint32_t delayedLoadsPlace() { return slots::data::delayedLoadsInstance; }

// Fonts (data::registry).
inline constexpr std::uint32_t fontsPlace() { return slots::data::registry; }

// Resource client (deleteSingleton::at3).
inline constexpr std::uint32_t resourceClientPlace() { return slots::deleteSingleton::at3; }

// Particle client (data::data_F8C278).
inline constexpr std::uint32_t particleClientPlace() { return slots::data::data_F8C278; }

// Tracer resources (effects::tracerResources).
inline constexpr std::uint32_t tracerResourcesPlace() { return slots::effects::tracerResources; }
template<class T> inline T& tracerResources() { return slot<T>(tracerResourcesPlace()); }
template<class T> inline T& tracerResourcesPlace() { return tracerResources<T>(); }

// Batch preparation (data::data_F8D444).
inline constexpr std::uint32_t batchPreparationPlace() { return slots::data::data_F8D444; }

// Resource registry (scene::endRegistryBaseValue).
inline constexpr std::uint32_t resourceRegistryPlace() { return slots::scene::endRegistryBaseValue; }
template<class T> inline T& resourceRegistry() { return slot<T>(resourceRegistryPlace()); }
template<class T> inline T& resourceRegistryPlace() { return resourceRegistry<T>(); }

// Render queue (data::data_F8D440).
inline constexpr std::uint32_t renderQueuePlace() { return slots::data::data_F8D440; }

// Render cache client (data::data_108FE8C).
inline constexpr std::uint32_t renderCacheClientPlace() { return slots::data::data_108FE8C; }

// Render batch lock (data::data_109DBBC).
inline constexpr std::uint32_t renderBatchLockPlace() { return slots::data::data_109DBBC; }

// Render label lock (data::data_F8D43C).
inline constexpr std::uint32_t renderLabelLockPlace() { return slots::data::data_F8D43C; }

// Renderer guard (data::data_108D5A0).
inline constexpr std::uint32_t rendererGuardPlace() { return slots::data::data_108D5A0; }

// Resource support (singleton::keptAt5).
inline constexpr std::uint32_t resourceSupportPlace() { return slots::singleton::keptAt5; }

// Lua fundamentals (data::data_108FF1C).
inline constexpr std::uint32_t luaFundamentalsPlace() { return slots::data::data_108FF1C; }

// Group parser (groupParamsParser::keptAt).
inline constexpr std::uint32_t groupParserPlace() { return slots::groupParamsParser::keptAt; }

// Mesh parser (meshParser::keptAt).
inline constexpr std::uint32_t meshParserPlace() { return slots::meshParser::keptAt; }

// Skinned mesh parser (skinedMeshParser::keptAt).
inline constexpr std::uint32_t skinnedMeshParserPlace() { return slots::skinedMeshParser::keptAt; }

// Matrix mesh parser (matrixIndexedMeshParser::keptAt).
inline constexpr std::uint32_t matrixMeshParserPlace() { return slots::matrixIndexedMeshParser::keptAt; }

// Camera parser (data::data_10902A0).
inline constexpr std::uint32_t cameraParserPlace() { return slots::data::data_10902A0; }

// Skinned animation parser (skinedMeshAnimationParser::keptAt).
inline constexpr std::uint32_t skinnedAnimationParserPlace() { return slots::skinedMeshAnimationParser::keptAt; }

// Resource manager (scene::endManagerBaseValue).
inline constexpr std::uint32_t resourceManagerPlace() { return slots::scene::endManagerBaseValue; }
template<class T> inline T& resourceManager() { return slot<T>(resourceManagerPlace()); }
template<class T> inline T& resourceManagerPlace() { return resourceManager<T>(); }

// Debug options (hotScene::debugOptions).
inline constexpr std::uint32_t debugOptionsPlace() { return slots::hotScene::debugOptions; }

// Parser client (deleteSingleton::at4).
inline constexpr std::uint32_t parserClientPlace() { return slots::deleteSingleton::at4; }

// Pak archives (data::data_10904D8).
inline constexpr std::uint32_t pakArchivesPlace() { return slots::data::data_10904D8; }

// Storage client (data::data_1090AAC).
inline constexpr std::uint32_t storageClientPlace() { return slots::data::data_1090AAC; }

// Profiler (data::data_109DB50).
inline constexpr std::uint32_t profilerPlace() { return slots::data::data_109DB50; }

// File store factory (fileStoreFactoryBase::at).
inline constexpr std::uint32_t fileStoreFactoryPlace() { return slots::fileStoreFactoryBase::at; }

// Debug feature lock (data::data_109DB74).
inline constexpr std::uint32_t debugFeatureLockPlace() { return slots::data::data_109DB74; }

// Debug features (data::data_109DB70).
inline constexpr std::uint32_t debugFeaturesPlace() { return slots::data::data_109DB70; }

// Fingerprint (data::data_109DB78).
inline constexpr std::uint32_t fingerprintPlace() { return slots::data::data_109DB78; }

// Directory factory (physicalDirectoryFactory::keptAt).
inline constexpr std::uint32_t directoryFactoryPlace() { return slots::physicalDirectoryFactory::keptAt; }

// Error reporter (errorReporter::at).
inline constexpr std::uint32_t errorReporterPlace() { return slots::errorReporter::at; }

// Reporting client (data::data_109DC28).
inline constexpr std::uint32_t reportingClientPlace() { return slots::data::data_109DC28; }

// Current archive output file (data::data_109CEE0).
template<class T> inline T& archiveFile() { return slot<T>(slots::data::data_109CEE0); }
template<class T> inline T& archiveFilePlace() { return archiveFile<T>(); }

// The renderer works in linear light: the scene reader raises colours to 2.2 (data::sceneOption1).
inline bool linearLight() { return slot<std::uint8_t>(slots::data::sceneOption1) != 0; }
} // namespace owners
