#include <cstddef>
namespace {
using Address = uint32_t;
// Layout declarations describe the 32-bit guest. Memory is accessed through
// callbacks so a host pointer is never substituted for a guest address.
struct ControllerFields {
    uint8_t beforePlane[8];
    Address plane;         // +008 Owning plane.
    Address aircraftClass; // +00c Flight tuning block.
    Address dynamics;      // +010 Integration state.
    uint8_t beforeControl[0x68 - 0x14];
    float control; // +068 Input clamped before parent motion compensation.
    uint8_t beforeIntegrationData[0xb0 - 0x6c];
    uint8_t integrationData; // +0b0 Start of data passed to the integrator.
};
struct PlaneFields {
    uint8_t beforeParent[0x3c];
    Address parent; // +03c Parent plane.
    uint8_t beforeTransform[0x74 - 0x40];
    uint8_t transform[0x72c - 0x74]; // +074 Starts with the inline world transform.
    Address gate;                    // +72c First word of the embedded gate object (vtable).
    uint8_t beforeLateralMotion[0xacc - 0x730];
    float lateralMotion; // +acc Negative values scale the second force.
    uint8_t beforeAuxiliary[0xbf4 - 0xad0];
    Address auxiliary;    // +bf4 Optional angle source.
    uint8_t hasAuxiliary; // +bf8 Enables the optional angle source.
    uint8_t beforeTimer[0xc3c - 0xbf9];
    float lostDragTimer; // +c3c Time used to attenuate both forces.
};
struct ClassFields {
    uint8_t beforeStallSpeed[0x184];
    float stallSpeed; // +184 Reference speed for the interpolation endpoints.
    uint8_t beforeBias[0x198 - 0x188];
    float biasControl; // +198 Enables the half-unit control offset.
    uint8_t beforeScale[4];
    float lateralScale; // +1a0 Scales the horizontal force.
    uint8_t beforeResponse[0x508 - 0x1a4];
    float response; // +508 Normalizes signed control input.
};
static_assert(offsetof(ControllerFields, integrationData) == 0xb0);
static_assert(offsetof(PlaneFields, lostDragTimer) == 0xc3c);
static_assert(offsetof(ClassFields, response) == 0x508);
// Guest addresses are retained because callbacks receive pointers to the original
// objects and scratch slots. Only the ABI adapter marshals the guest call frame.
struct FlightStep {
    // Scratch slots that retain one meaning across adjacent segments. Other
    // slots are deliberately reused by the executable and observed by callbacks.
    enum : Address {
        sideWeight = 0x14,
        speedInput = 0x18,
        forwardWeight = 0x1c,
        signedControl = 0x24,
        timerFactor = 0x30,
        timeStep = 0x5c
    };
    CoreLawCtx& abi;
    const CoreLawCalls& calls;
    Address frame, controller, velocity, angleControl;
    Address at(unsigned offset) const { return frame + offset; }
    uint32_t bits(Address a) const { return uint32_t(calls.read(abi.user, a, 4)); }
    float value(Address a) const { return core_bits<float>(bits(a)); }
    double wide(Address a) const { return core_bits<double>(calls.read(abi.user, a, 8)); }
    void store(Address a, float v) { calls.write(abi.user, a, 4, core_bits<uint32_t>(v)); }
    void push(uint32_t v) {
        abi.esp -= 4;
        calls.write(abi.user, abi.esp, 4, v);
    }
    Address plane() const { return bits(controller + offsetof(ControllerFields, plane)); }
    Address tuning() const { return bits(controller + offsetof(ControllerFields, aircraftClass)); }
    Address dynamics() const { return bits(controller + offsetof(ControllerFields, dynamics)); }
    uint32_t call(Address site, Address target, Address self = 0, Address second = 0,
                  unsigned length = 5) {
        abi.ecx = self;
        abi.edx = second;
        push(site + length);
        calls.invoke(&abi, site, target);
        return abi.eax;
    }
    double result() {
        if (!abi.depth) {
            abi.fault = 2;
            return 0;
        }
        const double v = abi.st[0];
        --abi.depth;
        std::move(abi.st + 1, abi.st + 1 + abi.depth, abi.st);
        return v;
    }
    void postIntegration() {
        auto copyVector = [&](Address source, Address destination) {
            for (unsigned offset : {0u, 4u, 8u})
                store(destination + offset, value(source + offset));
        };
        copyVector(dynamics() + 0x64, velocity);
        copyVector(dynamics() + 0x4c, controller + 0x18);
        copyVector(dynamics() + 0x58, controller + 0x54);
        copyVector(dynamics() + 0x7c, controller + 0x60);
        const float step = value(at(0x58));
        Address filtered = controller + 0x18;
        if (!(step >= value(0xce3868))) {
            auto scaleVector = [&](Address source, Address destination, double scale) {
                for (unsigned offset : {0u, 4u, 8u})
                    store(destination + offset, float(pc24(value(source + offset) * scale)));
            };
            scaleVector(filtered, at(0x3c), step);
            store(at(0x60), float(pc24(wide(0xd7a348) - step)));
            scaleVector(controller + 0x30, at(0x48), value(at(0x60)));
            for (unsigned offset : {0u, 4u, 8u})
                store(at(0x2c + offset), value(at(0x48 + offset)) + value(at(0x3c + offset)));
            filtered = at(0x48);
            scaleVector(at(0x2c), filtered, wide(0xd7a328));
        }
        copyVector(filtered, controller + 0x30);
    }
    Address finish() {
        call(0x7dc80e, 0x7d9c80, controller, abi.edx);
        const auto step = bits(at(0x58));
        push(abi.ecx);
        calls.write(abi.user, abi.esp, 4, step);
        call(0x7dc81d, 0x7d80c0, controller, abi.edx);
        abi.esi = bits(frame);
        abi.ebp = bits(frame + 4);
        abi.ebx = bits(frame + 8);
        const Address returnAddress = bits(frame + 0x54);
        abi.esp = frame + 0x68;
        return returnAddress;
    }
    double interpolate(Address site, float x0, float y0, float x1, float y1, float input) {
        for (float arg : {input, y1, x1, y0, x0})
            push(core_bits<uint32_t>(arg));
        call(site, 0x419010);
        return result();
    }
    // Angle gate and speed-dependent ramp (0x7DBF10).
    void angleResponse(bool disabled) {
        if (disabled) {
            store(angleControl, 0);
            return;
        }
        if (!(value(angleControl) > wide(0xd7a3a0)))
            return;
        auto unit = plane();
        call(0x7dbf30, bits(bits(unit) + 0x50), unit, 0, 2);
        const float heading = float(result());
        store(at(0x68), heading);
        store(at(0x64), heading);
        unit = plane();
        if (calls.read(abi.user, unit + offsetof(PlaneFields, hasAuxiliary), 1) &&
            bits(unit + offsetof(PlaneFields, auxiliary))) {
            const auto auxiliary = call(0x7dbf53, 0x6049f0, unit);
            store(at(0x64), value(auxiliary + 0x88));
        }
        push(bits(at(0x64)));
        push(bits(at(0x68)));
        call(0x7dbf78, 0x438b10);
        const float delta = float(result());
        store(at(0x64), delta);
        const float magnitude = delta > 0 ? delta : -0.0f - delta;
        if (!(value(0xd05aac) > magnitude)) {
            store(angleControl, 0);
            return;
        }
        auto horizontal = [&] {
            store(at(0x40), value(velocity));
            store(at(0x44), value(velocity + 8));
        };
        horizontal();
        call(0x7dbfcd, 0x414c60, at(0x40));
        if (!(result() > wide(0xd06878))) {
            store(angleControl, 0);
            return;
        }
        horizontal();
        const auto globals = call(0x7dbff9, 0x42e740);
        call(0x7dc004, 0x414c60, at(0x40));
        const double travel = pc24(result() * value(at(timeStep)));
        store(angleControl, float(pc24(pc24(travel * value(globals + 0x518)) + value(angleControl))));
        const auto limits = call(0x7dc017, 0x42e740);
        call(0x7dc024, 0x415510, limits + 0x51c, angleControl);
        const float limited = float(result());
        store(at(0x64), limited);
        store(angleControl, limited);
        unit = plane();
        if (call(0x7dc038, 0x6049f0, unit)) {
            const auto auxiliary = call(0x7dc043, 0x6049f0, unit);
            const double factor = interpolate(0x7dc078, value(0xd04a10), value(0xd06874),
                                              value(0xce77b0), 1, value(auxiliary + 0xb4));
            store(angleControl, float(pc24(factor * value(at(0x64)))));
        }
    }
    // Scale the clamped controller input by parent motion in local space.
    void parentResponse() {
        push(0xf87380);
        call(0x7dc099, 0x415620, controller + offsetof(ControllerFields, control), 0xf8737c);
        store(at(0x64), float(result()));
        const auto unit = plane(), parent = bits(unit + offsetof(PlaneFields, parent));
        if (!parent)
            return;
        push(0);
        const auto transform = call(0x7dc0b2, 0x414e10, unit);
        push(transform);
        push(at(0x40));
        const auto vector = call(0x7dc0c5, bits(bits(parent) + 0x34), parent, 0, 2);
        call(0x7dc0cd, 0x42d0d0, at(0x4c), vector);
        const float motion = value(at(0x54));
        double factor;
        if (motion < 0)
            factor = interpolate(0x7dc128, value(0xd06870), value(0xcf6560), 0, 1, motion);
        else
            factor = interpolate(0x7dc128, value(0xcf8aac), 1, value(0xd0686c), value(0xceb4b4), motion);
        store(at(0x64), float(pc24(factor * value(at(0x64)))));
    }
    void accumulateControl() {
        const float scale = value(tuning() + offsetof(ClassFields, stallSpeed));
        const auto dyn = dynamics();
        store(at(0x68), scale);
        push(bits(at(speedInput)));
        push(0);
        store(at(0x68), float(pc24(double(scale) * value(0xf87378))));
        push(bits(at(0x68)));
        push(bits(0xf87370));
        store(at(0x68), float(pc24(double(scale) * value(0xf87374))));
        push(bits(at(0x68)));
        call(0x7dc189, 0x419010);
        store(at(0x64), float(pc24(result() * value(at(0x64)))));
        store(dyn + 0x48,
              float(pc24(pc24(double(value(at(0x64))) + value(at(0x60))) + value(dyn + 0x48))));
        const float correction = value(angleControl);
        store(at(0x64), correction);
        if (correction > 0)
            store(dynamics() + 0xc, value(dynamics() + 0xc) - correction);
        const float doubled = value(velocity) + value(velocity);
        store(at(0x64), doubled);
        const float magnitude = doubled > 0 ? doubled : -0.0f - doubled;
        store(at(0x64), magnitude);
        store(dynamics() + 0x40, value(dynamics() + 0x40) + magnitude);
        abi.xmm0 = 0;
    }
    // Positive input follows a power curve. Reverse input uses a squared ramp.
    void directionalResponse() {
        const float attenuation = float(
            pc24(1 - pc24(value(plane() + offsetof(PlaneFields, lostDragTimer)) * wide(0xd7a280))));
        store(at(0x3c), attenuation);
        store(at(timerFactor), attenuation < 0 ? 0 : attenuation);
        const float input = value(at(0x64));
        store(at(signedControl), input);
        float side;
        if (input > 0) {
            const float base = 1 + input;
            store(at(0x40), 1);
            store(at(forwardWeight), base);
            // volatile: MSVC x86 returns double in ST(0) and does the next * on the x87, i.e. in the thread's
            // precision. On a PC24 thread that rounded y * log2(x) to 24 bits, while the exe's FYL2X ignores the
            // precision control (review_corelaw_pc53, 09/12). Stored first, the product is SSE double.
            const volatile double log2Base = std::log2(double(base));
            const double power = value(0xf873b8) * log2Base;
            const double integral = std::nearbyint(power);
            const volatile double fraction = pc24(power - integral);
            const float response =
                float(pc24(std::expm1(fraction * std::log(2.0)) + 1) * std::exp2(integral));
            store(at(0x3c), response);
            push(0xf873bc);
            store(at(0x3c), response);
            call(0x7dc2d9, 0x415620, at(0x3c), at(0x40));
            store(at(forwardWeight), float(result()));
            side = 1;
            store(at(sideWeight), side);
        } else {
            const float divisor =
                float(pc24(double(value(tuning() + offsetof(ClassFields, response))) * value(0xf873e0)));
            store(at(0x3c), 0);
            store(at(0x40), divisor);
            store(at(0x40), float(pc24(1 + pc24(double(input) / divisor))));
            call(0x7dc325, 0x415550, at(0x3c), at(0x40));
            side = float(result());
            store(at(sideWeight), side);
            side = float(pc24(double(side) * side));
            store(at(sideWeight), side);
            store(at(forwardWeight), side);
        }
        if (side > 0) {
            const float motion = value(plane() + offsetof(PlaneFields, lateralMotion));
            store(at(0x40), motion);
            if (motion < 0) {
                store(at(0x40), value(0xce6630));
                const double gain = pc24(pc24(double(motion) * motion) * value(0xf873c0));
                store(at(sideWeight), float(pc24(side * gain)));
                call(0x7dc38b, 0x415510, at(sideWeight), at(0x40));
                store(at(sideWeight), float(result()));
                return;
            }
        }
        store(at(sideWeight), 0);
    }
    void addVector(Address dest, float x, float y, float z, float scale) {
        store(at(0x40), float(pc24(double(x) * scale)));
        store(at(0x44), float(pc24(double(y) * scale)));
        store(at(0x48), float(pc24(double(z) * scale)));
        for (unsigned offset : {0u, 4u, 8u})
            store(dest + offset, value(dest + offset) + value(at(0x40 + offset)));
    }
    // Project the two weights onto the supplied direction in separate accumulators.
    void directionalForces() {
        const float normalized = float(pc24(value(at(0x60)) / wide(0xce3dc0)));
        store(at(0x40), 1);
        push(at(0x40));
        store(at(0x3c), 0);
        store(at(0x60), normalized);
        call(0x7dc3d3, 0x415620, at(0x60), at(0x3c));
        const float remainder = float(pc24(1 - result()));
        const auto direction = bits(at(0x68));
        store(at(0x60), remainder);
        const double gain = pc24(double(remainder) * value(at(timerFactor)));
        store(at(forwardWeight), float(pc24(value(at(forwardWeight)) * gain)));
        store(at(sideWeight), float(pc24(gain * value(at(sideWeight)))));
        auto accumulate = [&](unsigned weight, unsigned scratch, unsigned destination) {
            if (!(value(at(weight)) > 0))
                return;
            const double gravity = pc24(value(0xf873fc) * wide(0xcf9058));
            const float scale = float(pc24(gravity * value(at(weight))));
            store(at(scratch), scale);
            addVector(dynamics() + destination, value(direction), value(direction + 4),
                      value(direction + 8), scale);
        };
        accumulate(forwardWeight, forwardWeight, 0x28);
        accumulate(sideWeight, 0x60, 0x10);
        abi.xmm0 = 0;
    }
    Address lateralForce() {
        if (!(value(at(speedInput)) > wide(0xce6638)))
            return 0x7dc695;
        const auto cls = tuning();
        float lower = core_bits<float>(abi.xmm0);
        const float bias = value(cls + offsetof(ClassFields, biasControl));
        if (bias != lower)
            store(at(signedControl), float(pc24(value(at(0x64)) + wide(0xd7a280))));
        store(at(0x64), value(cls + offsetof(ClassFields, response)));
        const float input = value(at(signedControl));
        if (input > lower) {
            store(at(0x60), 2);
            call(0x7dc527, 0x415550, at(0x60), at(0x64));
            store(at(0x64), float(result()));
            lower = 0;
        }
        const float baseline = value(at(0x64));
        const float ratio = float(pc24(pc24(double(baseline) + input) / baseline));
        push(at(0x60));
        store(at(0x60), value(0xcf4848));
        store(at(0x68), lower);
        store(at(0x64), ratio);
        call(0x7dc564, 0x415620, at(0x64), at(0x68));
        float blend = float(result());
        store(at(0x64), blend);
        if (!(blend > 0))
            return 0x7dc692;
        call(0x7dc586, 0x415550, at(speedInput), 0xf873dc);
        const float speed = float(result());
        store(at(speedInput), speed);
        if (blend < 1) {
            const double remaining = pc24(1 - double(blend));
            blend = float(pc24(1 - pc24(remaining * remaining)));
            store(at(0x64), blend);
        }
        const float strength = float(pc24(pc24(pc24(double(blend) * speed) * speed) *
                                          value(cls + offsetof(ClassFields, lateralScale))));
        store(at(0x64), strength);
        addVector(dynamics() + 0x34, value(at(0x4c)), 0, value(at(0x54)), strength);
        const float lateral = value(velocity);
        const int sign = (lateral < 0) - (lateral > 0);
        store(at(0x60), lateral);
        calls.write(abi.user, at(0x64), 4, uint32_t(sign));
        const double signedBlend = pc24(double(blend) * sign);
        push(0xf873c8);
        store(at(0x60), -0.0f - value(0xf873c8));
        store(at(0x64), float(pc24(pc24(pc24(signedBlend * lateral) * lateral) * value(0xf873c4))));
        call(0x7dc67a, 0x415690, at(0x64), at(0x60));
        const auto dyn = dynamics();
        store(dyn + 4, value(at(0x64)) + value(dyn + 4));
        return 0x7dc692;
    }
    // The final call pushes a scratch word before replacing it with the time step.
    // Keep both writes visible to recording callbacks.
    void integrate() {
        const auto enabled = uint32_t(calls.read(abi.user, at(0xf), 1));
        calls.write(abi.user, dynamics() + 0xc4, 1, enabled);
        auto callScratch = (abi.ecx & 0xffffff00u) | enabled;
        const auto unit = plane();
        bool clear = true;
        if (unit) {
            const Address gate = unit + offsetof(PlaneFields, gate);
            call(0x7dc6b9, bits(bits(gate) + 0x38), gate, 0, 2);
            clear = (abi.eax & 255) == 0;
            callScratch = abi.ecx;
            if (clear)
                abi.xmm0 = 0;
        }
        if (clear) {
            callScratch = dynamics();
            calls.write(abi.user, callScratch + 0xc0, 4, abi.xmm0);
        }
        const auto step = bits(at(0x58));
        push(controller + offsetof(ControllerFields, integrationData));
        push(plane() + offsetof(PlaneFields, transform));
        push(callScratch);
        calls.write(abi.user, abi.esp, 4, step);
        call(0x7dc6e6, 0x7d8470, dynamics());
    }
};
} // namespace

