// texts.h - lists and texts, text output of a scene
#pragma once
#include "../gui_common.h"
#include "common.h"

namespace gui::movcam_listbox {

// ---------------------------------------------------------------- lists and texts
struct NameNode {                    // std::list<NativeString>
    Ptr32<NameNode> next, prev;
    NativeString name;
};
struct HintTracker {
    uint8_t unknown00[8];
    uint32_t storedHints;            // +08: list: allocator, head, size
    Ptr32<NameNode> storedHintsHead;
};
static_assert(offsetof(HintTracker, storedHintsHead) == 0xC);

// was the hint of this name shown before?
inline bool __fastcall storedHintListContains(const HintTracker* self, int /*edx*/, const NativeString* name) {
    for (const NameNode* node = self->storedHintsHead->next; node != self->storedHintsHead; node = node->next) {
        NativeString copy;
        copy.length = 0;
        copy.text = nullptr;
        assignString(&copy, &node->name);
        const bool same = sameText(copy.length, copy.text, name);
        releaseString(copy);
        if (same) return true;
    }
    return false;
}

struct SensorRange { uint32_t values[8]; };
struct SensorRangeList { Ptr32<SensorRange> data; int32_t size, capacity; };

inline void __fastcall rangeListPushBack(SensorRangeList* self, int /*edx*/, const SensorRange* range) {
    if (self->size == self->capacity) {
        const int32_t doubled = static_cast<int32_t>(static_cast<uint32_t>(self->capacity) * 2);
        game::sensorGuiRangeListReserve(self, doubled > 1 ? doubled : 1);
    }
    const uint32_t place = static_cast<uint32_t>(self->size) * static_cast<uint32_t>(sizeof(SensorRange)) + addressOf(self->data);
    if (place != 0) *ptr<SensorRange>(place) = *range;
    ++self->size;
}

inline void __fastcall destructLanguageEntry(NativeString* self) {
    for (int32_t i = 3; i >= 0; --i) releaseString(self[i]);
}

// nothing but an exception frame
inline void __cdecl unknownTokenNoop() {}

// the hash map of names: 4096 chains
struct NamedEntry {
    NativeString name;
    uint8_t unknown08[0xC];
    Ptr32<NamedEntry> next;          // +14
};
static_assert(offsetof(NamedEntry, next) == 0x14);

inline NamedEntry* __fastcall findInStringMap(const Ptr32<NamedEntry>* self, int /*edx*/, const NativeString* name) {
    uint32_t hash = 0;
    const char* const characters = name->text;
    for (uint32_t i = 0; i < name->length; ++i) {
        uint8_t c = static_cast<uint8_t>(characters[i]);
        if (c >= 'A' && c <= 'Z') c += 32;
        hash = hash * 131 + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(c)));
    }
    for (NamedEntry* entry = self[hash & 0xFFF]; entry != nullptr; entry = entry->next)
        if (sameText(entry->name.length, entry->name.text, name)) return entry;
    return nullptr;
}

// ---------------------------------------------------------------- scene text output
struct SceneTextWriter {             // vtable: write(text, bytes)
    uint32_t vtable;
    uint32_t unknown04;
    int32_t indent;                  // +08
};
inline SceneTextWriter* writeString(SceneTextWriter* writer, const char* characters) { return game::sceneTextWriterWriteString(writer, characters); }
inline void endLine(SceneTextWriter* writer) { game::sceneTextWriterManipulator(writer, 0); }
inline char* numberBuffer() { return ptr<char>(game::kNumberBuffer); }
inline void writeText(SceneTextWriter* writer, const char* characters) {
    if (*characters != 0) vcall<void, 0>(writer, characters, static_cast<uint32_t>(std::strlen(characters)));
}

enum PropertyType : uint32_t { Integer, Number, Name, Flag, Enumeration, Text, Bag, Vector3, Binary, NumberArray, IntegerArray, VectorArray };
// the value of a property; which member counts depends on the type
struct SceneProperty {
    uint32_t unknown00;
    uint32_t type;                   // +04: PropertyType
    uint32_t unknown08;
    union {                          // +0C
        int32_t integer;             // Integer, Enumeration
        Vec3 vector;                 // Number (x only), Vector3
        uint8_t flag;                // Flag
        uint32_t address;            // Name: a text; Bag: the bag
    };
    uint32_t unknown18;
    Ptr32<char> text;                // +1C (Text)
    uint32_t unknown20;
    uint32_t bytes;                  // +24 (Binary)
    Ptr32<void> enumDeclaration;     // +28
};
static_assert(offsetof(SceneProperty, integer) == 0xC && offsetof(SceneProperty, text) == 0x1C);
static_assert(offsetof(SceneProperty, bytes) == 0x24 && offsetof(SceneProperty, enumDeclaration) == 0x28);

inline SceneTextWriter* __fastcall writeBoolText(SceneTextWriter* writer, int /*edx*/, uint32_t value) {
    return writeString(writer, isSet(value) ? "true" : "false");
}

