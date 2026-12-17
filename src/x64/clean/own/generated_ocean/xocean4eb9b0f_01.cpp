// xocean4eb9b0f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xocean4eb9b0f_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xocean4eb9b0f {
namespace {
// 4EB9B0
// to polish: long
void SceneRecord_ReadWaterProperties(SceneRecord* self, Object_2* record) {
    auto* find = exe::ScenePropertyBag_Find(self, kText__0_SimpleOcean);
    if (find->type == 3) {
        auto* find2 = exe::ScenePropertyBag_Find(self, kText__0_SimpleOcean);
        record->field_C20 = part<u8>(find2->field_C, 0);
    }
    auto* find3 = exe::ScenePropertyBag_Find(self, kText_Optics);
    if (find3->type == 6) {
        auto* find4 = exe::ScenePropertyBag_Find(self, kText_Optics);
        const s32 value_C = find4->field_C;
        auto* result = exe::ScenePropertyBag_FindByCString_B(value_C, kText__1LocalReflectionTint);
        const s32 value_C2 = result->field_C;
        auto* find5 = exe::ScenePropertyBag_Find(value_C2, s32(game::exe::var::rdata::rdata_CE60EC));
        const float x = find5->type != 0 ? floatOf(find5->field_C) : float(find5->field_C);
        auto* color = &record->field_AE4;
        color->field_0 = x;
        auto* find6 = exe::ScenePropertyBag_Find(value_C2, s32(game::exe::var::rdata::rdata_CE60E8));
        const float x2 = find6->type != 0 ? floatOf(find6->field_C) : float(find6->field_C);
        record->field_AE8 = x2;
        auto* find7 = exe::ScenePropertyBag_Find(value_C2, s32(game::exe::var::rdata::rdata_CE60E4));
        const float x3 = find7->type != 0 ? floatOf(find7->field_C) : float(find7->field_C);
        record->field_AEC = x3;
        if (g_F88A0C != 0) exe::Color_LinearizeRgbGamma22(color);
        auto* result2 = exe::ScenePropertyBag_FindByCString_B(value_C, kText__1SprayTintColor);
        const s32 value_C3 = result2->field_C;
        auto* find8 = exe::ScenePropertyBag_Find(value_C3, s32(game::exe::var::rdata::rdata_CE60EC));
        const float x4 = find8->type != 0 ? floatOf(find8->field_C) : float(find8->field_C);
        auto* color2 = &record->field_B30;
        color2->field_0 = x4;
        auto* find9 = exe::ScenePropertyBag_Find(value_C3, s32(game::exe::var::rdata::rdata_CE60E8));
        const float x5 = find9->type != 0 ? floatOf(find9->field_C) : float(find9->field_C);
        record->field_B34 = x5;
        auto* find10 = exe::ScenePropertyBag_Find(value_C3, s32(game::exe::var::rdata::rdata_CE60E4));
        const float x6 = find10->type != 0 ? floatOf(find10->field_C) : float(find10->field_C);
        record->field_B38 = x6;
        exe::Color_LinearizeRgbGamma22(color2);
        auto* find11 = exe::ScenePropertyBag_Find(value_C, kText__7SkyReflBaseFact);
        const float x7 = find11->type != 0 ? floatOf(find11->field_C) : float(find11->field_C);
        record->field_AD4 = x7;
        auto* find12 = exe::ScenePropertyBag_Find(value_C, kText__7SkyReflPowExp);
        const float x8 = find12->type != 0 ? floatOf(find12->field_C) : float(find12->field_C);
        record->field_AD8 = x8;
        auto* find13 = exe::ScenePropertyBag_Find(value_C, kText__7SkyReflPowDiv);
        const float x9 = find13->type != 0 ? floatOf(find13->field_C) : float(find13->field_C);
        record->field_ADC = x9;
        auto* find14 = exe::ScenePropertyBag_Find(value_C, kText__7SkyReflDesatFact);
        const float x10 = find14->type != 0 ? floatOf(find14->field_C) : float(find14->field_C);
        record->field_AE0 = x10;
        if (exe::ScenePropertyBag_Find(value_C, kText__8UWBaseGlowStrength)) {
            auto* find15 = exe::ScenePropertyBag_Find(value_C, kText__8UWBaseGlowStrength);
            const float x11 = find15->type != 0 ? floatOf(find15->field_C) : float(find15->field_C);
            record->field_B24 = x11;
        }
        if (exe::ScenePropertyBag_Find(value_C, kText__8UWSkyGlowStrength)) {
            auto* find16 = exe::ScenePropertyBag_Find(value_C, kText__8UWSkyGlowStrength);
            const float x12 = find16->type != 0 ? floatOf(find16->field_C) : float(find16->field_C);
            record->field_B28 = x12;
        }
        if (exe::ScenePropertyBag_Find(value_C, kText__8UWSunSpotStrength)) {
            auto* find17 = exe::ScenePropertyBag_Find(value_C, kText__8UWSunSpotStrength);
            const float x13 = find17->type != 0 ? floatOf(find17->field_C) : float(find17->field_C);
            record->field_B2C = x13;
        }
        auto* result3 = exe::ScenePropertyBag_FindByCString_B(value_C, kText__1ReflectionTint);
        const s32 value_C4 = result3->field_C;
        auto* find18 = exe::ScenePropertyBag_Find(value_C4, s32(game::exe::var::rdata::rdata_CE60EC));
        const float x14 = find18->type != 0 ? floatOf(find18->field_C) : float(find18->field_C);
        auto* color3 = &record->field_AF4;
        color3->field_0 = x14;
        auto* find19 = exe::ScenePropertyBag_Find(value_C4, s32(game::exe::var::rdata::rdata_CE60E8));
        const float x15 = find19->type != 0 ? floatOf(find19->field_C) : float(find19->field_C);
        record->field_AF8 = x15;
        auto* find20 = exe::ScenePropertyBag_Find(value_C4, s32(game::exe::var::rdata::rdata_CE60E4));
        const float x16 = find20->type != 0 ? floatOf(find20->field_C) : float(find20->field_C);
        record->field_AFC = x16;
        if (g_F88A0C != 0) exe::Color_LinearizeRgbGamma22(color3);
        auto* result4 = exe::ScenePropertyBag_FindByCString_B(value_C, kText__1RefractionTint);
        const s32 value_C5 = result4->field_C;
        auto* find21 = exe::ScenePropertyBag_Find(value_C5, s32(game::exe::var::rdata::rdata_CE60EC));
        const float x17 = find21->type != 0 ? floatOf(find21->field_C) : float(find21->field_C);
        auto* color4 = &record->field_B04;
        color4->field_0 = x17;
        auto* find22 = exe::ScenePropertyBag_Find(value_C5, s32(game::exe::var::rdata::rdata_CE60E8));
        const float x18 = find22->type != 0 ? floatOf(find22->field_C) : float(find22->field_C);
        record->field_B08 = x18;
        auto* find23 = exe::ScenePropertyBag_Find(value_C5, s32(game::exe::var::rdata::rdata_CE60E4));
        const float x19 = find23->type != 0 ? floatOf(find23->field_C) : float(find23->field_C);
        record->field_B0C = x19;
        if (g_F88A0C != 0) exe::Color_LinearizeRgbGamma22(color4);
        auto* result5 = exe::ScenePropertyBag_FindByCString_B(value_C, kText__1UWRefractionTint);
        const s32 value_C6 = result5->field_C;
        auto* find24 = exe::ScenePropertyBag_Find(value_C6, s32(game::exe::var::rdata::rdata_CE60EC));
        const float x20 = find24->type != 0 ? floatOf(find24->field_C) : float(find24->field_C);
        auto* color5 = &record->field_B14;
        color5->field_0 = x20;
        auto* find25 = exe::ScenePropertyBag_Find(value_C6, s32(game::exe::var::rdata::rdata_CE60E8));
        const float x21 = find25->type != 0 ? floatOf(find25->field_C) : float(find25->field_C);
        record->field_B18 = x21;
        auto* find26 = exe::ScenePropertyBag_Find(value_C6, s32(game::exe::var::rdata::rdata_CE60E4));
        const float x22 = find26->type != 0 ? floatOf(find26->field_C) : float(find26->field_C);
        record->field_B1C = x22;
        if (g_F88A0C != 0) exe::Color_LinearizeRgbGamma22(color5);
        auto* find27 = exe::ScenePropertyBag_Find(value_C, kText__2RefractionTintExponent);
        const float x23 = find27->type != 0 ? floatOf(find27->field_C) : float(find27->field_C);
        record->field_B44 = x23;
        auto* find28 = exe::ScenePropertyBag_Find(value_C, kText__2RefractionTintPower);
        const float x24 = find28->type != 0 ? floatOf(find28->field_C) : float(find28->field_C);
        record->field_B48 = x24;
        auto* find29 = exe::ScenePropertyBag_Find(value_C, kText__2DeepWaterRefractionExponent);
        const float x25 = find29->type != 0 ? floatOf(find29->field_C) : float(find29->field_C);
        record->field_B4C = x25;
        auto* find30 = exe::ScenePropertyBag_Find(value_C, kText__2DeepWaterRefractionTintPower);
        const float x26 = find30->type != 0 ? floatOf(find30->field_C) : float(find30->field_C);
        record->field_B50 = x26;
        auto* find31 = exe::ScenePropertyBag_Find(value_C, kText__9ShadowStrength);
        const float x27 = find31->type != 0 ? floatOf(find31->field_C) : float(find31->field_C);
        record->field_B40 = x27;
        auto* find32 = exe::ScenePropertyBag_Find(value_C, kText__3RefractionMaxDepth);
        const float x28 = find32->type != 0 ? floatOf(find32->field_C) : float(find32->field_C);
        record->field_B54 = x28;
        auto* find33 = exe::ScenePropertyBag_Find(value_C, kText__3RefractionDepthFadeRange);
        const float x29 = find33->type != 0 ? floatOf(find33->field_C) : float(find33->field_C);
        record->field_B58 = x29;
        auto* result6 = exe::ScenePropertyBag_FindByCString_B(value_C, kText_RefrSpecularColor);
        const s32 value_C7 = result6->field_C;
        auto* find34 = exe::ScenePropertyBag_Find(value_C7, s32(game::exe::var::rdata::rdata_CE60EC));
        const float x30 = find34->type != 0 ? floatOf(find34->field_C) : float(find34->field_C);
        auto* color6 = &record->field_B74;
        color6->field_0 = x30;
        auto* find35 = exe::ScenePropertyBag_Find(value_C7, s32(game::exe::var::rdata::rdata_CE60E8));
        const float x31 = find35->type != 0 ? floatOf(find35->field_C) : float(find35->field_C);
        record->field_B78 = x31;
        auto* find36 = exe::ScenePropertyBag_Find(value_C7, s32(game::exe::var::rdata::rdata_CE60E4));
        const float x33 = find36->type != 0 ? floatOf(find36->field_C) : float(find36->field_C);
        record->field_B7C = x33;
        if (g_F88A0C != 0) exe::Color_LinearizeRgbGamma22(color6);
        auto* find37 = exe::ScenePropertyBag_Find(value_C, kText__4FresnelExponent);
        const float x34 = find37->type != 0 ? floatOf(find37->field_C) : float(find37->field_C);
        record->field_B5C = x34;
        auto* find38 = exe::ScenePropertyBag_Find(value_C, kText__4FresnelScale);
        const float x35 = find38->type != 0 ? floatOf(find38->field_C) : float(find38->field_C);
        record->field_B60 = x35;
        auto* find39 = exe::ScenePropertyBag_Find(value_C, kText__4FresnelOffset);
        const float x36 = find39->type != 0 ? floatOf(find39->field_C) : float(find39->field_C);
        record->field_B64 = x36;
        auto* find40 = exe::ScenePropertyBag_Find(value_C, kText__5ShoreFadeDepth);
        const float x37 = find40->type != 0 ? floatOf(find40->field_C) : float(find40->field_C);
        record->field_B68 = x37;
        auto* find41 = exe::ScenePropertyBag_Find(value_C, kText__5ShoreFadeRange);
        const float x38 = find41->type != 0 ? floatOf(find41->field_C) : float(find41->field_C);
        record->field_B6C = x38;
        auto* find42 = exe::ScenePropertyBag_Find(value_C, kText__5ShoreFadePower);
        const float x39 = find42->type != 0 ? floatOf(find42->field_C) : float(find42->field_C);
        record->field_B70 = x39;
        auto* find43 = exe::ScenePropertyBag_Find(value_C, kText_UnderWaterRefrIndex);
        const float x40 = find43->type != 0 ? floatOf(find43->field_C) : float(find43->field_C);
        record->field_B84 = x40;
        auto* find44 = exe::ScenePropertyBag_Find(value_C, kText__6ReflectionMultiplier);
        const float x41 = find44->type != 0 ? floatOf(find44->field_C) : float(find44->field_C);
        record->field_BBC = x41;
        auto* find45 = exe::ScenePropertyBag_Find(value_C, kText__6FinalMultiplier);
        const float x42 = find45->type != 0 ? floatOf(find45->field_C) : float(find45->field_C);
        record->field_BC0 = x42;
    }
    auto* find46 = exe::ScenePropertyBag_Find(self, kText_Waves);
    if (find46->type == 6) {
        auto* find47 = exe::ScenePropertyBag_Find(self, kText_Waves);
        const s32 value_C8 = find47->field_C;
        auto* find48 = exe::ScenePropertyBag_Find(value_C8, kText_WindDirection);
        const float x43 = find48->type != 0 ? floatOf(find48->field_C) : float(find48->field_C);
        record->field_9DC = x43;
        auto* find49 = exe::ScenePropertyBag_Find(value_C8, kText_WindSpeed);
        const float x44 = find49->type != 0 ? floatOf(find49->field_C) : float(find49->field_C);
        record->field_9E0 = x44;
        auto* find50 = exe::ScenePropertyBag_Find(value_C8, kText_WaveHeight);
        const float x45 = find50->type != 0 ? floatOf(find50->field_C) : float(find50->field_C);
        record->field_9E4 = x45;
        g_109FF00 = x45;
        auto* find51 = exe::ScenePropertyBag_Find(value_C8, kText_ChoppyWavesFactor);
        const float x46 = find51->type != 0 ? floatOf(find51->field_C) : float(find51->field_C);
        record->field_9E8 = x46;
        g_109FF04 = x46;
        auto* find52 = exe::ScenePropertyBag_Find(value_C8, kText_HeightScale);
        const float x47 = find52->type != 0 ? floatOf(find52->field_C) : float(find52->field_C);
        record->field_9EC = x47;
        auto* find53 = exe::ScenePropertyBag_Find(value_C8, kText_Falloff);
        const float x48 = find53->type != 0 ? floatOf(find53->field_C) : float(find53->field_C);
        record->field_9BC = x48;
        auto* find54 = exe::ScenePropertyBag_Find(value_C8, kText_LayerScale);
        const float x49 = find54->type != 0 ? floatOf(find54->field_C) : float(find54->field_C);
        record->field_9C0 = x49;
        auto* find55 = exe::ScenePropertyBag_Find(value_C8, kText_TimeScale);
        const float x50 = find55->type != 0 ? floatOf(find55->field_C) : float(find55->field_C);
        record->field_9C4 = x50;
        auto* find56 = exe::ScenePropertyBag_Find(value_C8, kText__1WaveDampeningDepth);
        const float x51 = find56->type != 0 ? floatOf(find56->field_C) : float(find56->field_C);
        record->field_9C8 = x51;
        auto* find57 = exe::ScenePropertyBag_Find(value_C8, kText__1WaveDampeningPower);
        const float x52 = find57->type != 0 ? floatOf(find57->field_C) : float(find57->field_C);
        record->field_9CC = x52;
        auto* find58 = exe::ScenePropertyBag_Find(value_C8, kText__1WaveDampeningScale);
        const float x53 = find58->type != 0 ? floatOf(find58->field_C) : float(find58->field_C);
        record->field_9D0 = x53;
        const s32 stringValue = exe::SceneProperty_GetStringValue(exe::ScenePropertyBag_Find(value_C8, kText__1WaveDampModel));
        auto* string = &record->field_9D4;
        s32 value{};
        if (stringValue == 0) {
            value = 0;
        }
        else {
            value = s32(std::strlen(as<char>(pointer<void>(stringValue))));
        }
        exe::NativeString_Resize(string, value, 0);
        auto* characters = string->characters.get();
        if (characters) std::memcpy(characters, pointer<void>(stringValue), u32(string->length));
    }
    auto* find59 = exe::ScenePropertyBag_Find(self, kText_NormalMaps);
    if (find59->type == 6) {
        auto* find60 = exe::ScenePropertyBag_Find(self, kText_NormalMaps);
        const s32 value_C9 = find60->field_C;
        auto* find61 = exe::ScenePropertyBag_Find(value_C9, kText_layer0_Scale);
        const float x54 = find61->type != 0 ? floatOf(find61->field_C) : float(find61->field_C);
        record->field_BF0 = x54;
        auto* find62 = exe::ScenePropertyBag_Find(value_C9, kText_layer0_ScrollSpeed);
        const float x55 = find62->type != 0 ? floatOf(find62->field_C) : float(find62->field_C);
        record->field_C00 = x55;
        auto* find63 = exe::ScenePropertyBag_Find(value_C9, kText_layer1_Scale);
        const float x56 = find63->type != 0 ? floatOf(find63->field_C) : float(find63->field_C);
        record->field_BF4 = x56;
        auto* find64 = exe::ScenePropertyBag_Find(value_C9, kText_layer1_ScrollSpeed);
        const float x57 = find64->type != 0 ? floatOf(find64->field_C) : float(find64->field_C);
        record->field_C04 = x57;
        auto* find65 = exe::ScenePropertyBag_Find(value_C9, kText_layer2_Scale);
        const float x58 = find65->type != 0 ? floatOf(find65->field_C) : float(find65->field_C);
        record->field_BF8 = x58;
        auto* find66 = exe::ScenePropertyBag_Find(value_C9, kText_layer2_ScrollSpeed);
        const float x59 = find66->type != 0 ? floatOf(find66->field_C) : float(find66->field_C);
        record->field_C08 = x59;
        const s32 stringValue2 = exe::SceneProperty_GetStringValue(exe::ScenePropertyBag_Find(value_C9, kText_Texture));
        auto* string2 = &record->field_C10;
        s32 value2{};
        if (stringValue2 == 0) {
            value2 = 0;
        }
        else {
            value2 = s32(std::strlen(as<char>(pointer<void>(stringValue2))));
        }
        exe::NativeString_Resize(string2, value2, 0);
        auto* characters2 = string2->characters.get();
        if (characters2) std::memcpy(characters2, pointer<void>(stringValue2), u32(string2->length));
    }
    auto* find67 = exe::ScenePropertyBag_Find(self, kText_Foam);
    if (find67->type == 6) {
        auto* find68 = exe::ScenePropertyBag_Find(self, kText_Foam);
        const s32 value_C10 = find68->field_C;
        auto* find69 = exe::ScenePropertyBag_Find(value_C10, kText_UseFoam);
        record->field_99C = part<u8>(find69->field_C, 0);
        auto* find70 = exe::ScenePropertyBag_Find(value_C10, kText_ScrollSpeed);
        const float x60 = find70->type != 0 ? floatOf(find70->field_C) : float(find70->field_C);
        record->field_990 = x60;
        auto* find71 = exe::ScenePropertyBag_Find(value_C10, kText_NoiseScrollSpeed);
        const float x61 = find71->type != 0 ? floatOf(find71->field_C) : float(find71->field_C);
        record->field_994 = x61;
        auto* find72 = exe::ScenePropertyBag_Find(value_C10, kText_Height);
        const float x62 = find72->type != 0 ? floatOf(find72->field_C) : float(find72->field_C);
        record->field_9A0 = x62;
        auto* find73 = exe::ScenePropertyBag_Find(value_C10, kText_FadeRange);
        const float x63 = find73->type != 0 ? floatOf(find73->field_C) : float(find73->field_C);
        record->field_998 = x63;
        auto* find74 = exe::ScenePropertyBag_Find(value_C10, kText_Scale);
        const float x64 = find74->type != 0 ? floatOf(find74->field_C) : float(find74->field_C);
        record->field_9A4 = x64;
        auto* find75 = exe::ScenePropertyBag_Find(value_C10, kText_NoiseScale);
        const float x65 = find75->type != 0 ? floatOf(find75->field_C) : float(find75->field_C);
        record->field_9A8 = x65;
        const s32 stringValue3 = exe::SceneProperty_GetStringValue(exe::ScenePropertyBag_Find(value_C10, kText_Texture));
        auto* string3 = &record->field_9AC;
        s32 value3{};
        if (stringValue3 == 0) {
            value3 = 0;
        }
        else {
            value3 = s32(std::strlen(as<char>(pointer<void>(stringValue3))));
        }
        exe::NativeString_Resize(string3, value3, 0);
        auto* characters3 = string3->characters.get();
        if (characters3) std::memcpy(characters3, pointer<void>(stringValue3), u32(string3->length));
        const s32 stringValue4 = exe::SceneProperty_GetStringValue(exe::ScenePropertyBag_Find(value_C10, kText_NoiseTexture));
        auto* string4 = &record->field_9B4;
        s32 value4{};
        if (stringValue4 == 0) {
            value4 = 0;
        }
        else {
            value4 = s32(std::strlen(as<char>(pointer<void>(stringValue4))));
        }
        exe::NativeString_Resize(string4, value4, 0);
        auto* characters4 = string4->characters.get();
        if (characters4) std::memcpy(characters4, pointer<void>(stringValue4), u32(string4->length));
    }
    if (exe::ScenePropertyBag_Find(self, kText_Caustics)) {
        auto* find76 = exe::ScenePropertyBag_Find(self, kText_Caustics);
        const s32 value_C11 = find76->field_C;
        if (exe::ScenePropertyBag_FindByCString_A(value_C11, kText_CausticsColor) != 0) {
            auto* result7 = exe::ScenePropertyBag_FindByCString_B(value_C11, kText_CausticsColor);
            const s32 value_C12 = result7->field_C;
            auto* find77 = exe::ScenePropertyBag_Find(value_C12, s32(game::exe::var::rdata::rdata_CE60EC));
            const float x66 = find77->type != 0 ? floatOf(find77->field_C) : float(find77->field_C);
            auto* color7 = &record->field_ABC;
            color7->field_0 = x66;
            auto* find78 = exe::ScenePropertyBag_Find(value_C12, s32(game::exe::var::rdata::rdata_CE60E8));
            const float x67 = find78->type != 0 ? floatOf(find78->field_C) : float(find78->field_C);
            record->field_AC0 = x67;
            auto* find79 = exe::ScenePropertyBag_Find(value_C12, s32(game::exe::var::rdata::rdata_CE60E4));
            const float x68 = find79->type != 0 ? floatOf(find79->field_C) : float(find79->field_C);
            record->field_AC4 = x68;
            if (g_F88A0C != 0) exe::Color_LinearizeRgbGamma22(color7);
        }
        if (exe::ScenePropertyBag_Find(value_C11, kText_CausticsScale)) {
            auto* find80 = exe::ScenePropertyBag_Find(value_C11, kText_CausticsScale);
            const float x69 = find80->type != 0 ? floatOf(find80->field_C) : float(find80->field_C);
            record->field_AB8 = x69;
        }
        if (exe::ScenePropertyBag_Find(value_C11, kText_CausticsType)) {
            exe::NativeString_AssignCString(&record->field_ACC, exe::SceneProperty_GetStringValue(exe::ScenePropertyBag_Find(value_C11, kText_CausticsType)));
        }
    }
    if (exe::ScenePropertyBag_Find(self, kText_Fog)) {
        auto* find81 = exe::ScenePropertyBag_Find(self, kText_Fog);
        const s32 value_C13 = find81->field_C;
        if (value_C13 != 0) {
            if (exe::ScenePropertyBag_Find(value_C13, kText_UWExpDistMaxdist)) {
                auto* find82 = exe::ScenePropertyBag_Find(value_C13, kText_UWExpDistMaxdist);
                const float x70 = find82->type != 0 ? floatOf(find82->field_C) : float(find82->field_C);
                record->field_A94 = x70;
            }
            if (exe::ScenePropertyBag_Find(value_C13, kText_UWExpDistMinvalue)) {
                auto* find83 = exe::ScenePropertyBag_Find(value_C13, kText_UWExpDistMinvalue);
                const float x71 = find83->type != 0 ? floatOf(find83->field_C) : float(find83->field_C);
                record->field_A98 = x71 * 0.01f;
            }
            if (exe::ScenePropertyBag_Find(value_C13, kText_UWExpHeightCutdepth)) {
                auto* find84 = exe::ScenePropertyBag_Find(value_C13, kText_UWExpHeightCutdepth);
                const float x72 = find84->type != 0 ? floatOf(find84->field_C) : float(find84->field_C);
                record->field_A9C = x72;
            }
            if (exe::ScenePropertyBag_Find(value_C13, kText_UWExpHeightMaxdepth)) {
                auto* find85 = exe::ScenePropertyBag_Find(value_C13, kText_UWExpHeightMaxdepth);
                const float x73 = find85->type != 0 ? floatOf(find85->field_C) : float(find85->field_C);
                record->field_AA0 = x73;
            }
            if (exe::ScenePropertyBag_Find(value_C13, kText_UWExpHeightMaxvalue)) {
                auto* find86 = exe::ScenePropertyBag_Find(value_C13, kText_UWExpHeightMaxvalue);
                const float x74 = find86->type != 0 ? floatOf(find86->field_C) : float(find86->field_C);
                record->field_AA4 = x74 * 0.01f;
            }
            if (exe::ScenePropertyBag_FindByCString_A(value_C13, kText_UWFogColor) != 0) {
                auto* result8 = exe::ScenePropertyBag_FindByCString_B(value_C13, kText_UWFogColor);
                const s32 value_C14 = result8->field_C;
                if (value_C14 != 0) {
                    auto* find87 = exe::ScenePropertyBag_Find(value_C14, s32(game::exe::var::rdata::rdata_CE60EC));
                    const float x75 = find87->type != 0 ? floatOf(find87->field_C) : float(find87->field_C);
                    auto* color8 = &record->field_AA8;
                    color8->field_0 = x75;
                    auto* find88 = exe::ScenePropertyBag_Find(value_C14, s32(game::exe::var::rdata::rdata_CE60E8));
                    const float x76 = find88->type != 0 ? floatOf(find88->field_C) : float(find88->field_C);
                    record->field_AAC = x76;
                    auto* find89 = exe::ScenePropertyBag_Find(value_C14, s32(game::exe::var::rdata::rdata_CE60E4));
                    const float x77 = find89->type != 0 ? floatOf(find89->field_C) : float(find89->field_C);
                    record->field_AB0 = x77;
                    auto* find90 = exe::ScenePropertyBag_Find(value_C14, s32(game::exe::var::rdata::rdata_CE9304));
                    const float x78 = find90->type != 0 ? floatOf(find90->field_C) : float(find90->field_C);
                    exe::Color_ScaleRgbaByScalar(color8, x78);
                    auto* find91 = exe::ScenePropertyBag_Find(value_C14, kText_MaxDarken);
                    const float x79 = find91->type != 0 ? floatOf(find91->field_C) : float(find91->field_C);
                    record->field_AB4 = x79;
                    if (g_F88A0C != 0) exe::Color_LinearizeRgbGamma22(color8);
                }
            }
        }
    }
    auto* find92 = exe::ScenePropertyBag_Find(self, kText_WaterParticle);
    if (find92 && find92->type == 6) exe::SceneRecord_ReadAnimatedTextureFrames(find92->field_C, record);
    auto* find93 = exe::ScenePropertyBag_Find(self, kText_Beam);
    if (find93 && find93->type == 6) exe::SceneRecord_ReadWaterBeamParticles(find93->field_C, record);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::BSP_SceneRecord_ReadWaterProperties), "auto_ocean", "SceneRecord_ReadWaterProperties", GAME_REGISTERS(SceneRecord_ReadWaterProperties)},
};
extern "C" const x32::Fn k3a_004EB9B0 = GAME_REGISTERS(SceneRecord_ReadWaterProperties); extern "C" void k3_004EB9B0(x32::Cpu& c) { k3a_004EB9B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
