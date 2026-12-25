// string_lists.cpp - arrays, tables, vectors, lists and sets of strings. The containers themselves: own/shared/containers.h.
#include "own/text/string_lists.h"
#include "own/text/list_places.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace text {
void copyStrings(StringArray* to, const StringArray* from) {
    to->resize(0);
    to->reserve(from->count);
    for (s32 i = 0; i < from->count; ++i) to->append((*from)[i]);
}
namespace {
constexpr char kModule[] = "text_string_lists";

// ---- the game's own array {strings, count, room}
void reserve(StringArray* a, s32 room) { a->reserve(room); }
void append(StringArray* a, const String* s) { a->append(*s); }
StringArray* copyArray(StringArray* a, const StringArray* from) { copyStrings(a, from); return a; }
s32 indexOf(const StringArray* a, const String* name) {                   // without case; -1 = not there
    for (s32 i = 0; i < a->reach(); ++i) if (sameName((*a)[i], *name)) return i;
    return -1;
}
void removeAt(StringArray* a, s32 index) {                                // the last one takes its place; -1 = nothing to remove
    if (index < 0 || index >= a->count) return;
    String& last = (*a)[a->count - 1];
    (*a)[index].assign(last);
    last.destroy();
    --a->count;
}
String* cellAt(StringArray* a, s32 index) {                               // makes the array long enough for the index
    while (a->count <= index) a->append({});
    return a->place(index);
}

// ---- a table: an array of such arrays
void reserveRows(StringTable* t, s32 room) { t->reserve(room); }
void resizeRows(StringTable* t, s32 count) { t->resize(count); }
void appendRow(StringTable* t, const StringArray* row) { t->append(*row); }
StringArray* rowAt(StringTable* t, s32 index) {
    while (t->count <= index) {
        StringArray nothing{};
        t->append(nothing);
        nothing.destroy();                                                // gives back no memory, but the game asks
    }
    return t->place(index);
}

// ---- std::vector
s32 sizeOf(const StringVector* v) { return v->size(); }
struct Binding { u32 words[2]; };                                         // ? an entry of the page with the key bindings
Binding* bindingAt(const Vector<Binding>* v, u32 index) {
    if (index >= static_cast<u32>(v->size())) complain();
    return elementAt(v->first, static_cast<s32>(index));
}
void destroyVector(StringVector* v) {
    if (v->first) v->destroy();
    v->construct();
}
StringVector* assignVector(StringVector* v, const StringVector* from) {
    if (v == from) return v;
    const s32 wanted = from->size(), before = v->size();
    if (wanted > v->capacity()) {                                         // a new block, the old strings go first
        destroyVector(v);
        String* block = allocateArray<String>(wanted);
        setRef(v->first, block);
        v->last = v->first;
        setRef(v->limit, block + wanted);
    }
    const s32 common = std::min(v->size(), wanted);
    for (s32 i = 0; i < common; ++i) (*v)[i].assign((*from)[i]);
    for (s32 i = common; i < wanted; ++i) (*v)[i].construct((*from)[i]);
    if (common == wanted) for (s32 i = wanted; i < before; ++i) (*v)[i].destroy();
    v->last = v->first;
    v->last.address += static_cast<u32>(wanted) * sizeof(String);
    return v;
}

// ---- std::list
void clearList(StringList* l) { l->clear(); }
void destroyList(StringList* l) { l->destroy(); }
StringList* constructCopy(StringList* l, const StringList* from) { return copyOf(l, from); }
ListPlace<String>* erase(StringList* l, ListPlace<String>* next, StringList* listOfNode, StringList::Node* node) { return eraseAt(l, next, listOfNode, node); }
void clearNetworkNames(NetworkNames* l) { l->clear(); }
NetworkNames* copyNetworkNames(NetworkNames* l, const NetworkNames* from) { return copyOf(l, from); }
ListPlace<NetworkName>* eraseNetworkName(NetworkNames* l, ListPlace<NetworkName>* next, NetworkNames* listOfNode, NetworkNames::Node* node) { return eraseAt(l, next, listOfNode, node); }
String* takeFirst(StringList* l, String* out) {
    out->construct();
    if (l->isEmpty()) {                                                   // the game read a string out of the head of the ring
        complain();
        return out;
    }
    StringList::Node* first = l->head->next.get();
    out->assign(first->value);
    l->erase(first);
    return out;
}

// ---- std::set, names without case
TreePlace<String>* find(Tree<String>* set, TreePlace<String>* out, const String* name) {
    setRef(out->tree, set);
    setRef(out->node, set->find(*name, NameOrder()));
    return out;
}
template <class T> using Node = typename Tree<T>::Node;
Node<String>* constructNode(Node<String>* node, u32 left, u32 parent, u32 right, const String* name, u8 black) {
    node->left.address = left;
    node->parent.address = parent;
    node->right.address = right;
    node->value.construct(*name);
    node->black = black;
    node->isEnd = 0;
    return node;
}

x32::Rep rows[] = {
    MENU_ROW(exe::fn::stringArray::reserve, reserve),
    MENU_ROW(exe::fn::stringArray::append, append),
    MENU_ROW(exe::fn::other::BSP_NativeStringVector_CopyContents, copyArray),
    MENU_ROW(exe::fn::other::BSP_NativeStringVector_FindCaseInsensitive, indexOf),
    MENU_ROW(exe::fn::other::BSP_NativeStringPairArray_RemoveSwapLast, removeAt),
    MENU_ROW(exe::fn::scene::NativeStringVector_GrowToIndex, cellAt),
    MENU_ROW(exe::fn::other::BSP_StringTableRows_Reserve, reserveRows),
    MENU_ROW(exe::fn::stringTableRows::resize, resizeRows),
    MENU_ROW(exe::fn::other::BSP_NativeStringVectorArray_PushBack, appendRow),
    MENU_ROW(exe::fn::scene::NativeStringVectorArray_GrowToIndex, rowAt),
    MENU_ROW(exe::fn::other::BSP_NativeStringVector_Size, sizeOf),
    MENU_ROW(exe::fn::text::bindingAt, bindingAt),
    MENU_ROW(exe::fn::other::BSP_NativeStringVector_DestroyStorage, destroyVector),
    MENU_ROW(exe::fn::other::BSP_StringVector_Assign, assignVector),
    MENU_ROW(exe::fn::other::BSP_PooledStringList_ClearStorage, clearList),
    MENU_ROW(exe::fn::text::clearNetworkNames, clearNetworkNames),
    MENU_ROW(exe::fn::text::destroyList, destroyList),
    MENU_ROW(exe::fn::other::BSP_PooledStringList_CopyConstruct, constructCopy),
    MENU_ROW(exe::fn::text::copyNetworkNames, copyNetworkNames),
    MENU_ROW(exe::fn::text::eraseFromNameList, erase),
    MENU_ROW(exe::fn::text::eraseFromNetworkNames, eraseNetworkName),
    MENU_ROW(exe::fn::other::BSP_PooledStringList_PopFront, takeFirst),
    MENU_ROW(exe::fn::other::BSP_NativeStringSet_Find, find),
    MENU_ROW(exe::fn::text::constructNameNode, constructNode),
};
const bool installed = install(rows);
}  // namespace
}  // namespace text
extern "C" const x32::Fn k3a_00426520 = game::entryOf<x32::CC_THISCALL, &::text::reserve>(); extern "C" void k3_00426520(x32::Cpu& c) { k3a_00426520(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CDC20 = game::entryOf<x32::CC_THISCALL, &::text::append>(); extern "C" void k3_004CDC20(x32::Cpu& c) { k3a_004CDC20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00543E50 = game::entryOf<x32::CC_THISCALL, &::text::copyArray>(); extern "C" void k3_00543E50(x32::Cpu& c) { k3a_00543E50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005EFBA0 = game::entryOf<x32::CC_THISCALL, &::text::indexOf>(); extern "C" void k3_005EFBA0(x32::Cpu& c) { k3a_005EFBA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005F1930 = game::entryOf<x32::CC_THISCALL, &::text::removeAt>(); extern "C" void k3_005F1930(x32::Cpu& c) { k3a_005F1930(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B80C70 = game::entryOf<x32::CC_THISCALL, &::text::reserveRows>(); extern "C" void k3_00B80C70(x32::Cpu& c) { k3a_00B80C70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00427AC0 = game::entryOf<x32::CC_THISCALL, &::text::sizeOf>(); extern "C" void k3_00427AC0(x32::Cpu& c) { k3a_00427AC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00427AE0 = game::entryOf<x32::CC_THISCALL, &::text::bindingAt>(); extern "C" void k3_00427AE0(x32::Cpu& c) { k3a_00427AE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00506C80 = game::entryOf<x32::CC_THISCALL, &::text::assignVector>(); extern "C" void k3_00506C80(x32::Cpu& c) { k3a_00506C80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D05E0 = game::entryOf<x32::CC_THISCALL, &::text::clearList>(); extern "C" void k3_004D05E0(x32::Cpu& c) { k3a_004D05E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00774050 = game::entryOf<x32::CC_THISCALL, &::text::clearNetworkNames>(); extern "C" void k3_00774050(x32::Cpu& c) { k3a_00774050(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D48A0 = game::entryOf<x32::CC_THISCALL, &::text::constructCopy>(); extern "C" void k3_004D48A0(x32::Cpu& c) { k3a_004D48A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007750E0 = game::entryOf<x32::CC_THISCALL, &::text::copyNetworkNames>(); extern "C" void k3_007750E0(x32::Cpu& c) { k3a_007750E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D0990 = game::entryOf<x32::CC_THISCALL, &::text::erase>(); extern "C" void k3_004D0990(x32::Cpu& c) { k3a_004D0990(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00773FD0 = game::entryOf<x32::CC_THISCALL, &::text::eraseNetworkName>(); extern "C" void k3_00773FD0(x32::Cpu& c) { k3a_00773FD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00557A90 = game::entryOf<x32::CC_THISCALL, &::text::takeFirst>(); extern "C" void k3_00557A90(x32::Cpu& c) { k3a_00557A90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C7F10 = game::entryOf<x32::CC_THISCALL, &::text::find>(); extern "C" void k3_004C7F10(x32::Cpu& c) { k3a_004C7F10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C95D0 = game::entryOf<x32::CC_THISCALL, &::text::constructNode>(); extern "C" void k3_004C95D0(x32::Cpu& c) { k3a_004C95D0(c); }   // K3 direct target
