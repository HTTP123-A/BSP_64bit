// convex.h - the nearest points of two solids without hollows. Worked out in the axes of the first one, in doubles: a hull is long, a contact is a centimetre.
#pragma once
#include "physics.h"

namespace game::physics {
class Convex {                                                            // a shape, or a single point, somewhere
public:
    Convex(const Shape& shape, const Pose& pose) : shape_(&shape), pose_(pose), place_(exact(pose.place)) {}
    explicit Convex(Exact point) : shape_(nullptr), pose_{{{1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 1.0f}}, {}}, place_(point) {}
    Exact furthest(Exact direction) const;
    Exact middle() const;
    void move(Exact by) { place_ = place_ + by; }
private:
    const Shape* shape_;
    Pose pose_;
    Exact place_;
};
struct Nearest { bool isApart; Exact onA, onB; };                         // not apart: they overlap, the points mean nothing
Nearest nearestPoints(const Convex& a, const Convex& b);
}  // namespace game::physics
