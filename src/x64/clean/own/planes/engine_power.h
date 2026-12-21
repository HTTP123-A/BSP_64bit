#pragma once
#include <cmath>

namespace game::planes {
struct EnginePower {
    float throttle, target, speed, speedWanted, speedRate;
    float throttleRate, changeDelay;
    void *engineSound, *sirenSound, *windSound, *roarSound;

    void restart(float power) {
        throttle = target = speed = speedWanted = power;
    }

    template<class Round>
    float step(Round round, float lever, float rate, float seconds) {
        target = lever;
        const float distance = float(round(double(rate) * seconds));
        if (distance > std::fabs(target - throttle)) throttle = target;
        else throttle += target > throttle ? distance : -distance;

        speedWanted = throttle;
        const double push = round(round(double(speedWanted) - speed) * 0.8f);
        speedRate = float(round(round(push * seconds) + speedRate));
        if (speedRate < -1.6f) speedRate = -1.6f;
        else if (speedRate > 1.6f) speedRate = 1.6f;
        const float limit = float(round(round(double(speedWanted) - speed) * 3));
        if (speedWanted > speed ? speedRate > limit : speedRate < limit) speedRate = limit;
        speed = float(round(double(speed) + round(double(seconds) * speedRate)));
        const float load = float(round(round(double(speedRate) * 2.7f) + 0.5));
        return load < 0 ? 0 : load > 1 ? 1 : load;
    }
};
void publishEngineDelay(void* component);
void acceptEngineDelay(void* component);
void startEngineSound(void* component);
void restartPower(void* component, float power);
}