BSP_REF_API void bsp_corelaw(CoreLawCtx* ctx, const CoreLawCalls* calls) {
    auto& c = *ctx;
    const auto entry = c.start, limit = c.high;
    Address pc = entry;
    while (!c.fault && pc >= c.low && pc < limit) {
        FlightStep flight{c, *calls, c.esp, c.esi, c.ebx, c.edi};
        switch (pc) {
        case 0x7db680: // Prologue and earlier CoreLaw segments.
            c.high = std::min(limit, 0x7dbf10u);
            bsp_corelaw_lifted(ctx, calls);
            c.high = limit;
            pc = c.exit_pc;
            break;
        case 0x7dbf10:
            flight.angleResponse((c.flags & 0x40) != 0);
            pc = 0x7dc08c;
            break;
        case 0x7dc08c:
            flight.parentResponse();
            pc = 0x7dc135;
            break;
        case 0x7dc135:
            flight.accumulateControl();
            pc = 0x7dc695;
            break;
        case 0x7dc205:
            flight.directionalResponse();
            pc = 0x7dc3a1;
            break;
        case 0x7dc3a1:
            flight.directionalForces();
            pc = 0x7dc4c2;
            break;
        case 0x7dc4c2:
            pc = flight.lateralForce();
            break;
        case 0x7dc68e: // Earlier ceiling branch discards its two temporaries.
            if (c.depth < 2 || c.depth > 8) {
                c.fault = 2;
                c.exit_pc = pc;
                return;
            }
            c.depth -= 2;
            std::move(c.st + 2, c.st + 2 + c.depth, c.st);
            pc = 0x7dc692;
            break;
        case 0x7dc692:
            c.xmm0 = 0;
            pc = 0x7dc695;
            break;
        case 0x7dc695:
            c.edi = flight.bits(c.esp);
            c.esp += 4;
            pc = 0x7dc696;
            break;
        case 0x7dc696:
            flight.integrate();
            pc = 0x7dc6eb;
            break;
        case 0x7dc6eb:
            flight.postIntegration();
            pc = 0x7dc80e;
            break;
        case 0x7dc80e:
            c.exit_pc = flight.finish();
            return;
        default:
            c.fault = 3;
            return;
        }
    }
    c.exit_pc = pc;
}
