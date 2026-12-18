// Flight trace (08/12, coordinator: data for the control analysis by Gemini): one CSV per missile / torpedo, one row per tick
// the C++ sees (native step or the shadow's dry-run), switched on by bsp_ultra.ini [msl] flight_trace=1.
//   <dir>\<class>_<id>.csv   columns: time,dt,phase,pos_x,pos_y,pos_z,vel_x,vel_y,vel_z,fwd_x,fwd_y,fwd_z,
//                                     target_x,target_y,target_z,angle_err_deg,turn_rate_applied
//   vel: position change / dt since the previous row; fwd: the entity's facing from GetRotation (pitch x, yaw y, degrees);
//   angle_err_deg: angle between fwd and the line to the target (empty without a target); turn_rate_applied: change of
//   fwd per second since the previous row, deg/s (what the engine actually did with the turn commands).
// Diagnostics only: nothing here feeds back into the game. Limits: maxRows per file, maxFiles per Lua state.
#pragma once
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <string>
#include "msl_step.h"

namespace msl {

struct FlightTrace {
    bool on = false;
    std::string dir = "flight_trace";
    uint32_t maxRows = 20000, maxFiles = 400, files = 0, rowsTotal = 0;
    struct Track {
        bool used = false, hasFwd = false;
        double key = 0, last = 0;
        int cls = 0;
        Vec3 pos{}, fwd{};
        std::FILE* f = nullptr;
        uint32_t n = 0;
    };
    Track t[64];

    ~FlightTrace() { CloseAll(); }
    void CloseAll() {
        for (auto& x : t) { if (x.f) std::fclose(x.f); x = Track{}; }
    }
    void Reset() { CloseAll(); files = 0; }

    static double Dot(const Vec3& a, const Vec3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
    static double Len(const Vec3& a) { return std::sqrt(Dot(a, a)); }
    static double AngleDeg(const Vec3& a, const Vec3& b) {   // between two vectors, degrees
        const double la = Len(a), lb = Len(b);
        if (la < 1e-9 || lb < 1e-9) return 0;
        double c = Dot(a, b) / (la * lb);
        if (c > 1) c = 1;
        if (c < -1) c = -1;
        return std::acos(c) * 57.29577951308232;
    }
    // facing from GetRotation: pitch x (positive = nose down, as luaAamVector reads it), yaw y, degrees
    static Vec3 Facing(double rotX, double rotY) {
        const double yaw = rotY * 0.017453292519943295, pitch = -rotX * 0.017453292519943295;
        return Vec3{std::sin(yaw) * std::cos(pitch), std::sin(pitch), std::cos(yaw) * std::cos(pitch)};
    }

    Track* Get(double key, int cls, double now) {
        Track* freeT = nullptr;
        Track* oldest = nullptr;
        for (auto& x : t) {
            if (x.used && x.key == key && x.cls == cls) {
                if (now + 1.0 < x.last) { if (x.f) std::fclose(x.f); x = Track{}; break; }   // game time went back
                return &x;
            }
            if (x.used && now - x.last > 5) { if (x.f) std::fclose(x.f); x = Track{}; }   // gone
            if (!x.used) { if (!freeT) freeT = &x; }
            else if (!oldest || x.last < oldest->last) oldest = &x;
        }
        Track* s = freeT ? freeT : oldest;
        if (!s) return nullptr;
        if (s->f) std::fclose(s->f);
        *s = Track{};
        s->used = true; s->key = key; s->cls = cls; s->last = now;
        if (files >= maxFiles) return s;   // tracked, not written
        std::error_code ec;
        std::filesystem::create_directories(dir, ec);
        char name[96];
        std::snprintf(name, sizeof name, "/%d_%.0f.csv", cls, key);
#ifdef _MSC_VER
        if (fopen_s(&s->f, (dir + name).c_str(), "a") != 0) s->f = nullptr;
#else
        s->f = std::fopen((dir + name).c_str(), "a");
#endif
        if (s->f) {
            ++files;
            std::fputs("time,dt,phase,pos_x,pos_y,pos_z,vel_x,vel_y,vel_z,fwd_x,fwd_y,fwd_z,target_x,target_y,target_z,angle_err_deg,turn_rate_applied\n", s->f);
        }
        return s;
    }

    void Row(double key, int cls, double now, const char* phase, const Vec3& pos, const Vec3& fwd, bool hasTarget, const Vec3& target) {
        if (!on) return;
        Track* r = Get(key, cls, now);
        if (!r) return;
        const double dt = r->n ? now - r->last : 0;
        Vec3 vel{};
        if (r->n && dt > 1e-6) vel = Vec3{(pos.x - r->pos.x) / dt, (pos.y - r->pos.y) / dt, (pos.z - r->pos.z) / dt};
        if (r->f && r->n < maxRows) {
            char err[32] = "", turn[32] = "", tgt[96] = ",,";
            if (hasTarget) {
                std::snprintf(tgt, sizeof tgt, "%.3f,%.3f,%.3f", target.x, target.y, target.z);
                std::snprintf(err, sizeof err, "%.3f", AngleDeg(fwd, Vec3{target.x - pos.x, target.y - pos.y, target.z - pos.z}));
            }
            if (r->hasFwd && dt > 1e-6) std::snprintf(turn, sizeof turn, "%.3f", AngleDeg(r->fwd, fwd) / dt);
            std::fprintf(r->f, "%.4f,%.4f,%s,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.5f,%.5f,%.5f,%s,%s,%s\n", now, dt, phase, pos.x, pos.y, pos.z,
                         vel.x, vel.y, vel.z, fwd.x, fwd.y, fwd.z, tgt, err, turn);
            if ((r->n & 31) == 31) std::fflush(r->f);
            ++rowsTotal;
        }
        r->last = now; r->pos = pos; r->fwd = fwd; r->hasFwd = true;
        ++r->n;
    }
};

}  // namespace msl