// the value as text, in a static buffer unless it is a text already
inline const char* __fastcall getValueText(const SceneProperty* self) {
    char* const buffer = ptr<char>(game::kBuffer);
    const auto arrayText = [&](const char* format) {
        const uint32_t count = game::scenePropertyArrayElementCount(self);
        game::formatString512(buffer, format, count);
    };
    switch (self->type) {
    case Name: return ptr<const char>(self->address);
    case Enumeration: return game::sceneEnumDeclFindNameByValue(static_cast<void*>(self->enumDeclaration), self->integer);
    case Text: {
        const char* const value = self->text;
        return value == nullptr || *value == 0 ? "(none)" : value;
    }
    case Integer: game::formatString512(buffer, "%i", self->integer); break;
    case Number: game::formatString512(buffer, "%.2f", static_cast<double>(self->vector.x)); break;
    case Flag: return ptr<const char>(global<uint32_t>(self->flag != 0 ? game::kTrueText : game::kFalseText));
    case Bag: buffer[0] = 0; break;
    case Vector3:                                                                          // "%.2f, %.2f, %.2f"
        game::formatString512(buffer, "%.2f, %.2f, %.2f", static_cast<double>(self->vector.x), static_cast<double>(self->vector.y), static_cast<double>(self->vector.z));
        break;
    case Binary: game::formatString512(buffer, "(bin %u bytes)", self->bytes); break;
    case NumberArray: arrayText("(floatarray count=%u)"); break;
    case IntegerArray: arrayText("(intarray count=%u)"); break;
    case VectorArray: arrayText("(vec3array count=%u)"); break;
    default: break;
    }
    return buffer;
}

inline SceneTextWriter* __fastcall writeInt(SceneTextWriter* self, int /*edx*/, int32_t value) {
    game::integerToText(value, numberBuffer(), 10);                                     // _itoa
    game::sceneTextWriterWriteIndent(self);                                                        // the indent
    writeText(self, numberBuffer());
    return self;
}

// an unsigned number
inline SceneTextWriter* __fastcall writeUnsigned(SceneTextWriter* self, int /*edx*/, uint32_t value) {
    const char* const formatted = game::stringFormatStatic("%u", value);
    game::sceneTextWriterWriteIndent(self);
    if (formatted != nullptr) writeText(self, formatted);
    return self;
}

inline SceneTextWriter* __fastcall writeFloat(SceneTextWriter* self, int /*edx*/, float value) {
    game::formatString256(numberBuffer(), "%.4f", static_cast<double>(value));
    game::sceneTextWriterWriteIndent(self);
    writeText(self, numberBuffer());
    return self;
}

// std::map<std::string, SceneProperty*>, used to write the properties sorted by name
struct NamedProperty {
    LibraryString name;
    Ptr32<SceneProperty> property;
};
struct PropertyNode {
    Ptr32<PropertyNode> left, parent, right;
    NamedProperty value;             // +0C
    uint8_t colour, isEnd;           // +2C
};
static_assert(sizeof(NamedProperty) == 0x20 && offsetof(PropertyNode, value) == 0xC && offsetof(PropertyNode, isEnd) == 0x2D);
struct PropertyMap {
    uint32_t allocator;
    Ptr32<PropertyNode> head;
    uint32_t size;
};
struct PropertyIterator { Ptr32<PropertyMap> map; Ptr32<PropertyNode> node; };
struct InsertResult { PropertyIterator place; uint32_t isNew; };

struct BagNode {                     // an entry of the bag's own (unsorted) hash map
    uint32_t unknown00;
    Ptr32<char> name;
    Ptr32<SceneProperty> property;
};
struct BagIterator { uint32_t entries; Ptr32<BagNode> node; uint32_t bucket; };

inline void insertSorted(PropertyMap* map, const BagNode* from) {
    SceneProperty* const property = from->property;
    const char* name = from->name;
    if (name == nullptr) name = "";
    LibraryString key;
    NamedProperty made, argument;
    InsertResult result;
    key.makeEmpty();
    game::characterStringAssignCounted(&key, name, static_cast<uint32_t>(std::strlen(name)));
    made.name.makeEmpty();
    game::legacySboStringAssignSubstring(&made, &key, 0, 0xFFFFFFFFu);                                  // a copy of the whole string
    made.property = property;
    argument.name.makeEmpty();
    game::legacySboStringAssignSubstring(&argument, &made, 0, 0xFFFFFFFFu);
    argument.property = made.property;
    game::scenePropertyTreeInsertUnique(map, &result, &argument);
    argument.name.destroy();
    made.name.destroy();
    key.destroy();
}

// writes " {", the properties sorted by name (bags inside bags by itself), "}"
inline void __fastcall writeTextBlock(void* self, int /*edx*/, SceneTextWriter* writer) {
    endLine(writeString(writer, " {"));                                          // a space and an opening brace
    BagIterator from;
    from.entries = addressOf(self) + 4;
    game::scenePropertyBagIteratorBegin(&from);
    PropertyMap sorted;
    sorted.head = game::makePropertyHead(&sorted);
    sorted.head->isEnd = 1;
    sorted.head->parent = sorted.head;
    sorted.head->left = sorted.head;
    sorted.head->right = sorted.head;
    sorted.size = 0;
    while (from.node != nullptr) {
        insertSorted(&sorted, from.node);
        game::scenePropertyBagIteratorNext(&from);
    }
    ++writer->indent;
    PropertyIterator at = {&sorted, sorted.head->left};
    while (at.node != sorted.head) {
        SceneProperty* const property = at.node->value.property;
        const char* const name = at.node->value.name.characters();
        if (property->type == Bag) {
            writeString(writeString(writeString(writer, "\""), name), "\"");
            game::scenePropertyBagWriteTextBlock(ptr<void>(property->address), writer);
        } else {
            game::scenePropertyWriteText(self, name, property, writer);
        }
        game::nextProperty(&at);
    }
    if (writer->indent != 0) --writer->indent;
    endLine(writeString(writer, "}"));                                          // a closing brace
    PropertyIterator scratch;
    PropertyNode* const head = sorted.head;
    game::eraseProperties(&sorted, &scratch, &sorted, static_cast<PropertyNode*>(head->left), &sorted, head);      // erase all
    freeMemory(sorted.head);
}

}  // namespace gui::movcam_listbox
