// stream_slots.h - the functions in the class table of every stream of the game (in memory, a file, part of an archive).
#pragma once

namespace game::stream {
enum Slot {
    kDelete = 0,
    kIsOfType = 3,                                                        // (class number)
    kSeek = 7,                                                            // (offset: low word, high word; from where)
    kRead = 9,                                                            // (to, bytes, where the number of bytes really read goes; may be null)
    kWrite = 10,                                                          // (from, bytes, where the number of bytes really written goes)
    kSize = 12,
    kReadFloat = 17,                                                      // (where the number of bytes read goes)
    kWriteWord = 21, kWriteFloat = 22,                                    // (value, where the number of bytes written goes)
};
enum From { kFromStart = 0 };
}  // namespace game::stream
