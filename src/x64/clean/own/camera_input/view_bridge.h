#pragma once
#include "camera_owner/view.h"

namespace camera_input {
struct LimitShell { float leftmost, rightmost, lowest, highest; };
struct MoverShell {
    std::uint8_t scene[448];
    float shake, maximum, minimum;
    std::uint8_t effects[236];
    MoverPose::Matrix aim;
    std::uint8_t view[140];
};
struct ModeShell {
    MoverShell base;
    std::uint8_t angles[28];
    float slide, distance, offset;
};

MoverPose& mover(void* camera);
MoverPose& mode(void* camera);
void beginMover(void* camera);
void endMover(void* camera);
void publish(void* camera);
void takeMatrix(void* camera);
// Around the exe's own code for a camera: the owner (if there is one) writes its words into the camera, and takes them again.
void lend(void* camera);
void takeBack(void* camera);
}
