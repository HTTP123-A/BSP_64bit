// xrender4ee9e0f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrender4ee9e0f_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrender4ee9e0f {
namespace {
// 4EE9E0
// to polish: long
void SceneRecord_ReadStaticShadowAndShaderTextures(SceneRecord* self, s32 extra) {
    String string{};
    string.length = extra;
    if (exe::ScenePropertyBag_FindByCString_A(self, kText_a_UW_Coral_Sand_Slope) != 0) {
        auto* find = exe::ScenePropertyBag_Find(self, kText_a_UW_Coral_Sand_Slope);
        const float x = find->type != 0 ? find->field_C : float(s32(bitsOf(find->field_C)));
        g_E188F8 = x;
    }
    if (exe::ScenePropertyBag_FindByCString_A(self, kText_ab_UW_Sand_Rock_Slope) != 0) {
        auto* find2 = exe::ScenePropertyBag_Find(self, kText_ab_UW_Sand_Rock_Slope);
        const float x2 = find2->type != 0 ? find2->field_C : float(s32(bitsOf(find2->field_C)));
        g_E188FC = x2;
    }
    if (exe::ScenePropertyBag_FindByCString_A(self, kText_a_UW_Coral_Sand_Delta) != 0) {
        auto* find3 = exe::ScenePropertyBag_Find(self, kText_a_UW_Coral_Sand_Delta);
        const float x3 = find3->type != 0 ? find3->field_C : float(s32(bitsOf(find3->field_C)));
        g_E18900 = x3;
    }
    if (exe::ScenePropertyBag_FindByCString_A(self, kText_ab_UW_Sand_Rock_Delta) != 0) {
        auto* find4 = exe::ScenePropertyBag_Find(self, kText_ab_UW_Sand_Rock_Delta);
        const float x4 = find4->type != 0 ? find4->field_C : float(s32(bitsOf(find4->field_C)));
        g_E18904 = x4;
    }
    if (exe::ScenePropertyBag_FindByCString_A(self, kText_c_GROUND_Grass_Dirt_Slope) != 0) {
        auto* find5 = exe::ScenePropertyBag_Find(self, kText_c_GROUND_Grass_Dirt_Slope);
        const float x5 = find5->type != 0 ? find5->field_C : float(s32(bitsOf(find5->field_C)));
        g_E188E4 = x5;
    }
    if (exe::ScenePropertyBag_FindByCString_A(self, kText_cb_GROUND_Dirt_Rock_Slope) != 0) {
        auto* find6 = exe::ScenePropertyBag_Find(self, kText_cb_GROUND_Dirt_Rock_Slope);
        const float x6 = find6->type != 0 ? find6->field_C : float(s32(bitsOf(find6->field_C)));
        g_E188E8 = x6;
    }
    if (exe::ScenePropertyBag_FindByCString_A(self, kText_b_SHORE_Sand_Rock_Delta) != 0) {
        auto* find7 = exe::ScenePropertyBag_Find(self, kText_b_SHORE_Sand_Rock_Delta);
        const float x7 = find7->type != 0 ? find7->field_C : float(s32(bitsOf(find7->field_C)));
        g_E188EC = x7;
    }
    if (exe::ScenePropertyBag_FindByCString_A(self, kText_c_GROUND_Grass_Dirt_Delta) != 0) {
        auto* find8 = exe::ScenePropertyBag_Find(self, kText_c_GROUND_Grass_Dirt_Delta);
        const float x8 = find8->type != 0 ? find8->field_C : float(s32(bitsOf(find8->field_C)));
        g_E188F0 = x8;
    }
    if (exe::ScenePropertyBag_FindByCString_A(self, kText_cb_GROUND_Dirt_Rock_Delta) != 0) {
        auto* find9 = exe::ScenePropertyBag_Find(self, kText_cb_GROUND_Dirt_Rock_Delta);
        const float x9 = find9->type != 0 ? find9->field_C : float(s32(bitsOf(find9->field_C)));
        g_E188F4 = x9;
    }
    if (exe::ScenePropertyBag_FindByCString_A(self, kText_d_Shore_Height) != 0) {
        auto* find10 = exe::ScenePropertyBag_Find(self, kText_d_Shore_Height);
        const float x10 = find10->type != 0 ? find10->field_C : float(s32(bitsOf(find10->field_C)));
        g_E18928 = x10;
    }
    if (exe::ScenePropertyBag_FindByCString_A(self, kText_d_Dirt_Height) != 0) {
        auto* find11 = exe::ScenePropertyBag_Find(self, kText_d_Dirt_Height);
        const float x11 = find11->type != 0 ? find11->field_C : float(s32(bitsOf(find11->field_C)));
        g_E1892C = x11;
    }
    if (exe::ScenePropertyBag_FindByCString_A(self, kText_e_TerrSlope_Scale) != 0) {
        auto* find12 = exe::ScenePropertyBag_Find(self, kText_e_TerrSlope_Scale);
        const float x12 = find12->type != 0 ? find12->field_C : float(s32(bitsOf(find12->field_C)));
        g_E1894C = x12;
    }
    if (exe::ScenePropertyBag_FindByCString_A(self, kText_e_UV_Scale) != 0) {
        auto* find13 = exe::ScenePropertyBag_Find(self, kText_e_UV_Scale);
        const float x13 = find13->type != 0 ? find13->field_C : float(s32(bitsOf(find13->field_C)));
        g_E18950 = x13;
    }
    if (exe::ScenePropertyBag_FindByCString_A(self, kText_e_MaskUV_Scale) != 0) {
        auto* find14 = exe::ScenePropertyBag_Find(self, kText_e_MaskUV_Scale);
        const float x14 = find14->type != 0 ? find14->field_C : float(s32(bitsOf(find14->field_C)));
        g_E18954 = x14;
    }
    if (exe::ScenePropertyBag_FindByCString_A(self, kText_eb_UW_TerrSlope_Scale) != 0) {
        auto* find15 = exe::ScenePropertyBag_Find(self, kText_eb_UW_TerrSlope_Scale);
        const float x15 = find15->type != 0 ? find15->field_C : float(s32(bitsOf(find15->field_C)));
        g_E18958 = x15;
    }
    if (exe::ScenePropertyBag_FindByCString_A(self, kText_eb_UW_UV_Scale) != 0) {
        auto* find16 = exe::ScenePropertyBag_Find(self, kText_eb_UW_UV_Scale);
        const float x16 = find16->type != 0 ? find16->field_C : float(s32(bitsOf(find16->field_C)));
        g_E1895C = x16;
    }
    if (exe::ScenePropertyBag_FindByCString_A(self, kText_x_Slope_Noise_Divisor) != 0) {
        auto* find17 = exe::ScenePropertyBag_Find(self, kText_x_Slope_Noise_Divisor);
        const float x17 = find17->type != 0 ? find17->field_C : float(s32(bitsOf(find17->field_C)));
        g_E18938 = x17;
    }
    if (exe::ScenePropertyBag_FindByCString_A(self, kText_x_Slope_Noise_Scaler) != 0) {
        auto* find18 = exe::ScenePropertyBag_Find(self, kText_x_Slope_Noise_Scaler);
        const float x18 = find18->type != 0 ? find18->field_C : float(s32(bitsOf(find18->field_C)));
        g_E1893C = x18;
    }
    if (exe::ScenePropertyBag_FindByCString_A(self, kText_x_Noise_UVmul) != 0) {
        auto* find19 = exe::ScenePropertyBag_Find(self, kText_x_Noise_UVmul);
        const float x19 = find19->type != 0 ? find19->field_C : float(s32(bitsOf(find19->field_C)));
        g_E18940 = x19;
    }
    if (exe::ScenePropertyBag_FindByCString_A(self, kText_x_Height_Noise_Divisor) != 0) {
        auto* find20 = exe::ScenePropertyBag_Find(self, kText_x_Height_Noise_Divisor);
        const float x20 = find20->type != 0 ? find20->field_C : float(s32(bitsOf(find20->field_C)));
        g_E18944 = x20;
    }
    if (exe::ScenePropertyBag_FindByCString_A(self, kText_x_Height_Noise_Scaler) != 0) {
        auto* find21 = exe::ScenePropertyBag_Find(self, kText_x_Height_Noise_Scaler);
        const float x21 = find21->type != 0 ? find21->field_C : float(s32(bitsOf(find21->field_C)));
        g_E18948 = x21;
    }
    if (exe::ScenePropertyBag_FindByCString_A(self, kText_f_NmPower_Coral) != 0) {
        auto* find22 = exe::ScenePropertyBag_Find(self, kText_f_NmPower_Coral);
        const float x22 = find22->type != 0 ? find22->field_C : float(s32(bitsOf(find22->field_C)));
        g_E18908 = x22;
    }
    if (exe::ScenePropertyBag_FindByCString_A(self, kText_f_NmPower_Sand) != 0) {
        auto* find23 = exe::ScenePropertyBag_Find(self, kText_f_NmPower_Sand);
        const float x23 = find23->type != 0 ? find23->field_C : float(s32(bitsOf(find23->field_C)));
        g_E1890C = x23;
    }
    if (exe::ScenePropertyBag_FindByCString_A(self, kText_f_NmPower_Grass) != 0) {
        auto* find24 = exe::ScenePropertyBag_Find(self, kText_f_NmPower_Grass);
        const float x24 = find24->type != 0 ? find24->field_C : float(s32(bitsOf(find24->field_C)));
        g_E18910 = x24;
    }
    if (exe::ScenePropertyBag_FindByCString_A(self, kText_f_NmPower_Dirt) != 0) {
        auto* find25 = exe::ScenePropertyBag_Find(self, kText_f_NmPower_Dirt);
        const float x25 = find25->type != 0 ? find25->field_C : float(s32(bitsOf(find25->field_C)));
        g_E18914 = x25;
    }
    if (exe::ScenePropertyBag_FindByCString_A(self, kText_f_NmPower_Rock) != 0) {
        auto* find26 = exe::ScenePropertyBag_Find(self, kText_f_NmPower_Rock);
        const float x26 = find26->type != 0 ? find26->field_C : float(s32(bitsOf(find26->field_C)));
        g_E18918 = x26;
    }
    auto* result = exe::ScenePropertyBag_FindByCString_B(self, kText_h_UW_Color0);
    auto* scenePropertyBag_C = result->scenePropertyBag_C.get();
    if (scenePropertyBag_C) {
        auto* find27 = exe::ScenePropertyBag_Find(scenePropertyBag_C, s32(game::exe::var::rdata::rdata_CE60EC));
        const float x27 = find27->type != 0 ? find27->field_C : float(s32(bitsOf(find27->field_C)));
        g_E18960 = x27;
        auto* find28 = exe::ScenePropertyBag_Find(scenePropertyBag_C, s32(game::exe::var::rdata::rdata_CE60E8));
        const float x28 = find28->type != 0 ? find28->field_C : float(s32(bitsOf(find28->field_C)));
        g_E18964 = x28;
        auto* find29 = exe::ScenePropertyBag_Find(scenePropertyBag_C, s32(game::exe::var::rdata::rdata_CE60E4));
        const float x29 = find29->type != 0 ? find29->field_C : float(s32(bitsOf(find29->field_C)));
        g_E18968 = x29;
    }
    auto* result2 = exe::ScenePropertyBag_FindByCString_B(self, kText_h_UW_Color1);
    auto* scenePropertyBag_C2 = result2->scenePropertyBag_C.get();
    if (scenePropertyBag_C2) {
        auto* find30 = exe::ScenePropertyBag_Find(scenePropertyBag_C2, s32(game::exe::var::rdata::rdata_CE60EC));
        const float x30 = find30->type != 0 ? find30->field_C : float(s32(bitsOf(find30->field_C)));
        g_E18970 = x30;
        auto* find31 = exe::ScenePropertyBag_Find(scenePropertyBag_C2, s32(game::exe::var::rdata::rdata_CE60E8));
        const float x31 = find31->type != 0 ? find31->field_C : float(s32(bitsOf(find31->field_C)));
        g_E18974 = x31;
        auto* find32 = exe::ScenePropertyBag_Find(scenePropertyBag_C2, s32(game::exe::var::rdata::rdata_CE60E4));
        const float x33 = find32->type != 0 ? find32->field_C : float(s32(bitsOf(find32->field_C)));
        g_E18978 = x33;
    }
    auto* result3 = exe::ScenePropertyBag_FindByCString_B(self, kText_h_UW_Color2);
    auto* scenePropertyBag_C3 = result3->scenePropertyBag_C.get();
    if (scenePropertyBag_C3) {
        auto* find33 = exe::ScenePropertyBag_Find(scenePropertyBag_C3, s32(game::exe::var::rdata::rdata_CE60EC));
        const float x34 = find33->type != 0 ? find33->field_C : float(s32(bitsOf(find33->field_C)));
        g_E18980 = x34;
        auto* find34 = exe::ScenePropertyBag_Find(scenePropertyBag_C3, s32(game::exe::var::rdata::rdata_CE60E8));
        const float x35 = find34->type != 0 ? find34->field_C : float(s32(bitsOf(find34->field_C)));
        g_E18984 = x35;
        auto* find35 = exe::ScenePropertyBag_Find(scenePropertyBag_C3, s32(game::exe::var::rdata::rdata_CE60E4));
        const float x36 = find35->type != 0 ? find35->field_C : float(s32(bitsOf(find35->field_C)));
        g_E18988 = x36;
    }
    auto* result4 = exe::ScenePropertyBag_FindByCString_B(self, kText_i_UW_subtypes);
    auto* scenePropertyBag_C4 = result4->scenePropertyBag_C.get();
    if (scenePropertyBag_C4) {
        auto* result5 = exe::ScenePropertyBag_FindByCString_B(scenePropertyBag_C4, kText_coral_subtypes);
        auto* scenePropertyBag_C5 = result5->scenePropertyBag_C.get();
        auto* find36 = exe::ScenePropertyBag_Find(scenePropertyBag_C5, kText_c0_width);
        const float x37 = find36->type != 0 ? find36->field_C : float(s32(bitsOf(find36->field_C)));
        g_E18894 = x37;
        auto* find37 = exe::ScenePropertyBag_Find(scenePropertyBag_C5, kText_c0c1_delta);
        const float x38 = find37->type != 0 ? find37->field_C : float(s32(bitsOf(find37->field_C)));
        g_E18898 = x38;
        auto* find38 = exe::ScenePropertyBag_Find(scenePropertyBag_C5, kText_c1_width);
        const float x39 = find38->type != 0 ? find38->field_C : float(s32(bitsOf(find38->field_C)));
        g_E1889C = x39;
        auto* find39 = exe::ScenePropertyBag_Find(scenePropertyBag_C5, kText_c1c2_delta);
        const float x40 = find39->type != 0 ? find39->field_C : float(s32(bitsOf(find39->field_C)));
        g_E188A0 = x40;
        auto* find40 = exe::ScenePropertyBag_Find(scenePropertyBag_C5, kText_c2_width);
        const float x41 = find40->type != 0 ? find40->field_C : float(s32(bitsOf(find40->field_C)));
        g_E188A4 = x41;
        auto* object = pointer<Object_6>(game::exe::var::data::data_E18894);
        for (;;) {
            auto* object2 = advance(object, 4);
            at<float>(object2, -4) = object->field_0 * 0.01f;
            if (s32(addressOf(object2)) >= s32(game::exe::var::theGame)) break;
            object = object2;
        }
        auto* result6 = exe::ScenePropertyBag_FindByCString_B(scenePropertyBag_C4, kText_rock_subtypes);
        auto* scenePropertyBag_C6 = result6->scenePropertyBag_C.get();
        auto* find41 = exe::ScenePropertyBag_Find(scenePropertyBag_C6, kText_r0_width);
        const float x42 = find41->type != 0 ? find41->field_C : float(s32(bitsOf(find41->field_C)));
        g_E1886C = x42;
        auto* find42 = exe::ScenePropertyBag_Find(scenePropertyBag_C6, kText_r0r1_delta);
        const float x43 = find42->type != 0 ? find42->field_C : float(s32(bitsOf(find42->field_C)));
        g_E18870 = x43;
        auto* find43 = exe::ScenePropertyBag_Find(scenePropertyBag_C6, kText_r1_width);
        const float x44 = find43->type != 0 ? find43->field_C : float(s32(bitsOf(find43->field_C)));
        g_E18874 = x44;
        auto* find44 = exe::ScenePropertyBag_Find(scenePropertyBag_C6, kText_r1r2_delta);
        const float x45 = find44->type != 0 ? find44->field_C : float(s32(bitsOf(find44->field_C)));
        g_E18878 = x45;
        auto* find45 = exe::ScenePropertyBag_Find(scenePropertyBag_C6, kText_r2_width);
        const float x46 = find45->type != 0 ? find45->field_C : float(s32(bitsOf(find45->field_C)));
        g_E1887C = x46;
        auto* object3 = pointer<Object_7>(game::exe::var::data::data_E1886C);
        for (;;) {
            auto* object4 = advance(object3, 4);
            at<float>(object4, -4) = object3->field_0 * 0.01f;
            if (s32(addressOf(object4)) >= s32(game::exe::var::data::data_E18880)) break;
            object3 = object4;
        }
    }
    auto* result7 = exe::ScenePropertyBag_FindByCString_B(self, kText_i_SHORE_subtypes);
    if (result7->scenePropertyBag_C) {
        auto* result8 = exe::ScenePropertyBag_FindByCString_B(scenePropertyBag_C4, kText_rock_subtypes);
        auto* scenePropertyBag_C7 = result8->scenePropertyBag_C.get();
        auto* find46 = exe::ScenePropertyBag_Find(scenePropertyBag_C7, kText_r0_width);
        const float x47 = find46->type != 0 ? find46->field_C : float(s32(bitsOf(find46->field_C)));
        g_E18844 = x47;
        auto* find47 = exe::ScenePropertyBag_Find(scenePropertyBag_C7, kText_r0r1_delta);
        const float x48 = find47->type != 0 ? find47->field_C : float(s32(bitsOf(find47->field_C)));
        g_E18848 = x48;
        auto* find48 = exe::ScenePropertyBag_Find(scenePropertyBag_C7, kText_r1_width);
        const float x49 = find48->type != 0 ? find48->field_C : float(s32(bitsOf(find48->field_C)));
        g_E1884C = x49;
        auto* find49 = exe::ScenePropertyBag_Find(scenePropertyBag_C7, kText_r1r2_delta);
        const float x50 = find49->type != 0 ? find49->field_C : float(s32(bitsOf(find49->field_C)));
        g_E18850 = x50;
        auto* find50 = exe::ScenePropertyBag_Find(scenePropertyBag_C7, kText_r2_width);
        const float x51 = find50->type != 0 ? find50->field_C : float(s32(bitsOf(find50->field_C)));
        g_E18854 = x51;
        auto* object5 = pointer<Object_8>(game::exe::var::data::data_E18844);
        for (;;) {
            auto* object6 = advance(object5, 4);
            at<float>(object6, -4) = object5->field_0 * 0.01f;
            if (s32(addressOf(object6)) >= s32(game::exe::var::data::data_E18858)) break;
            object5 = object6;
        }
    }
    auto* result9 = exe::ScenePropertyBag_FindByCString_B(self, kText_i_GROUND_subtypes);
    auto* scenePropertyBag_C8 = result9->scenePropertyBag_C.get();
    if (scenePropertyBag_C8) {
        auto* result10 = exe::ScenePropertyBag_FindByCString_B(scenePropertyBag_C8, kText_grass_subtypes);
        auto* scenePropertyBag_C9 = result10->scenePropertyBag_C.get();
        auto* find51 = exe::ScenePropertyBag_Find(scenePropertyBag_C9, kText_g0_width);
        const float x52 = find51->type != 0 ? find51->field_C : float(s32(bitsOf(find51->field_C)));
        g_E18830 = x52;
        auto* find52 = exe::ScenePropertyBag_Find(scenePropertyBag_C9, kText_g0g1_delta);
        const float x53 = find52->type != 0 ? find52->field_C : float(s32(bitsOf(find52->field_C)));
        g_E18834 = x53;
        auto* find53 = exe::ScenePropertyBag_Find(scenePropertyBag_C9, kText_g1_width);
        const float x54 = find53->type != 0 ? find53->field_C : float(s32(bitsOf(find53->field_C)));
        g_E18838 = x54;
        auto* find54 = exe::ScenePropertyBag_Find(scenePropertyBag_C9, kText_g1g2_delta);
        const float x55 = find54->type != 0 ? find54->field_C : float(s32(bitsOf(find54->field_C)));
        g_E1883C = x55;
        auto* find55 = exe::ScenePropertyBag_Find(scenePropertyBag_C9, kText_g2_width);
        const float x56 = find55->type != 0 ? find55->field_C : float(s32(bitsOf(find55->field_C)));
        g_E18840 = x56;
        auto* object7 = pointer<Object_9>(game::exe::var::data::data_E18830);
        for (;;) {
            auto* object8 = advance(object7, 4);
            at<float>(object8, -4) = object7->field_0 * 0.01f;
            if (s32(addressOf(object8)) >= s32(game::exe::var::data::data_E18844)) break;
            object7 = object8;
        }
        auto* result11 = exe::ScenePropertyBag_FindByCString_B(scenePropertyBag_C8, kText_dirt_subtypes);
        auto* scenePropertyBag_C10 = result11->scenePropertyBag_C.get();
        auto* find56 = exe::ScenePropertyBag_Find(scenePropertyBag_C10, kText_d0_width);
        const float x57 = find56->type != 0 ? find56->field_C : float(s32(bitsOf(find56->field_C)));
        g_E1881C = x57;
        auto* find57 = exe::ScenePropertyBag_Find(scenePropertyBag_C10, kText_d0d1_delta);
        const float x58 = find57->type != 0 ? find57->field_C : float(s32(bitsOf(find57->field_C)));
        g_E18820 = x58;
        auto* find58 = exe::ScenePropertyBag_Find(scenePropertyBag_C10, kText_d1_width);
        const float x59 = find58->type != 0 ? find58->field_C : float(s32(bitsOf(find58->field_C)));
        g_E18824 = x59;
        auto* find59 = exe::ScenePropertyBag_Find(scenePropertyBag_C10, kText_d1d2_delta);
        const float x60 = find59->type != 0 ? find59->field_C : float(s32(bitsOf(find59->field_C)));
        g_E18828 = x60;
        auto* find60 = exe::ScenePropertyBag_Find(scenePropertyBag_C10, kText_d2_width);
        const float x61 = find60->type != 0 ? find60->field_C : float(s32(bitsOf(find60->field_C)));
        g_E1882C = x61;
        auto* object9 = pointer<Object_10>(game::exe::var::data::data_E1881C);
        for (;;) {
            auto* object10 = advance(object9, 4);
            at<float>(object10, -4) = object9->field_0 * 0.01f;
            if (s32(addressOf(object10)) >= s32(game::exe::var::data::data_E18830)) break;
            object9 = object10;
        }
        auto* result12 = exe::ScenePropertyBag_FindByCString_B(scenePropertyBag_C8, kText_rock_subtypes);
        auto* scenePropertyBag_C11 = result12->scenePropertyBag_C.get();
        auto* find61 = exe::ScenePropertyBag_Find(scenePropertyBag_C11, kText_r0_width);
        const float x62 = find61->type != 0 ? find61->field_C : float(s32(bitsOf(find61->field_C)));
        g_E18808 = x62;
        auto* find62 = exe::ScenePropertyBag_Find(scenePropertyBag_C11, kText_r0r1_delta);
        const float x63 = find62->type != 0 ? find62->field_C : float(s32(bitsOf(find62->field_C)));
        g_E1880C = x63;
        auto* find63 = exe::ScenePropertyBag_Find(scenePropertyBag_C11, kText_r1_width);
        const float x64 = find63->type != 0 ? find63->field_C : float(s32(bitsOf(find63->field_C)));
        g_E18810 = x64;
        auto* find64 = exe::ScenePropertyBag_Find(scenePropertyBag_C11, kText_r1r2_delta);
        const float x65 = find64->type != 0 ? find64->field_C : float(s32(bitsOf(find64->field_C)));
        g_E18814 = x65;
        auto* find65 = exe::ScenePropertyBag_Find(scenePropertyBag_C11, kText_r2_width);
        const float x66 = find65->type != 0 ? find65->field_C : float(s32(bitsOf(find65->field_C)));
        g_E18818 = x66;
        auto* object11 = pointer<Object_11>(game::exe::var::data::data_E18808);
        for (;;) {
            auto* object12 = advance(object11, 4);
            at<float>(object12, -4) = object11->field_0 * 0.01f;
            if (s32(addressOf(object12)) >= s32(game::exe::var::data::data_E1881C)) break;
            object11 = object12;
        }
    }
    String string2{};
    if (exe::ScenePropertyBag_FindByCString_A(self, kText_g_DiffAtlas) != 0) {
        const s32 stringValue = exe::SceneProperty_GetStringValue(exe::ScenePropertyBag_Find(self, kText_g_DiffAtlas));
        string2.length = 0;
        string2.characters.address = 0;
        exe::NativeString_Resize(&string2, s32(std::strlen(as<char>(pointer<void>(stringValue)))), 1);
        auto* characters = string2.characters.get();
        const s32 length2 = string2.length;
        if (characters) std::memcpy(characters, pointer<void>(stringValue), u32(length2 + 1));
        String* string5 = pointer<String>(string.length + 3012);
        if (string5 != &string2) {
            exe::NativeString_Resize(string5, length2, 1);
            if (length2 != 0) std::memcpy(string5->characters.get(), characters, u32(string5->length));
        }
        if (characters) {
            auto* singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
        }
    }
    if (exe::ScenePropertyBag_FindByCString_A(self, kText_g_NormAtlas) != 0) {
        const s32 stringValue2 = exe::SceneProperty_GetStringValue(exe::ScenePropertyBag_Find(self, kText_g_NormAtlas));
        string2.length = 0;
        string2.characters.address = 0;
        exe::NativeString_Resize(&string2, s32(std::strlen(as<char>(pointer<void>(stringValue2)))), 1);
        auto* characters2 = string2.characters.get();
        const s32 length3 = string2.length;
        if (characters2) std::memcpy(characters2, pointer<void>(stringValue2), u32(length3 + 1));
        String* string6 = pointer<String>(string.length + 3020);
        if (string6 != &string2) {
            exe::NativeString_Resize(string6, length3, 1);
            if (length3 != 0) std::memcpy(string6->characters.get(), characters2, u32(string6->length));
        }
        if (characters2) {
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, length3 + 1, 1);
        }
    }
    if (exe::ScenePropertyBag_FindByCString_A(self, kText_g_MaskTexture) != 0) {
        const s32 stringValue3 = exe::SceneProperty_GetStringValue(exe::ScenePropertyBag_Find(self, kText_g_MaskTexture));
        string2.length = 0;
        string2.characters.address = 0;
        exe::NativeString_Resize(&string2, s32(std::strlen(as<char>(pointer<void>(stringValue3)))), 1);
        auto* characters3 = string2.characters.get();
        const s32 length4 = string2.length;
        if (characters3) std::memcpy(characters3, pointer<void>(stringValue3), u32(length4 + 1));
        String* string7 = pointer<String>(string.length + 3028);
        if (string7 != &string2) {
            exe::NativeString_Resize(string7, length4, 1);
            if (length4 != 0) std::memcpy(string7->characters.get(), characters3, u32(string7->length));
        }
        if (characters3) {
            auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters3, length4 + 1, 1);
        }
    }
    if (exe::ScenePropertyBag_FindByCString_A(self, kText_g_NoiseTexture) != 0) {
        const s32 stringValue4 = exe::SceneProperty_GetStringValue(exe::ScenePropertyBag_Find(self, kText_g_NoiseTexture));
        string2.length = 0;
        string2.characters.address = 0;
        exe::NativeString_Resize(&string2, s32(std::strlen(as<char>(pointer<void>(stringValue4)))), 1);
        auto* characters4 = string2.characters.get();
        const s32 length5 = string2.length;
        if (characters4) std::memcpy(characters4, pointer<void>(stringValue4), u32(length5 + 1));
        String* string8 = pointer<String>(string.length + 3036);
        if (string8 != &string2) {
            exe::NativeString_Resize(string8, length5, 1);
            if (length5 != 0) std::memcpy(string8->characters.get(), characters4, u32(string8->length));
        }
        if (characters4) {
            auto* singleton4 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, characters4, length5 + 1, 1);
        }
    }
    if (exe::ScenePropertyBag_FindByCString_A(self, kText_g_StaticShadowTexture) != 0) {
        const s32 stringValue5 = exe::SceneProperty_GetStringValue(exe::ScenePropertyBag_Find(self, kText_g_StaticShadowTexture));
        string2.length = 0;
        string2.characters.address = 0;
        exe::NativeString_Resize(&string2, s32(std::strlen(as<char>(pointer<void>(stringValue5)))), 1);
        auto* characters5 = string2.characters.get();
        const s32 length6 = string2.length;
        if (characters5) std::memcpy(characters5, pointer<void>(stringValue5), u32(length6 + 1));
        String* string9 = pointer<String>(string.length + 3044);
        if (string9 != &string2) {
            exe::NativeString_Resize(string9, length6, 1);
            if (length6 != 0) std::memcpy(string9->characters.get(), characters5, u32(string9->length));
        }
        if (characters5) {
            auto* singleton5 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton5, singleton5, characters5, length6 + 1, 1);
        }
    }
    if (exe::ScenePropertyBag_FindByCString_A(self, kText_ga_StaticShadowShotSize) != 0) {
        auto* find66 = exe::ScenePropertyBag_Find(self, kText_ga_StaticShadowShotSize);
        const float x67 = find66->type != 0 ? find66->field_C : float(s32(bitsOf(find66->field_C)));
        g_E1891C = x67;
    }
    if (exe::ScenePropertyBag_FindByCString_A(self, kText_ga_StaticShadowShotOffsetX) != 0) {
        auto* find67 = exe::ScenePropertyBag_Find(self, kText_ga_StaticShadowShotOffsetX);
        const float x68 = find67->type != 0 ? find67->field_C : float(s32(bitsOf(find67->field_C)));
        g_E18920 = x68;
    }
    if (exe::ScenePropertyBag_FindByCString_A(self, kText_ga_StaticShadowShotOffsetZ) != 0) {
        auto* find68 = exe::ScenePropertyBag_Find(self, kText_ga_StaticShadowShotOffsetZ);
        const float x69 = find68->type != 0 ? find68->field_C : float(s32(bitsOf(find68->field_C)));
        g_E18924 = x69;
    }
    string.construct(pointer<char>(game::exe::var::strings::empty));
    auto* characters6 = string.characters.get();
    auto* object_13 = g_E188A8.get();
    if (object_13->field_5FC != 0) {
        String* string10 = pointer<String>(object_13->field_5FC + 2316);
        if (&string != string10) {
            exe::NativeString_Resize(&string, string10->length, 1);
            characters6 = string.characters.get();
            if (string10->length != 0) std::memcpy(characters6, string10->characters.get(), u32(string.length));
        }
    }
    String string3{};
    String string4{};
    s32 value{};
    if (characters6 && exe::stricmp(characters6, s32(game::exe::var::strings::empty)) != 0) {
        bool leave = false;
        bool leave2 = false;
        bool leave3 = false;
        bool leave4 = false;
        s32 length7 = string.length;
        s32 value2{};
        if (length7 != 0) {
            const s32 value3 = u32(length7) > 0x7FFFFFFFu ? 0x7fffffff : length7 - 1;
            auto* object13 = as<Object_14>(characters6 + value3);
            bool leave5 = false;
            do {
                const s32 value4 = at<u8>(object13, 0);
                Object_15* object14 = nullptr;
                bool leave6 = false;
                for (;;) {
                    if (u8(value4) == object14->field_CE7898) {
                        leave6 = true;
                        break;
                    }
                    object14 = advance(object14, 1);
                    if (s32(addressOf(object14)) >= 1) {
                        if (addressOf(object13) <= addressOf(characters6)) {
                            leave5 = true;
                            break;
                        }
                        object13 = advance(object13, -1);
                        break;
                    }
                }
                if (leave6) break;
            } while (!leave5);
            if (!leave5) {
                value2 = s32(addressOf(object13) - addressOf(characters6));
                if (value2 != -1) leave4 = true;
            }
        }
        if (!leave4) {
            if (length7 == 0) {
                leave2 = true;
            }
            else {
                const s32 length8 = string.length;
                const s32 value5 = u32(length8) > 0x7FFFFFFFu ? 0x7fffffff : length8 - 1;
                auto* object15 = as<Object_14>(characters6 + value5);
                do {
                    const s32 value6 = at<u8>(object15, 0);
                    Object_16* object16 = nullptr;
                    bool leave7 = false;
                    for (;;) {
                        if (u8(value6) == object16->field_CE7894) {
                            leave7 = true;
                            break;
                        }
                        object16 = advance(object16, 1);
                        if (s32(addressOf(object16)) >= 1) {
                            if (addressOf(object15) <= addressOf(characters6)) {
                                leave3 = true;
                                break;
                            }
                            object15 = advance(object15, -1);
                            break;
                        }
                    }
                    if (leave7) break;
                } while (!leave3);
                if (!leave3) {
                    value2 = s32(addressOf(object15) - addressOf(characters6));
                    if (value2 == -1) {
                        leave3 = true;
                    }
                    else {
                        length7 = string.length;
                    }
                }
            }
        }
        if (!leave2 && !leave3) {
            auto* substring = exe::NativeString_Substring(&string, &string2, value2 + 1, length7 - value2 - 5);
            if (&string != substring) {
                exe::NativeString_Resize(&string, substring->length, 1);
                characters6 = string.characters.get();
                if (substring->length != 0) std::memcpy(characters6, substring->characters.get(), u32(string.length));
            }
            string2.destroy();
        }
        char* characters7{};
        s32 length9{};
        if (!leave2 && u32(string.length) > 20u) {
            auto* substring2 = exe::NativeString_Substring(&string, &string2, 0, 20);
            if (&string == substring2) {
                leave = true;
            }
            else {
                exe::NativeString_Resize(&string, substring2->length, 1);
                characters6 = string.characters.get();
                if (substring2->length == 0) {
                    leave = true;
                }
                else {
                    length9 = string.length;
                    characters7 = substring2->characters.get();
                    std::memcpy(characters6, characters7, u32(length9));
                    leave = true;
                }
            }
        }
        if (!leave) {
            auto* substring3 = exe::NativeString_Substring(&string, &string2, 0, string.length);
            if (&string != substring3) {
                exe::NativeString_Resize(&string, substring3->length, 1);
                characters6 = string.characters.get();
                if (substring3->length != 0) {
                    length9 = string.length;
                    characters7 = substring3->characters.get();
                    std::memcpy(characters6, characters7, u32(length9));
                }
            }
        }
        string2.destroy();
        string2.construct(pointer<char>(kText_tga));
        auto* characters8 = string2.characters.get();
        auto* concat = exe::NativeString_Concat(exe::NativeString_ConstructPrefixedHeader(&string4, kText_LUT, 0, &string), &string3, &string2);
        if (&string != concat) {
            exe::NativeString_Resize(&string, concat->length, 1);
            characters6 = string.characters.get();
            if (concat->length != 0) std::memcpy(characters6, concat->characters.get(), u32(string.length));
        }
        string3.destroy();
        string4.destroy();
        if (characters8) {
            const s32 value7 = string2.length + 1;
            auto* singleton6 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton6, singleton6, characters8, value7, 1);
        }
        const s32 length10 = string.length;
        exe::NativeString_Resize(&g_E18990, length10, 1);
        if (length10 != 0) std::memcpy(g_E18990.characters.get(), characters6, u32(g_E18990.length));
        if (!characters6) return;
        value = length10 + 1;
    }
    else {
        if (!characters6) return;
        value = string.length + 1;
    }
    auto* singleton7 = exe::SizedStoragePool_GetSingleton(0);
    exe::SizedStoragePool_ReturnBlock(singleton7, singleton7, characters6, value, 1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_SceneRecord_ReadStaticShadowAndShaderTexture), "auto_render", "SceneRecord_ReadStaticShadowAndShaderTextures", GAME_REGISTERS(SceneRecord_ReadStaticShadowAndShaderTextures)},
};
extern "C" const x32::Fn k3a_004EE9E0 = GAME_REGISTERS(SceneRecord_ReadStaticShadowAndShaderTextures); extern "C" void k3_004EE9E0(x32::Cpu& c) { k3a_004EE9E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
