// physics.h - what the files of the physics offer each other.
#pragma once
#include "physics_types.h"

namespace game::physics {
Engine& engine();

// broad_phase.cpp
Proxy* addProxy(BroadPhase& list, Body* body, const Box& box, bool isFixed);
void removeProxy(BroadPhase& list, Proxy* proxy);
void moveProxy(BroadPhase& list, Proxy* proxy);                           // its box has changed
void sortProxies(BroadPhase& list);                                       // all movable ones, and the new ones; afterwards pairs holds all overlaps
// the rest of the engine reaches the list only through its table (BroadPhase::table, the exe's D7A160), as the exe does: its rows above stand in that table
enum class ListSlot : int { add, remove, move, sort, count, first, next, deleteSelf };

// contacts.cpp
Manifold* manifoldOf(ManifoldPool& pool, Body* a, Body* b);               // the one of this pair, or a new empty one
void insertPoint(Manifold& m, const Touch& found);
void refresh(Manifold& m);                                                // depth of every point anew; those that came apart are dropped
void refreshAll(ManifoldPool& pool);
void dropManifolds(Body* body);

// collide.cpp
void collide(CollisionSystem& system);                                    // boxes, pairs, contacts, listeners
void collidePairs(CollisionSystem& system, s32 first, s32 last);

// groups.cpp
void makeGroups(ContactGroups& groups);
void sleepGroups(ContactGroups& groups);                                  // and empties the list
void clearGroups(ContactGroups& groups);

// solver.cpp
void solveGroup(World& world, const ContactGroup& group, float step);

// shapes.cpp
Shape* attachShape(Body* body, const ShapeDescription& d);

// touch_*.cpp: do two shapes touch, and where? The points are in the axes of the bodies
struct Solid { const Shape* shape; const Pose* body; };
bool touchBalls(const Solid& a, const Solid& b, Touches& found);
bool touchBrickBall(const Solid& brick, const Solid& ball, Touches& found);
bool touchBricks(const Solid& a, const Solid& b, Touches& found);
bool touchConvex(const Solid& a, const Solid& b, Touches& found);         // any two without hollows; one point, the others follow in the next steps
bool touchTerrain(const Solid& terrain, const Solid& hull, Touches& found);
bool touch(const Solid& a, const Solid& b, Touches& found);               // picks one of these

// ray.cpp
struct RayHit { Vec3 place, normal; };
bool hitByRay(const Shape& shape, Vec3 start, Vec3 end, RayHit& hit);     // from within: the start, and the direction of the ray as normal

// world.cpp
void simulate(World* world, float seconds);
void oneStep(World* world, float step);
void removeLeaving(World* world);
void clearWorld(World* world);                                            // all bodies, at once
Body* createBody(World* world, const BodyDescription* d);
void leave(World* world, Body* body);                                     // deleted at the start of the next step
void setSpeed(Body* body, const Vec3* speed);                             // wakes it
void setMass(Body* body, float mass);                                     // 0: cannot be moved
void setInertia(Body* body, const Vec3* inertia);
void enterBroadPhase(Body* body, CollisionSystem* system);
void updateBox(Body* body);                                               // the proxy's box from pose and shapes

struct Battle { u8 unused[0x18]; Ref<World> world; };

// creation.cpp
struct WorldDescription;
World* createWorld(Engine& engine, const WorldDescription& d);
void removeWorld(Engine& engine, World* world);
}  // namespace game::physics
