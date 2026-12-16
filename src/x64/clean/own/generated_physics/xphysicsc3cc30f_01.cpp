// xphysicsc3cc30f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc3cc30f_calls.h"

namespace game::xphysicsc3cc30f {
namespace {
// C3CC30
// to polish: long
void DYN_GeneralConvex_ReduceSimplex(Object_1* work) {
    const s32 value = work->field_1B8 - 1;
    Vec3d vec3d{};
    Vec3d vec3d2{};
    Vec3d vec3d3{};
    Vec3d vec3d4{};
    switch (value) {
    case 0: {
        work->field_80.field_0 = -work->field_98;
        work->field_80.field_8 = -work->field_A0;
        work->field_80.field_10 = -work->field_A8;
        return;
    }
    case 1: {
        const double value2 = (work->field_98 - work->field_B0) * work->field_B0;
        const double value3 = (work->field_A8 - work->field_C0) * work->field_C0;
        const double value4 = value2 + (work->field_A0 - work->field_B8) * work->field_B8 + value3;
        const double value_B0 = work->field_B0;
        if (!(value4 >= 0.0)) {
            const double value5 = value_B0 - work->field_98;
            const double value6 = work->field_B8 - work->field_A0;
            const double value7 = work->field_C0 - work->field_A8;
            const double value8 = value6 * value6 + value5 * value5 + value7 * value7;
            const double value9 = (work->field_A0 * value6 + value5 * work->field_98 + work->field_A8 * value7) / value8;
            work->field_80.field_0 = value5 * value9 - work->field_98;
            work->field_80.field_8 = value6 * value9 - work->field_A0;
            work->field_80.field_10 = value7 * value9 - work->field_A8;
            return;
        }
        work->field_98 = value_B0;
        work->field_A0 = work->field_B8;
        work->field_A8 = work->field_C0;
        work->field_F8 = work->field_110;
        work->field_100 = work->field_118;
        work->field_108 = work->field_120;
        work->field_158 = work->field_170;
        work->field_160 = work->field_178;
        work->field_168 = work->field_180;
        work->field_80.field_0 = -work->field_98;
        work->field_80.field_8 = -work->field_A0;
        work->field_80.field_10 = -work->field_A8;
        work->field_1B8 = 1;
        return;
    }
    case 2: {
        const double value10 = (work->field_98 - work->field_C8) * work->field_C8;
        const double value11 = (work->field_A8 - work->field_D8) * work->field_D8;
        const double value12 = value10 + (work->field_A0 - work->field_D0) * work->field_D0 + value11;
        if (value12 >= 0.0) {
            const double value13 = (work->field_B0 - work->field_C8) * work->field_C8;
            const double value14 = (work->field_C0 - work->field_D8) * work->field_D8;
            const double value15 = value13 + (work->field_B8 - work->field_D0) * work->field_D0 + value14;
            if (value15 >= 0.0) {
                work->field_98 = work->field_C8;
                work->field_A0 = work->field_D0;
                work->field_A8 = work->field_D8;
                work->field_F8 = work->field_128;
                work->field_100 = work->field_130;
                work->field_108 = work->field_138;
                work->field_158 = work->field_188;
                work->field_160 = work->field_190;
                work->field_168 = work->field_198;
                work->field_80.field_0 = -work->field_98;
                work->field_80.field_8 = -work->field_A0;
                work->field_80.field_10 = -work->field_A8;
                work->field_1B8 = 1;
                return;
            }
        }
        const double value16 = (work->field_C8 - work->field_98) * work->field_98;
        const double value17 = (work->field_D8 - work->field_A8) * work->field_A8;
        const double value18 = value17 + (work->field_D0 - work->field_A0) * work->field_A0 + value16;
        if (0.0 >= value18) {
            const double value19 = (work->field_98 - work->field_C8) * work->field_C8;
            const double value20 = (work->field_A8 - work->field_D8) * work->field_D8;
            const double value21 = value19 + (work->field_A0 - work->field_D0) * work->field_D0 + value20;
            if (0.0 >= value21) {
                const double value22 = work->field_B0 - work->field_98;
                const double value23 = work->field_B8 - work->field_A0;
                const double value24 = work->field_C0 - work->field_A8;
                const double value25 = work->field_C8 - work->field_98;
                const double value26 = work->field_D0 - work->field_A0;
                const double value27 = work->field_D8 - work->field_A8;
                vec3d2.z = value27;
                vec3d.x = value26 * value24 - value27 * value23;
                const double value28 = value22 * vec3d2.z - value24 * value25;
                const double value29 = value23 * value25 - value22 * value26;
                const double value30 = work->field_C8 - work->field_98;
                const double value31 = work->field_D0 - work->field_A0;
                const double value32 = work->field_D8 - work->field_A8;
                vec3d2.x = value31 * value29 - value32 * value28;
                const double x = vec3d.x;
                const double value33 = (value28 * value30 - x * value31) * work->field_A8;
                const double value34 = (value32 * x - value29 * value30) * work->field_A0 + vec3d2.x * work->field_98 + value33;
                if (0.0 > value34) {
                    work->field_98 = work->field_98;
                    work->field_A0 = work->field_A0;
                    work->field_A8 = work->field_A8;
                    work->field_B0 = work->field_C8;
                    work->field_B8 = work->field_D0;
                    work->field_C0 = work->field_D8;
                    work->field_F8 = work->field_F8;
                    work->field_100 = work->field_100;
                    work->field_108 = work->field_108;
                    work->field_158 = work->field_158;
                    work->field_160 = work->field_160;
                    work->field_168 = work->field_168;
                    work->field_110 = work->field_128;
                    work->field_118 = work->field_130;
                    work->field_120 = work->field_138;
                    work->field_170 = work->field_188;
                    work->field_178 = work->field_190;
                    work->field_180 = work->field_198;
                    work->field_1B8 = 2;
                    const double value35 = work->field_B0 - work->field_98;
                    const double value36 = work->field_B8 - work->field_A0;
                    const double value37 = work->field_C0 - work->field_A8;
                    const double value38 = value36 * value36 + value35 * value35 + value37 * value37;
                    const double value39 = (work->field_A0 * value36 + work->field_98 * value35 + work->field_A8 * value37) / value38;
                    work->field_80.field_0 = value35 * value39 - work->field_98;
                    work->field_80.field_8 = value36 * value39 - work->field_A0;
                    work->field_80.field_10 = value37 * value39 - work->field_A8;
                    return;
                }
            }
        }
        const double value40 = (work->field_C8 - work->field_B0) * work->field_B0;
        const double value41 = (work->field_D8 - work->field_C0) * work->field_C0;
        const double value42 = value41 + (work->field_D0 - work->field_B8) * work->field_B8 + value40;
        if (0.0 >= value42) {
            const double value43 = (work->field_B0 - work->field_C8) * work->field_C8;
            const double value44 = (work->field_C0 - work->field_D8) * work->field_D8;
            const double value45 = value44 + (work->field_B8 - work->field_D0) * work->field_D0 + value43;
            if (0.0 >= value45) {
                const double value46 = work->field_98 - work->field_B0;
                const double value47 = work->field_A0 - work->field_B8;
                const double value48 = work->field_A8 - work->field_C0;
                const double value49 = work->field_C8 - work->field_B0;
                const double value50 = work->field_D0 - work->field_B8;
                const double value51 = work->field_D8 - work->field_C0;
                vec3d2.z = value51;
                vec3d.x = value50 * value48 - value51 * value47;
                const double value52 = value46 * vec3d2.z - value48 * value49;
                const double value53 = value47 * value49 - value46 * value50;
                const double value54 = work->field_C8 - work->field_B0;
                const double value55 = work->field_D0 - work->field_B8;
                const double value56 = work->field_D8 - work->field_C0;
                vec3d2.x = value55 * value53 - value56 * value52;
                const double x2 = vec3d.x;
                const double value57 = (value52 * value54 - x2 * value55) * work->field_C0;
                const double value58 = (value56 * x2 - value53 * value54) * work->field_B8 + work->field_B0 * vec3d2.x + value57;
                if (0.0 > value58) {
                    work->field_98 = work->field_B0;
                    work->field_A0 = work->field_B8;
                    work->field_A8 = work->field_C0;
                    work->field_B0 = work->field_C8;
                    work->field_B8 = work->field_D0;
                    work->field_C0 = work->field_D8;
                    work->field_F8 = work->field_110;
                    work->field_100 = work->field_118;
                    work->field_108 = work->field_120;
                    work->field_158 = work->field_170;
                    work->field_160 = work->field_178;
                    work->field_168 = work->field_180;
                    work->field_110 = work->field_128;
                    work->field_118 = work->field_130;
                    work->field_120 = work->field_138;
                    work->field_170 = work->field_188;
                    work->field_178 = work->field_190;
                    work->field_180 = work->field_198;
                    work->field_1B8 = 2;
                    const double value59 = work->field_B0 - work->field_98;
                    const double value60 = work->field_B8 - work->field_A0;
                    const double value61 = work->field_C0 - work->field_A8;
                    const double value62 = value60 * value60 + value59 * value59 + value61 * value61;
                    const double value63 = (work->field_A0 * value60 + value59 * work->field_98 + work->field_A8 * value61) / value62;
                    work->field_80.field_0 = value59 * value63 - work->field_98;
                    work->field_80.field_8 = value60 * value63 - work->field_A0;
                    work->field_80.field_10 = value61 * value63 - work->field_A8;
                    return;
                }
            }
        }
        vec3d.x = work->field_B0 - work->field_98;
        vec3d.y = work->field_B8 - work->field_A0;
        vec3d.z = work->field_C0 - work->field_A8;
        vec3d2.x = work->field_C8 - work->field_98;
        vec3d2.y = work->field_D0 - work->field_A0;
        vec3d2.z = work->field_D8 - work->field_A8;
        exe::Vec3d_CrossReversed(&vec3d, &vec3d2, &vec3d4);
        auto* object = &work->field_80;
        object->field_0 = vec3d4.x;
        object->field_8 = vec3d4.y;
        object->field_10 = vec3d4.z;
        const double value_8 = object->field_8;
        const double value_0 = object->field_0;
        const double value_10 = object->field_10;
        const double value64 = object->field_10 * work->field_A8;
        const double value65 = value_8 * value_8 + value_0 * value_0 + value_10 * value_10;
        const double value66 = -((object->field_8 * work->field_A0 + object->field_0 * work->field_98 + value64) / value65);
        exe::Vec3d_ScaleInPlace(object, lowWord(value66), highWord(value66));
        return;
    }
    case 3: {
        const double value67 = (work->field_98 - work->field_E0) * work->field_E0;
        const double value68 = (work->field_A8 - work->field_F0) * work->field_F0;
        const double value69 = value68 + (work->field_A0 - work->field_E8) * work->field_E8 + value67;
        if (value69 >= 0.0) {
            const double value70 = (work->field_B0 - work->field_E0) * work->field_E0;
            const double value71 = (work->field_C0 - work->field_F0) * work->field_F0;
            const double value72 = value71 + (work->field_B8 - work->field_E8) * work->field_E8 + value70;
            if (value72 >= 0.0) {
                const double value73 = (work->field_C8 - work->field_E0) * work->field_E0;
                const double value74 = (work->field_D8 - work->field_F0) * work->field_F0;
                const double value75 = value74 + (work->field_D0 - work->field_E8) * work->field_E8 + value73;
                if (value75 >= 0.0) {
                    work->field_98 = work->field_E0;
                    work->field_A0 = work->field_E8;
                    work->field_A8 = work->field_F0;
                    work->field_F8 = work->field_140;
                    work->field_100 = work->field_148;
                    work->field_108 = work->field_150;
                    work->field_158 = work->field_1A0;
                    work->field_160 = work->field_1A8;
                    work->field_168 = work->field_1B0;
                    work->field_80.field_0 = -work->field_98;
                    work->field_80.field_8 = -work->field_A0;
                    work->field_80.field_10 = -work->field_A8;
                    work->field_1B8 = 1;
                    return;
                }
            }
        }
        const double value76 = work->field_B0 - work->field_98;
        const double value77 = work->field_B8 - work->field_A0;
        const double value78 = work->field_C0 - work->field_A8;
        const double value79 = work->field_E0 - work->field_98;
        const double value80 = work->field_E8 - work->field_A0;
        const double value81 = work->field_F0 - work->field_A8;
        vec3d2.z = value81;
        vec3d.x = value80 * value78 - value81 * value77;
        vec3d.y = value76 * vec3d2.z - value78 * value79;
        vec3d.z = value77 * value79 - value76 * value80;
        const double value82 = work->field_E0 - work->field_98;
        const double value83 = work->field_E8 - work->field_A0;
        const double value84 = work->field_F0 - work->field_A8;
        const double value85 = work->field_C8 - work->field_98;
        const double value86 = work->field_D0 - work->field_A0;
        const double value87 = work->field_D8 - work->field_A8;
        vec3d3.z = value87;
        vec3d2.x = value86 * value84 - value87 * value83;
        const double value88 = value82 * vec3d3.z - value84 * value85;
        const double value89 = value83 * value85 - value82 * value86;
        const double value90 = (work->field_E0 - work->field_98) * work->field_98;
        const double value91 = (work->field_F0 - work->field_A8) * work->field_A8;
        const double value92 = value91 + (work->field_E8 - work->field_A0) * work->field_A0 + value90;
        if (0.0 >= value92) {
            const double value93 = (work->field_98 - work->field_E0) * work->field_E0;
            const double value94 = (work->field_A8 - work->field_F0) * work->field_F0;
            const double value95 = value94 + (work->field_A0 - work->field_E8) * work->field_E8 + value93;
            if (0.0 >= value95) {
                const double value96 = work->field_E0 - work->field_98;
                const double value97 = work->field_E8 - work->field_A0;
                const double value98 = work->field_F0 - work->field_A8;
                vec3d3.z = value98;
                vec3d4.x = value97 * vec3d.z - value98 * vec3d.y;
                const double value99 = (value96 * vec3d.y - value97 * vec3d.x) * work->field_A8;
                const double value100 = (vec3d.x * vec3d3.z - value96 * vec3d.z) * work->field_A0 + vec3d4.x * work->field_98 + value99;
                if (0.0 >= value100) {
                    const double value101 = work->field_E0 - work->field_98;
                    const double value102 = work->field_E8 - work->field_A0;
                    const double value103 = work->field_F0 - work->field_A8;
                    const double value104 = (value103 * value88 - value102 * value89) * work->field_98;
                    const double value105 = (value102 * vec3d2.x - value88 * value101) * work->field_A8;
                    const double value106 = (value89 * value101 - value103 * vec3d2.x) * work->field_A0 + value104 + value105;
                    if (0.0 >= value106) {
                        work->field_98 = work->field_98;
                        work->field_A0 = work->field_A0;
                        work->field_A8 = work->field_A8;
                        work->field_B0 = work->field_E0;
                        work->field_B8 = work->field_E8;
                        work->field_C0 = work->field_F0;
                        work->field_F8 = work->field_F8;
                        work->field_100 = work->field_100;
                        work->field_108 = work->field_108;
                        work->field_110 = work->field_140;
                        work->field_118 = work->field_148;
                        work->field_120 = work->field_150;
                        work->field_158 = work->field_158;
                        work->field_160 = work->field_160;
                        work->field_168 = work->field_168;
                        work->field_170 = work->field_1A0;
                        work->field_178 = work->field_1A8;
                        work->field_180 = work->field_1B0;
                        const double value107 = work->field_B0 - work->field_98;
                        const double value108 = work->field_B8 - work->field_A0;
                        const double value109 = work->field_C0 - work->field_A8;
                        const double value110 = value108 * value108 + value107 * value107 + value109 * value109;
                        const double value111 = (work->field_A0 * value108 + value107 * work->field_98 + work->field_A8 * value109) / value110;
                        work->field_80.field_0 = value107 * value111 - work->field_98;
                        work->field_80.field_8 = value108 * value111 - work->field_A0;
                        work->field_80.field_10 = value109 * value111 - work->field_A8;
                        work->field_1B8 = 2;
                        return;
                    }
                }
            }
        }
        const double value112 = work->field_98 - work->field_B0;
        const double value113 = work->field_A0 - work->field_B8;
        const double value114 = work->field_A8 - work->field_C0;
        const double value115 = work->field_E0 - work->field_B0;
        const double value116 = work->field_E8 - work->field_B8;
        const double value117 = work->field_F0 - work->field_C0;
        vec3d4.z = value117;
        vec3d.x = value116 * value114 - value117 * value113;
        vec3d.y = vec3d4.z * value112 - value114 * value115;
        vec3d.z = value113 * value115 - value112 * value116;
        const double value118 = work->field_E0 - work->field_B0;
        const double value119 = work->field_E8 - work->field_B8;
        const double value120 = work->field_F0 - work->field_C0;
        const double value121 = work->field_C8 - work->field_B0;
        const double value122 = work->field_D0 - work->field_B8;
        const double value123 = work->field_D8 - work->field_C0;
        vec3d4.z = value123;
        const double value124 = value122 * value120 - value123 * value119;
        const double value125 = vec3d4.z * value118 - value120 * value121;
        const double value126 = value121 * value119 - value118 * value122;
        const double value127 = (work->field_E0 - work->field_B0) * work->field_B0;
        const double value128 = (work->field_F0 - work->field_C0) * work->field_C0;
        const double value129 = value127 + (work->field_E8 - work->field_B8) * work->field_B8 + value128;
        if (0.0 >= value129) {
            const double value130 = (work->field_B0 - work->field_E0) * work->field_E0;
            const double value131 = (work->field_C0 - work->field_F0) * work->field_F0;
            const double value132 = value131 + (work->field_B8 - work->field_E8) * work->field_E8 + value130;
            if (0.0 >= value132) {
                const double value133 = work->field_E0 - work->field_B0;
                const double value134 = work->field_E8 - work->field_B8;
                vec3d2.y = value134;
                const double value135 = work->field_F0 - work->field_C0;
                vec3d2.z = value135;
                vec3d4.y = vec3d2.z * vec3d.x - vec3d.z * value133;
                const double value136 = (value133 * vec3d.y - vec3d2.y * vec3d.x) * work->field_C0;
                const double value137 = value136 + (value134 * vec3d.z - value135 * vec3d.y) * work->field_B0 + work->field_B8 * vec3d4.y;
                if (0.0 >= value137) {
                    const double value138 = work->field_E0 - work->field_B0;
                    const double value139 = work->field_E8 - work->field_B8;
                    const double value140 = work->field_F0 - work->field_C0;
                    vec3d4.z = value140;
                    const double value141 = (value140 * value125 - value139 * value126) * work->field_B0;
                    const double value142 = (value124 * value139 - value138 * value125) * work->field_C0;
                    const double value143 = value141 + (value126 * value138 - vec3d4.z * value124) * work->field_B8 + value142;
                    if (0.0 >= value143) {
                        work->field_98 = work->field_B0;
                        work->field_A0 = work->field_B8;
                        work->field_A8 = work->field_C0;
                        work->field_B0 = work->field_E0;
                        work->field_B8 = work->field_E8;
                        work->field_C0 = work->field_F0;
                        work->field_F8 = work->field_110;
                        work->field_100 = work->field_118;
                        work->field_108 = work->field_120;
                        work->field_110 = work->field_140;
                        work->field_118 = work->field_148;
                        work->field_120 = work->field_150;
                        work->field_158 = work->field_170;
                        work->field_160 = work->field_178;
                        work->field_168 = work->field_180;
                        work->field_170 = work->field_1A0;
                        work->field_178 = work->field_1A8;
                        work->field_180 = work->field_1B0;
                        const double value144 = work->field_B0 - work->field_98;
                        const double value145 = work->field_B8 - work->field_A0;
                        const double value146 = work->field_C0 - work->field_A8;
                        const double value147 = value145 * value145 + value144 * value144 + value146 * value146;
                        const double value148 = (work->field_A0 * value145 + value144 * work->field_98 + work->field_A8 * value146) / value147;
                        work->field_80.field_0 = value144 * value148 - work->field_98;
                        work->field_80.field_8 = value145 * value148 - work->field_A0;
                        work->field_80.field_10 = value146 * value148 - work->field_A8;
                        work->field_1B8 = 2;
                        return;
                    }
                }
            }
        }
        const double value149 = work->field_98 - work->field_C8;
        const double value150 = work->field_A0 - work->field_D0;
        const double value151 = work->field_A8 - work->field_D8;
        const double value152 = work->field_E0 - work->field_C8;
        const double value153 = work->field_E8 - work->field_D0;
        const double value154 = work->field_F0 - work->field_D8;
        vec3d4.z = value154;
        vec3d.x = value153 * value151 - value154 * value150;
        vec3d.y = vec3d4.z * value149 - value151 * value152;
        vec3d.z = value150 * value152 - value149 * value153;
        const double value155 = work->field_E0 - work->field_C8;
        const double value156 = work->field_E8 - work->field_D0;
        const double value157 = work->field_F0 - work->field_D8;
        const double value158 = work->field_B0 - work->field_C8;
        const double value159 = work->field_B8 - work->field_D0;
        const double value160 = work->field_C0 - work->field_D8;
        vec3d4.z = value160;
        const double value161 = value159 * value157 - value160 * value156;
        const double value162 = vec3d4.z * value155 - value157 * value158;
        const double value163 = value158 * value156 - value155 * value159;
        const double value164 = (work->field_E0 - work->field_C8) * work->field_C8;
        const double value165 = (work->field_F0 - work->field_D8) * work->field_D8;
        const double value166 = value165 + (work->field_E8 - work->field_D0) * work->field_D0 + value164;
        if (0.0 >= value166) {
            const double value167 = (work->field_C8 - work->field_E0) * work->field_E0;
            const double value168 = (work->field_D8 - work->field_F0) * work->field_F0;
            const double value169 = value167 + (work->field_D0 - work->field_E8) * work->field_E8 + value168;
            if (0.0 >= value169) {
                const double value170 = work->field_E0 - work->field_C8;
                const double value171 = work->field_E8 - work->field_D0;
                vec3d2.y = value171;
                const double value172 = work->field_F0 - work->field_D8;
                vec3d2.z = value172;
                vec3d4.x = value171 * vec3d.z - value172 * vec3d.y;
                const double value173 = (value170 * vec3d.y - vec3d2.y * vec3d.x) * work->field_D8;
                const double value174 = (vec3d2.z * vec3d.x - value170 * vec3d.z) * work->field_D0 + work->field_C8 * vec3d4.x + value173;
                if (0.0 >= value174) {
                    const double value175 = work->field_E0 - work->field_C8;
                    const double value176 = work->field_E8 - work->field_D0;
                    const double value177 = work->field_F0 - work->field_D8;
                    vec3d4.z = value177;
                    const double value178 = (value177 * value162 - value176 * value163) * work->field_C8;
                    const double value179 = (value161 * value176 - value162 * value175) * work->field_D8;
                    const double value180 = value179 + value178 + (value163 * value175 - vec3d4.z * value161) * work->field_D0;
                    if (0.0 >= value180) {
                        work->field_98 = work->field_C8;
                        work->field_A0 = work->field_D0;
                        work->field_A8 = work->field_D8;
                        work->field_B0 = work->field_E0;
                        work->field_B8 = work->field_E8;
                        work->field_C0 = work->field_F0;
                        work->field_F8 = work->field_128;
                        work->field_100 = work->field_130;
                        work->field_108 = work->field_138;
                        work->field_110 = work->field_140;
                        work->field_118 = work->field_148;
                        work->field_120 = work->field_150;
                        work->field_158 = work->field_188;
                        work->field_160 = work->field_190;
                        work->field_168 = work->field_198;
                        work->field_170 = work->field_1A0;
                        work->field_178 = work->field_1A8;
                        work->field_180 = work->field_1B0;
                        const double value181 = work->field_B0 - work->field_98;
                        const double value182 = work->field_B8 - work->field_A0;
                        const double value183 = work->field_C0 - work->field_A8;
                        const double value184 = value181 * value181 + value182 * value182 + value183 * value183;
                        const double value185 = (work->field_A0 * value182 + work->field_98 * value181 + work->field_A8 * value183) / value184;
                        work->field_80.field_0 = value181 * value185 - work->field_98;
                        work->field_80.field_8 = value182 * value185 - work->field_A0;
                        work->field_80.field_10 = value183 * value185 - work->field_A8;
                        work->field_1B8 = 2;
                        return;
                    }
                }
            }
        }
        const double value186 = work->field_E0 - work->field_98;
        const double value187 = work->field_E8 - work->field_A0;
        const double value188 = work->field_F0 - work->field_A8;
        const double value189 = work->field_B0 - work->field_98;
        const double value190 = work->field_B8 - work->field_A0;
        vec3d4.y = value190;
        const double value191 = work->field_C0 - work->field_A8;
        const double value192 = value190 * value188 - value191 * value187;
        const double value193 = value191 * value186 - value188 * value189;
        const double value194 = value187 * value189 - value186 * vec3d4.y;
        const double value195 = work->field_C8 - work->field_98;
        const double value196 = work->field_D0 - work->field_A0;
        vec3d4.z = work->field_D8 - work->field_A8;
        const double value197 = value195 * value192 + value196 * value193 + vec3d4.z * value194;
        const double value198 = (work->field_A0 * value193 + value192 * work->field_98 + work->field_A8 * value194) * value197;
        if (!(0.0 > value198)) {
            const double value199 = work->field_B0 - work->field_98;
            const double value200 = work->field_B8 - work->field_A0;
            const double value201 = work->field_C0 - work->field_A8;
            vec3d4.z = value201;
            vec3d3.x = value200 * value194 - value201 * value193;
            const double value202 = (value199 * value193 - value200 * value192) * work->field_A8;
            const double value203 = (value192 * vec3d4.z - value199 * value194) * work->field_A0 + vec3d3.x * work->field_98 + value202;
            if (!(0.0 > value203)) {
                const double value204 = work->field_98 - work->field_E0;
                const double value205 = work->field_A0 - work->field_E8;
                const double value206 = work->field_A8 - work->field_F0;
                vec3d4.z = value206;
                vec3d3.x = value205 * value194 - value206 * value193;
                const double value207 = (value193 * value204 - value192 * value205) * work->field_A8;
                const double value208 = value207 + (value192 * vec3d4.z - value194 * value204) * work->field_A0 + work->field_98 * vec3d3.x;
                if (!(0.0 > value208)) {
                    const double value209 = work->field_98 - work->field_B0;
                    const double value210 = work->field_A0 - work->field_B8;
                    const double value211 = work->field_A8 - work->field_C0;
                    const double value212 = work->field_E0 - work->field_B0;
                    const double value213 = work->field_E8 - work->field_B8;
                    const double value214 = work->field_F0 - work->field_C0;
                    vec3d4.z = value214;
                    vec3d3.x = value213 * value211 - value214 * value210;
                    const double value215 = value209 * vec3d4.z - value211 * value212;
                    const double value216 = value210 * value212 - value209 * value213;
                    const double value217 = work->field_E0 - work->field_B0;
                    const double value218 = work->field_E8 - work->field_B8;
                    const double value219 = work->field_F0 - work->field_C0;
                    vec3d4.x = value218 * value216 - value219 * value215;
                    const double x3 = vec3d3.x;
                    const double value220 = (value215 * value217 - x3 * value218) * work->field_C0;
                    const double value221 = (value219 * x3 - value216 * value217) * work->field_B8 + vec3d4.x * work->field_B0 + value220;
                    if (!(0.0 > value221)) {
                        work->field_98 = work->field_98;
                        work->field_A0 = work->field_A0;
                        work->field_A8 = work->field_A8;
                        work->field_B0 = work->field_B0;
                        work->field_B8 = work->field_B8;
                        work->field_C0 = work->field_C0;
                        work->field_C8 = work->field_E0;
                        work->field_D0 = work->field_E8;
                        work->field_D8 = work->field_F0;
                        work->field_F8 = work->field_F8;
                        work->field_100 = work->field_100;
                        work->field_108 = work->field_108;
                        work->field_110 = work->field_110;
                        work->field_118 = work->field_118;
                        work->field_120 = work->field_120;
                        work->field_128 = work->field_140;
                        work->field_130 = work->field_148;
                        work->field_138 = work->field_150;
                        work->field_158 = work->field_158;
                        work->field_160 = work->field_160;
                        work->field_168 = work->field_168;
                        work->field_170 = work->field_170;
                        work->field_178 = work->field_178;
                        work->field_180 = work->field_180;
                        work->field_188 = work->field_1A0;
                        work->field_190 = work->field_1A8;
                        work->field_198 = work->field_1B0;
                        const double value222 = work->field_B0 - work->field_98;
                        const double value223 = work->field_B8 - work->field_A0;
                        const double value224 = work->field_C0 - work->field_A8;
                        const double value225 = work->field_C8 - work->field_98;
                        const double value226 = work->field_D0 - work->field_A0;
                        const double value227 = work->field_D8 - work->field_A8;
                        work->field_80.field_0 = value226 * value224 - value227 * value223;
                        work->field_80.field_8 = value227 * value222 - value224 * value225;
                        work->field_80.field_10 = value223 * value225 - value222 * value226;
                        const double value_82 = work->field_80.field_8;
                        const double value_02 = work->field_80.field_0;
                        const double value_102 = work->field_80.field_10;
                        const double value228 = work->field_80.field_10 * work->field_A8;
                        const double value229 = value_82 * value_82 + value_02 * value_02 + value_102 * value_102;
                        const double value230 = -((work->field_80.field_8 * work->field_A0 + work->field_98 * work->field_80.field_0 + value228) / value229);
                        work->field_80.field_0 *= value230;
                        work->field_80.field_8 = value230 * work->field_80.field_8;
                        work->field_80.field_10 = value230 * work->field_80.field_10;
                        work->field_1B8 = 3;
                        return;
                    }
                }
            }
        }
        const double value231 = work->field_E0 - work->field_98;
        const double value232 = work->field_E8 - work->field_A0;
        const double value233 = work->field_F0 - work->field_A8;
        const double value234 = work->field_C8 - work->field_98;
        const double value235 = work->field_D0 - work->field_A0;
        vec3d4.y = value235;
        const double value236 = work->field_D8 - work->field_A8;
        const double value237 = value235 * value233 - value236 * value232;
        const double value238 = value236 * value231 - value233 * value234;
        const double value239 = value232 * value234 - value231 * vec3d4.y;
        const double value240 = work->field_B0 - work->field_98;
        const double value241 = work->field_B8 - work->field_A0;
        vec3d4.z = work->field_C0 - work->field_A8;
        const double value242 = value240 * value237 + value241 * value238 + vec3d4.z * value239;
        const double value243 = (work->field_A0 * value238 + value237 * work->field_98 + work->field_A8 * value239) * value242;
        if (!(0.0 > value243)) {
            const double value244 = work->field_C8 - work->field_98;
            const double value245 = work->field_D0 - work->field_A0;
            const double value246 = work->field_D8 - work->field_A8;
            vec3d4.z = value246;
            vec3d3.x = value245 * value239 - value246 * value238;
            const double value247 = (value244 * value238 - value245 * value237) * work->field_A8;
            const double value248 = (value237 * vec3d4.z - value244 * value239) * work->field_A0 + vec3d3.x * work->field_98 + value247;
            if (!(0.0 > value248)) {
                const double value249 = work->field_98 - work->field_E0;
                const double value250 = work->field_A0 - work->field_E8;
                const double value251 = work->field_A8 - work->field_F0;
                vec3d4.z = value251;
                vec3d3.x = value250 * value239 - value251 * value238;
                const double value252 = (value238 * value249 - value237 * value250) * work->field_A8;
                const double value253 = value252 + (value237 * vec3d4.z - value239 * value249) * work->field_A0 + vec3d3.x * work->field_98;
                if (!(0.0 > value253)) {
                    const double value254 = work->field_98 - work->field_C8;
                    const double value255 = work->field_A0 - work->field_D0;
                    const double value256 = work->field_A8 - work->field_D8;
                    const double value257 = work->field_E0 - work->field_C8;
                    const double value258 = work->field_E8 - work->field_D0;
                    const double value259 = work->field_F0 - work->field_D8;
                    vec3d4.z = value259;
                    vec3d3.x = value258 * value256 - value259 * value255;
                    const double value260 = value254 * vec3d4.z - value256 * value257;
                    const double value261 = value255 * value257 - value254 * value258;
                    const double value262 = work->field_E0 - work->field_C8;
                    const double value263 = work->field_E8 - work->field_D0;
                    const double value264 = work->field_F0 - work->field_D8;
                    vec3d4.x = value263 * value261 - value264 * value260;
                    const double x4 = vec3d3.x;
                    const double value265 = (value260 * value262 - x4 * value263) * work->field_D8;
                    const double value266 = (value264 * x4 - value261 * value262) * work->field_D0 + vec3d4.x * work->field_C8 + value265;
                    if (!(0.0 > value266)) {
                        work->field_98 = work->field_98;
                        work->field_A0 = work->field_A0;
                        work->field_A8 = work->field_A8;
                        work->field_B0 = work->field_C8;
                        work->field_B8 = work->field_D0;
                        work->field_C0 = work->field_D8;
                        work->field_C8 = work->field_E0;
                        work->field_D0 = work->field_E8;
                        work->field_D8 = work->field_F0;
                        work->field_F8 = work->field_F8;
                        work->field_100 = work->field_100;
                        work->field_108 = work->field_108;
                        work->field_110 = work->field_128;
                        work->field_118 = work->field_130;
                        work->field_120 = work->field_138;
                        work->field_128 = work->field_140;
                        work->field_130 = work->field_148;
                        work->field_138 = work->field_150;
                        work->field_158 = work->field_158;
                        work->field_160 = work->field_160;
                        work->field_168 = work->field_168;
                        work->field_170 = work->field_188;
                        work->field_178 = work->field_190;
                        work->field_180 = work->field_198;
                        work->field_188 = work->field_1A0;
                        work->field_190 = work->field_1A8;
                        work->field_198 = work->field_1B0;
                        const double value267 = work->field_B0 - work->field_98;
                        const double value268 = work->field_B8 - work->field_A0;
                        const double value269 = work->field_C0 - work->field_A8;
                        const double value270 = work->field_C8 - work->field_98;
                        const double value271 = work->field_D0 - work->field_A0;
                        const double value272 = work->field_D8 - work->field_A8;
                        work->field_80.field_0 = value271 * value269 - value272 * value268;
                        work->field_80.field_8 = value272 * value267 - value269 * value270;
                        work->field_80.field_10 = value268 * value270 - value267 * value271;
                        const double value_83 = work->field_80.field_8;
                        const double value_03 = work->field_80.field_0;
                        const double value_103 = work->field_80.field_10;
                        const double value273 = work->field_80.field_10 * work->field_A8;
                        const double value274 = value_83 * value_83 + value_03 * value_03 + value_103 * value_103;
                        const double value275 = -((work->field_80.field_8 * work->field_A0 + work->field_98 * work->field_80.field_0 + value273) / value274);
                        work->field_80.field_0 = value275 * work->field_80.field_0;
                        work->field_80.field_8 = value275 * work->field_80.field_8;
                        work->field_80.field_10 = value275 * work->field_80.field_10;
                        work->field_1B8 = 3;
                        return;
                    }
                }
            }
        }
        const double value276 = work->field_E0 - work->field_B0;
        const double value277 = work->field_E8 - work->field_B8;
        const double value278 = work->field_F0 - work->field_C0;
        const double value279 = work->field_C8 - work->field_B0;
        const double value280 = work->field_D0 - work->field_B8;
        const double value281 = work->field_D8 - work->field_C0;
        vec3d4.z = value281;
        const double value282 = value280 * value278 - value281 * value277;
        const double value283 = vec3d4.z * value276 - value278 * value279;
        const double value284 = value279 * value277 - value276 * value280;
        const double value285 = work->field_98 - work->field_B0;
        const double value286 = work->field_A0 - work->field_B8;
        vec3d4.z = work->field_A8 - work->field_C0;
        const double value287 = value285 * value282 + value286 * value283 + vec3d4.z * value284;
        const double value288 = (work->field_B8 * value283 + work->field_B0 * value282 + work->field_C0 * value284) * value287;
        if (!(0.0 > value288)) {
            const double value289 = work->field_C8 - work->field_B0;
            const double value290 = work->field_D0 - work->field_B8;
            const double value291 = work->field_D8 - work->field_C0;
            vec3d4.z = value291;
            vec3d3.x = value290 * value284 - value291 * value283;
            const double value292 = (value289 * value283 - value290 * value282) * work->field_C0;
            const double value293 = value292 + (vec3d4.z * value282 - value284 * value289) * work->field_B8 + work->field_B0 * vec3d3.x;
            if (!(0.0 > value293)) {
                const double value294 = work->field_B0 - work->field_E0;
                const double value295 = work->field_B8 - work->field_E8;
                const double value296 = work->field_C0 - work->field_F0;
                vec3d4.z = value296;
                const double value297 = (value295 * value284 - value296 * value283) * work->field_B0;
                const double value298 = (value294 * value283 - value282 * value295) * work->field_C0;
                const double value299 = (vec3d4.z * value282 - value284 * value294) * work->field_B8 + value297 + value298;
                if (!(0.0 > value299)) {
                    vec3d2.x = work->field_B0 - work->field_C8;
                    vec3d2.y = work->field_B8 - work->field_D0;
                    vec3d2.z = work->field_C0 - work->field_D8;
                    vec3d.x = work->field_E0 - work->field_C8;
                    vec3d.y = work->field_E8 - work->field_D0;
                    vec3d.z = work->field_F0 - work->field_D8;
                    exe::Vec3d_CrossReversed(&vec3d2, &vec3d, &vec3d4);
                    vec3d2.x = work->field_E0 - work->field_C8;
                    vec3d2.y = work->field_E8 - work->field_D0;
                    vec3d2.z = work->field_F0 - work->field_D8;
                    exe::Vec3d_CrossReversed(&vec3d4, &vec3d2, &vec3d3);
                    const double value300 = work->field_D0 * vec3d3.y + vec3d3.x * work->field_C8 + work->field_D8 * vec3d3.z;
                    if (!(0.0 > value300)) {
                        work->field_98 = work->field_B0;
                        work->field_A0 = work->field_B8;
                        work->field_A8 = work->field_C0;
                        work->field_B0 = work->field_C8;
                        work->field_B8 = work->field_D0;
                        work->field_C0 = work->field_D8;
                        work->field_C8 = work->field_E0;
                        work->field_D0 = work->field_E8;
                        work->field_D8 = work->field_F0;
                        work->field_F8 = work->field_110;
                        work->field_100 = work->field_118;
                        work->field_108 = work->field_120;
                        work->field_110 = work->field_128;
                        work->field_118 = work->field_130;
                        work->field_120 = work->field_138;
                        work->field_128 = work->field_140;
                        work->field_130 = work->field_148;
                        work->field_138 = work->field_150;
                        work->field_158 = work->field_170;
                        work->field_160 = work->field_178;
                        work->field_168 = work->field_180;
                        work->field_170 = work->field_188;
                        work->field_178 = work->field_190;
                        work->field_180 = work->field_198;
                        work->field_188 = work->field_1A0;
                        work->field_190 = work->field_1A8;
                        work->field_198 = work->field_1B0;
                        vec3d2.x = work->field_B0 - work->field_98;
                        vec3d2.y = work->field_B8 - work->field_A0;
                        vec3d2.z = work->field_C0 - work->field_A8;
                        vec3d.x = work->field_C8 - work->field_98;
                        vec3d.y = work->field_D0 - work->field_A0;
                        vec3d.z = work->field_D8 - work->field_A8;
                        exe::Vec3d_CrossReversed(&vec3d2, &vec3d, &vec3d4);
                        auto* object2 = &work->field_80;
                        object2->field_0 = vec3d4.x;
                        object2->field_8 = vec3d4.y;
                        object2->field_10 = vec3d4.z;
                        const double value_84 = object2->field_8;
                        const double value_04 = object2->field_0;
                        const double value_104 = object2->field_10;
                        const double value301 = object2->field_10 * work->field_A8;
                        const double value302 = value_84 * value_84 + value_04 * value_04 + value_104 * value_104;
                        const double value303 = -((object2->field_8 * work->field_A0 + object2->field_0 * work->field_98 + value301) / value302);
                        exe::Vec3d_ScaleInPlace(object2, lowWord(value303), highWord(value303));
                        work->field_1B8 = 3;
                        return;
                    }
                }
            }
        }
        break;
    }
    }
}

// ---- functions whose arguments come in registers
void enter_C3CC30(Cpu& c) { enterPrivate(c, 0, [&] { return DYN_GeneralConvex_ReduceSimplex(incoming<Object_1*>(c.esi)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::DYN_GeneralConvex_ReduceSimplex_00C3CC30), "auto_physics", "DYN_GeneralConvex_ReduceSimplex", enter_C3CC30},
};
const bool installed = install(rows);
}  // namespace
}
