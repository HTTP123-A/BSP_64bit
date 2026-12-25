// key_binding_test.cpp - bindings of a damaged or edited profile: a key that no keyboard has, a device class that does not exist. input/devices.cpp.
// the 64-bit state of a device lies at 4 GB, where AddressSanitizer has its own memory: the checked std::array answers instead
// flags: -fno-sanitize=address -D_GLIBCXX_ASSERTIONS
#include "guest_test.h"
#include "../../own/native64/twin.cpp"
#include "../../own/input/devices.cpp"
template <class T> static T* at(u32 a) { return reinterpret_cast<T*>(uintptr_t(a)); }
TEST("a key outside the keyboard is not down") {
    auto* keyboard = at<input::Keyboard>(block(0x400)); for (const u32 key : {256u, 100000u, 0xFFFFFFFFu, 0x80000000u}) CHECK(!input::keyDown(keyboard, key));
}
TEST("a device class that does not exist has no device") {
    auto* devices = at<input::InputDevices>(block(sizeof(input::InputDevices))); for (const s32 c : {-2, -1, 3, 77, 2147483647}) CHECK(input::activeDevice(devices, c, 0) == nullptr);
}
