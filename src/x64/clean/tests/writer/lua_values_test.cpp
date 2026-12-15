// lua_values_test.cpp - the functions of LuaObject and LuaReader on values of a real Lua state.
// Kinds of arguments:  o any value   t a table   f the call frame   w the owner of the state   E an object that is empty or holds a value   O object to be made   S text to be made   2 3 4 numbers to be made
//   v numbers given   i integer   n float   b yes/no   c text   N string of the game   p pointer   F a byte to be set   k key of a reader   R reader on a table   U memory for a reader   P a table by value
// Result: b yes/no   i integer   s text   p pointer   - nothing   ^ a value was pushed
#include "script_world.h"

namespace test {
namespace {
const char* const kWords[] = {"a", "b", "a.b", "a.b.3.c", "", "a..b", "x.y", "1", "a.b.1", "0", "a.b.0", "a.", ".a", "Name", "two words", "2", "a.b.3", "z.1", "x"};
const char* const kTables[] = {
    "{a = {b = {3, 4, {c = 5}}}, x = 7, Name = 'Yamato'}", "{1.5, -2, 3}", "{1, 2, 3, 4}", "{1, 2, 3, 4, 5}", "{}", "{x = {y = {1, 'two'}}, z = {0.25}, ['1'] = 'text key', [0] = 'zero', b = true}",
    "{[0] = {5}, [2] = true, a = {b = {[0] = 'null'}}}", "{'9', '8.5', 'x', 4}", "{{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}, {13, 14, 15, 16}}", "{a = {1, 2, 3, 4}, b = 2.75, x = '12'}"};
const char* const kShow = R"L(
function before(a, b) a = tostring(a); b = tostring(b)                     -- not a < b: that asks the C library for its language, which nobody has set here
  for i = 1, #a do local x, y = string.byte(a, i), string.byte(b, i) or 0; if x ~= y then return x < y end end; return #a < #b end
function show(v, d) local t = type(v); d = d or 0
  if t == "table" then if d > 4 then return "deep" end; local k = {}; for i in pairs(v) do k[#k + 1] = i end
    table.sort(k, before); local s = "{"
    for _, i in ipairs(k) do s = s .. " " .. type(i) .. tostring(i) .. "= " .. show(v[i], d + 1) end; return s .. " }" end
  if t == "number" then return string.format("%.7g", v) end; if t == "userdata" or t == "function" then return t end; return t .. ":" .. tostring(v) end
)L";
template <size_t N> const char* oneOf(Random& random, const char* const (&list)[N]) { return list[random.below(static_cast<s32>(N))]; }
u32 fast(u32 function, u32 self, u32 second = 0, std::initializer_list<Word> stack = {}) { return callRegisters(function, self, second, stack); }
std::string someValue(Random& random) {
    switch (random.below(8)) {
        case 0: return "nil";
        case 1: return say("%d", random.below(2000) - 1000);
        case 2: return say("%.4f", random.number(-900, 900));
        case 3: return random.chance(50) ? "true" : "false";
        case 4: return say("'%s'", oneOf(random, kWords));
        case 5: return "'12.75'";
        case 6: return "show";
        default: return oneOf(random, kTables);
    }
}
int top() { return static_cast<int>(fast(lua::kTop, state)); }
std::string shown(int index) {                                            // the value at a place of the stack
    fast(0xA67570, state, static_cast<u32>(index));
    const int at = top();
    fast(0xA67A50, state, fileText("show"));
    fast(0xA67C20, state, lua::kGlobals);
    fast(0xA67570, state, static_cast<u32>(at));
    const u32 failed = fast(lua::kCall, state, 1, {1, 0}), text = fast(lua::kToText, state, static_cast<u32>(-1), {0});
    std::string s = (failed ? " error " : " ") + std::string(text ? x32::gp<char>(text) : "?");
    fast(lua::kSetTop, state, static_cast<u32>(at - 1));
    return s;
}

struct Member { u32 address; const char *name, *kinds; char result; };    // the first kind is the object in ecx
const Member kMembers[] = {
    {0xB65F80, "GetType", "o", 'i'}, {0xB65FB0, "IsNil", "o", 'b'}, {0xB66050, "IsNumber", "o", 'b'}, {0xB660A0, "IsString", "o", 'b'}, {0xB660F0, "EqualsCString", "oc", 'b'}, {0xB66160, "IsLightUserdata", "o", 'b'},
    {0xB661B0, "IsTable", "o", 'b'}, {0xB66200, "IsFunction", "o", 'b'}, {0xB66250, "GetBoolean", "o", 'b'}, {0xB66290, "GetInteger", "o", 'i'}, {0xB662B0, "GetString", "o", 's'}, {0xB662D0, "ToUserdata", "o", 'p'},
    {0xB662E0, "ToPointer", "o", 'p'}, {0xB663D0, "PushValue", "o", '^'}, {0xB66400, "ResultCount", "f", 'i'}, {0xB66430, "PushNil", "f", '^'}, {0xB66450, "PushBoolean", "fb", '^'}, {0xB66480, "PushFloat", "fn", '^'},
    {0xB664B0, "PushInteger", "fi", '^'}, {0xB664E0, "SetNilAtIndex", "ti", '-'}, {0xB66530, "SetBooleanAtIndex", "tib", '-'}, {0xB66580, "SetNumericElement", "tin", '-'}, {0xB665D0, "SetIntegerAtIndex", "tii", '-'},
    {0xB66620, "SetLightUserdataAtIndex", "tip", '-'}, {0xB66670, "SetNewTableAtIndex", "ti", '-'}, {0xB666C0, "SetObjectAtIndex", "tio", '-'}, {0xB66740, "SetStringAtIndex", "tic", '-'}, {0xB66A60, "IsInteger", "o", 'b'},
    {0xB672B0, "PushNativeString", "fN", '^'}, {0xB672F0, "SetLStringAtIndex", "tiN", '-'}, {0xB67350, "SetNil", "tN", '-'}, {0xB673A0, "SetBoolean", "tNb", '-'}, {0xB67400, "SetNumberField", "tNn", '-'},
    {0xB67460, "SetNativeStringInteger", "tNi", '-'}, {0xB674C0, "SetStringField", "tNN", '-'}, {0xB67530, "SetLightUserdata", "tNp", '-'}, {0xB67580, "SetNewTable", "tN", '-'}, {0xB675D0, "SetObject", "tNo", '-'},
    {0xB67630, "SetString", "tcN", '-'}, {0xB67080, "IterateFirst", "tEE", '-'}, {0xB67690, "Assign", "Eo", '-'}, {0xB677E0, "ArgumentAt", "tOi", '-'}, {0xB67910, "GetByLiteral", "tOc", '-'}, {0xB67980, "GetGlobals", "wO", '-'},
    {0xB679B0, "OpenCallFrame", "wO", '-'}, {0xB679F0, "GetVector2", "t2", '-'}, {0xB67A80, "GetVector3", "t3", '-'}, {0xB67C40, "GetFloat4", "t4", '-'}, {0xB67D40, "GetVector4OrDefault", "o4v", 'p'},
    {0xB680A0, "GetVector3OrDefault", "o3v", '-'}, {0xB685C0, "ConstructStringOrDefault", "oSc", '-'}, {0xB68630, "ToDisplayString", "oS", '-'}, {0xB69130, "ToShortDisplayString", "oS", '-'}, {0xB68D70, "ResolveDotPath", "tONF", '-'},
    {0x4425C0, "Reader construct", "UP", '-'}, {0x90E920, "Holder construct", "UP", '-'}, {0xBD8E20, "Reader enterKey", "Rk", '-'}, {0xBD7A20, "Reader leaveKey", "R", '-'}, {0xBD5EB0, "Reader hasKey", "Rk", 'b'},
    {0xBD6300, "SetNewTableNamed", "tk", '-'}, {0xBD8EC0, "Writer enterNewTable", "Rk", '-'}};

struct Member_ {                                                          // one call with everything it needs
    const Member& member;
    Random& random;
    u32 owner, frame;
    std::vector<u32> places, words;                                       // where each argument lies; the words handed over
    std::vector<u32> held;                                                // LuaObjects to give back
    int arguments = 0;

    Member_(const Member& m, World& world, Random& r) : member(m), random(r), owner(addressOf(world.game) + 0x1A0C), frame(addressOf(fresh<u8>(0x20))) {
        run(kShow);
        std::string values = "return ";
        for (const char* p = m.kinds; *p; ++p) if (std::strchr("otEPR", *p)) { values += (arguments++ ? ", " : "") + (*p == 'o' || *p == 'E' ? someValue(r) : std::string(oneOf(r, kTables))); }
        if (arguments) { fast(lua::kLoadText, state, fileText(values)); fast(lua::kCall, state, 0, {static_cast<u32>(arguments), 0}); }
        call(0xB679B0, x32::gp<void>(owner), {frame});
        int number = 0;
        for (const char* p = m.kinds; *p; ++p) add(*p, number);
    }
    void hold(u32 at, int number) { call(0xB677E0, x32::gp<void>(frame), {at, static_cast<u32>(number)}); held.push_back(at); }
    void add(char kind, int& number) {
        const u32 at = addressOf(fresh<u8>(0x100));
        places.push_back(at);
        u32 word = at;
        switch (kind) {
            case 'f': word = frame; break;
            case 'w': word = owner; break;
            case 'o': case 't': hold(at, ++number); break;
            case 'E': ++number; if (random.chance(50)) hold(at, number); else held.push_back(at); break;
            case 'O': held.push_back(at); std::memset(x32::gp(at), 0xCD, 0x20); break;
            case 'S': case '2': case '3': case '4': case 'F': case 'U': std::memset(x32::gp(at), 0xCD, 0x20); break;
            case 'v': for (u32 k = 0; k < 4; ++k) x32::m32(at + 4 * k) = std::bit_cast<u32>(random.number(-9, 9)); break;
            case 'i': word = static_cast<u32>(random.chance(80) ? random.below(6) : random.below(2000) - 1000); break;
            case 'n': word = std::bit_cast<u32>(random.number(-900, 900)); break;
            case 'b': word = random.chance(50); break;
            case 'p': word = 0x01261234; break;
            case 'c': word = fileText(oneOf(random, kWords)); break;
            case 'N': { const char* const text = oneOf(random, kWords); x32::m32(at) = static_cast<u32>(std::strlen(text)); x32::m32(at + 4) = *text ? fileText(text) : 0; break; }
            case 'k': {
                const int form = random.below(3);
                words.push_back(static_cast<u32>(form));
                word = form == 0 ? fileText(oneOf(random, kWords)) : form == 1 ? static_cast<u32>(random.below(4)) : std::bit_cast<u32>(static_cast<float>(random.below(4)) + 0.25f);
                break; }
            case 'R': {
                hold(at + 0x40, ++number);
                x32::m32(at) = 0xCE44FC;
                call(0x442220, x32::gp<void>(at + 4), {at + 0x40});
                break; }
            case 'P': {                                                   // it has to lie where it is listed: the call copies the words, so it must not be listed
                hold(at, ++number);
                held.pop_back();
                fast(0xB66DE0, owner, 0, {at, x32::m32(at + 8), 0});
                x32::m8(at + 0x10) = 0;
                for (u32 k = 0; k < 5; ++k) words.push_back(x32::m32(at + 4 * k));
                return; }
        }
        words.push_back(word);
    }
    std::string told(Run& r, int before) {
        std::string s = say("top %+d", top() - before);
        switch (member.result) {
            case 'b': s += say(" = %d", r.result & 1); break;
            case 'i': s += say(" = %d", static_cast<int>(r.result)); break;
            case 's': s += say(" = %s", r.result ? x32::gp<char>(r.result) : "null"); break;
            case 'p': s += r.result ? " pointer" : " null"; break;
            case '^': s += shown(-1); fast(lua::kSetTop, state, static_cast<u32>(-2)); break;
        }
        for (size_t i = 0; member.kinds[i]; ++i) s += about_(member.kinds[i], places[i]);
        u32 listed = 0;
        for (u32 i = 0; i < 50; ++i) listed += x32::m32(owner + 0x14 + 24 * i + 20);
        return s + say(" ; places %u listed %u", x32::m32(owner + 0x4C4), listed);
    }
    static std::string object(u32 at) { return say(" object(%u %d %u)", x32::m32(at + 4), x32::m32(at + 4) ? static_cast<int>(x32::m32(at + 8)) : 0, x32::m32(at + 4) ? x32::m8(at + 0x10) : 0) + (x32::m32(at + 4) == 2 ? shown(static_cast<int>(x32::m32(at + 8))) : ""); }
    static std::string about_(char kind, u32 at) {
        std::string s;
        switch (kind) {
            case 't': return shown(static_cast<int>(x32::m32(at + 8)));
            case 'E': case 'O': return object(at);
            case 'S': return " '" + std::string(x32::gp<String>(at)->view()) + "'";
            case '2': case '3': case '4': for (int k = 0; k < kind - '0'; ++k) s += about(std::bit_cast<float>(x32::m32(at + 4 * static_cast<u32>(k)))); return s;
            case 'F': return say(" found %u", x32::m8(at));
            case 'U': case 'R':
                s = say(" table %X:", x32::m32(at));
                for (u32 o = x32::m32(at + 8); o != x32::m32(at + 12); o += 20) s += object(o);
                return s;
        }
        return s;
    }
};
void members() {
    for (const Member& m : kMembers) compare(m.name, m.address, 300, [&](Run& r, Random& random) {
        World world(random);
        newState(world);
        Member_ one(m, world, random);
        const int before = top();
        const auto at = one.words.begin();
        std::vector<u32> w(at, one.words.end());
        switch (w.size()) {
            case 1: r(m.address, w[0]); break;
            case 2: r(m.address, w[0], {w[1]}); break;
            case 3: r(m.address, w[0], {w[1], w[2]}); break;
            case 4: r(m.address, w[0], {w[1], w[2], w[3]}); break;
            default: r(m.address, w[0], {w[1], w[2], w[3], w[4], w[5]}); break;
        }
        std::string s = one.told(r, before);
        for (size_t i = one.held.size(); i-- > 0;) if (x32::m32(one.held[i] + 4)) call(0xB67700, x32::gp<void>(one.held[i]));
        return s + say(" end %d", top());
    });
}

// variables of every kind, filled from Lua or from a default
std::string variable(u32 at, u32 kind) {
    if (kind == 0) return " '" + std::string(x32::gp<String>(at)->view()) + "'";
    std::string s;
    const bool isText = kind == 1 || kind == 3 || kind == 4 || kind == 10;
    for (u32 i = 0; i < 17; ++i) s += isText ? say(" %X", x32::m32(at + 4 * i)) : about(std::bit_cast<float>(x32::m32(at + 4 * i)));
    return s;
}
void colour(Cpu& c) { c.eax = 0xC0000000 + (c.ecx & 0xFF); c.esp += 4; }
void colourOfTable(Cpu& c) { c.eax = 0xD0D0D0D0; c.esp += 4; }
void variables() {
    const auto prepared = [](Random& random, u32& kind) {
        kind = static_cast<u32>(random.below(11));
        const u32 at = addressOf(fresh<u8>(0x80));
        if (kind != 0) for (u32 i = 0; i < 17; ++i) x32::m32(at + 4 * i) = std::bit_cast<u32>(1.5f);
        else x32::gp<String>(at)->construct(random.chance(50) ? "before" : "");
        return at;
    };
    const auto value = [](World& world, Random& random, u32 kind) {
        const char* const numbers[] = {"{1, 2, 3, 4}", "{{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}, {13, 14, 15, 16}}", "{}", "{'7', 8.25}"};
        x32::m32(0x109CED4) = hostFunction(colour);
        x32::m32(0x109CED8) = hostFunction(colourOfTable);
        const bool isTable = kind >= 5 && kind <= 8;
        const std::string v = isTable || (kind == 4 && random.chance(50)) ? (kind == 7 ? std::string(numbers[1]) : std::string(oneOf(random, numbers))) : kind == 10 ? say("'%d'", random.below(900)) : random.chance(80) ? say("%d", random.below(300)) : someValue(random);
        run(say("x = {a = %s, [3] = %s}", v.c_str(), v.c_str()));
        u32* object = fresh<u32>(5);
        fast(0xA67A50, state, fileText("x")); fast(0xA67C20, state, lua::kGlobals);
        object[0] = addressOf(world.game) + 0x1A0C; object[1] = 2; object[2] = static_cast<u32>(top());
        return addressOf(object);
    };
    compare("Reader storeValue", 0xBD63B0, 600, [&](Run& r, Random& random) {
        World world(random);
        newState(world);
        u32 kind; const u32 at = prepared(random, kind), table = value(world, random, kind);
        const u32 child = addressOf(fresh<u32>(5)), place = addressOf(fresh<u32>(2));
        call(0xB67800, x32::gp<void>(table), {child, fileText("a")});
        x32::m32(place) = kind; x32::m32(place + 4) = at;
        r(0xBD63B0, child, {}, place);
        return say("kind %u", kind) + variable(at, kind) + say(" top %d", top());
    });
    compare("Reader readField", 0xBD6830, 600, [&](Run& r, Random& random) {
        World world(random);
        newState(world);
        u32 kind; const u32 at = prepared(random, kind), table = value(world, random, kind), reader = addressOf(fresh<u32>(8));
        call(0x442220, x32::gp<void>(reader + 4), {table});
        const u32 form = static_cast<u32>(random.below(3));
        r(0xBD6830, reader, {form, form == 0 ? fileText("a") : form == 1 ? 3 : std::bit_cast<u32>(3.5f), kind, at});
        return say("kind %u", kind) + variable(at, kind) + say(" top %d", top());
    });
    compare("Reader storeDefault", 0xBD61C0, 600, [&](Run& r, Random& random) {
        u32 kind; const u32 at = prepared(random, kind), from = addressOf(fresh<u32>(20)), to = addressOf(fresh<u32>(2)), preset = addressOf(fresh<u32>(2));
        for (u32 i = 0; i < 17; ++i) x32::m32(from + 4 * i) = std::bit_cast<u32>(random.number(-50, 50));
        x32::m32(to) = x32::m32(preset) = kind; x32::m32(to + 4) = at;
        x32::m32(preset + 4) = kind == 0 ? random.chance(70) ? fileText(oneOf(random, kWords)) : 0 : kind >= 5 && kind <= 8 ? from : kind == 3 ? static_cast<u32>(random.below(2)) : x32::m32(from);
        r(0xBD61C0, to, {preset});
        return say("kind %u", kind) + variable(at, kind);
    });
}
Group group("lua_values", [] { members(); variables(); });
}  // namespace
}  // namespace test
