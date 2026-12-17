// by hand: fix_menu, 15.12.2026; the judge: proven
#include "movie_camera_track_evaluate_calls.h"

namespace game::menu_movie_camera_track_evaluate {
namespace {
// 798130
// to polish: 57 places without a name, block left with break, long
void MovieCameraTrack_Evaluate(MovieCameraTrack* self) {
    float x_78 = self->field_78;
    float x_3B0 = self->field_74->field_3B0;
    Object_4 local{};
    local.movieCameraTrack_8.address = addressOf(self);
    if (x_78 > x_3B0) x_78 = x_3B0;
    auto* child_0 = self->field_68.field_4->field_0.get();
    const s32 value = addressOf(&self->field_68);
    self->field_64 = 0;
    s32 value2 = value;
    s32 value3 = 0;
    u32 value4 = (1u << 24);
    float x{};
    MovieCameraKeyframe* movieCameraKeyframe_8{};
    float x2{};
    Object_11* child_4{};
    MovieCameraKeyframe* movieCameraKeyframe_82{};
    for (;;) {
        auto* child_42 = pointer<Object_3>(value)->field_4.get();
        if (child_0 == child_42) {
            x = x_78;
            break;
        }
        part<s32>(local.items_0, 0) = value2;
        local.field_4.address = addressOf(child_0);
        ++value3;
        local.field_4.address = child_0->field_0.address;
        if (child_0->movieCameraKeyframe_8->field_F8 != 3) {
            auto* movieCameraTrack_8 = local.movieCameraTrack_8.get();
            if (exe::MovieCameraKeyframe_Step(child_0->movieCameraKeyframe_8, movieCameraTrack_8)) {
                do {
                    movieCameraTrack_8->movieCameraKeyframe_7C.address = child_0->movieCameraKeyframe_8.address;
                    movieCameraTrack_8->field_80 = value3;
                    movieCameraKeyframe_8 = child_0->movieCameraKeyframe_8.get();
                    if ((movieCameraKeyframe_8->field_27 != 0 && 0.0f >= movieCameraKeyframe_8->field_F4) || value4 >> 24 != 0u) {
                        x2 = (x_3B0 - child_0->movieCameraKeyframe_8->field_F0) * 0.99f;
                        if (!(x2 > x_78)) break;
                    }
                    x2 = x_78;
                } while (false);
                auto* child_43 = pointer<Object_3>(value)->field_4.get();
                x_78 = local.field_4.get() != child_43 ? x2 : 0.0f;
                value2 = part<s32>(local.items_0, 0);
                child_0 = local.field_4.get();
                value4 &= ~(0xFFu << 24);
                continue;
            }
            do {
                x = (child_0->movieCameraKeyframe_8->field_F0 - x_3B0) * 0.99f;
                if (x_78 > x) {
                    movieCameraKeyframe_82 = child_0->movieCameraKeyframe_8.get();
                    if (movieCameraKeyframe_82->field_27 == 0 || !(0.0f >= movieCameraKeyframe_82->field_F4)) {
                        child_4 = pointer<Object_3>(value)->field_4.get();
                        if (local.field_4.get() != child_4) {
                            x = x_78;
                            break;
                        }
                    }
                    if (0.0f > x) x = 0.0f;
                }
                else {
                    x = x_78;
                }
            } while (false);
            auto* movieCameraKeyframe_83 = child_0->movieCameraKeyframe_8.get();
            if (movieCameraKeyframe_83->field_27 != 0 && 0.0f >= movieCameraKeyframe_83->field_F4 && child_0->movieCameraKeyframe_8->field_F8 == 0) {
                break;
            }
            x_78 = x;
        }
        value2 = part<s32>(local.items_0, 0);
        child_0 = local.field_4.get();
    }
    const s32 value5 = x > 0.001f ? 5 : 1;
    auto* child_02 = pointer<Object_3>(value)->field_4->field_0.get();
    part<u8>(local.field_4, 0) = 1;
    local.items_0[3] = 1;
    local.items_0[2] = 1;
    local.items_0[1] = 1;
    local.items_0[0] = 1;
    Vector2f vector2f{};
    struct { Object_6 part; u8 rest[48]; } local2_{};
    Object_6& local2 = local2_.part;
    struct { Object_7 part; u8 rest[44]; } local3_{};
    Object_7& local3 = local3_.part;
    struct { Object_8 part; u8 rest[12]; } local4_{};
    Object_8& local4 = local4_.part;
    Object_9 local5{};
    Vec3* p{};
    Vec3* p2{};
    float x3{};
    MovieCameraKeyframe* movieCameraKeyframe_84{};
    float weight{};
    MovieCameraKeyframe* movieCameraKeyframe_85{};
    s32 value_BC{};
    MovieCameraKeyframe* movieCameraKeyframe_86{};
    float lengthWithCutoff{};
    float interpolateClamped{};
    float x4{};
    float x5{};
    bool leave{};
    MovieCameraKeyframe* movieCameraKeyframe_87{};
    Vec3* p3{};
    s32 value6{};
    MovieCameraKeyframe* movieCameraKeyframe_88{};
    s32 value7{};
    Vec3* p4{};
    Vec3* p5{};
    for (;;) {
        auto* movieCameraTrack_82 = local.movieCameraTrack_8.get();
        auto* child_44 = movieCameraTrack_82->field_68.field_4.get();
        if (child_02 == child_44) break;
        auto* movieCameraKeyframe_89 = child_02->movieCameraKeyframe_8.get();
        if (movieCameraKeyframe_89->field_27 != 0 && 0.0f >= movieCameraKeyframe_89->field_F4 && child_02->movieCameraKeyframe_8->field_F8 == 0) {
            break;
        }
        if (child_02->movieCameraKeyframe_8->field_F8 != 3 && value5 > 0) {
            s32 value8 = 0;
            do {
                leave = false;
                switch (value8) {
                case 0: {
                    if (value5 != 1) {
                        x_3B0 = -0.0f - x;
                        leave = true;
                        break;
                    }
                    break;
                }
                case 1: {
                    x_3B0 = 0.5f * -x;
                    leave = true;
                    break;
                }
                case 2:
                    break;
                case 3: {
                    x_3B0 = 0.5f * x;
                    leave = true;
                    break;
                }
                case 4: {
                    x_3B0 = x;
                    leave = true;
                    break;
                }
                default: {
                    leave = true;
                    break;
                }
                }
                if (!leave) x_3B0 = 0.0f;
                weight = exe::MovieCameraKeyframe_Weight(child_02->movieCameraKeyframe_8, local.movieCameraTrack_8, x_3B0);
                local.movieCameraTrack_8->field_5C = 0;
                if (weight > 0.0f) {
                    if (!(weight >= 1.0f) && local.items_0[value8] == 0) {
                        x4 = 1.0f - weight;
                        if (child_02->movieCameraKeyframe_8->field_27 != 0) {
                            movieCameraKeyframe_84 = child_02->movieCameraKeyframe_8.get();
                            p3 = &movieCameraKeyframe_84->field_4C;
                            value7 = value8 * 12;
                            local.field_40 = movieCameraKeyframe_84->field_4C.x * weight;
                            local.field_44 = p3->y * weight;
                            local.field_48 = p3->z * weight;
                            local2.field_0 = at<float>(&local3, value7) * x4;
                            local2.field_4 = at<float>(&local3, value7 + 4) * x4;
                            local2.field_8 = at<float>(&local3, value7 + 8) * x4;
                            local.field_28 = local2.field_0 + local.field_40;
                            local.field_2C = local2.field_4 + local.field_44;
                            local.field_30 = local2.field_8 + local.field_48;
                            at<float>(&local3, value7) = local.field_28;
                            at<float>(&local3, value7 + 4) = local.field_2C;
                            at<float>(&local3, value7 + 8) = local.field_30;
                            movieCameraKeyframe_85 = child_02->movieCameraKeyframe_8.get();
                            p = &movieCameraKeyframe_85->field_70;
                            local.field_34 = movieCameraKeyframe_85->field_70.x * weight;
                            local.field_38 = p->y * weight;
                            local.field_3C = p->z * weight;
                            local.field_10 = x4 * at<float>(&local2, value7 + 12);
                            local.field_14 = at<float>(&local2, value7 + 16) * x4;
                            local.field_18 = at<float>(&local2, value7 + 20) * x4;
                            local.field_1C = local.field_10 + local.field_34;
                            local.field_20 = local.field_14 + local.field_38;
                            local.field_24 = local.field_18 + local.field_3C;
                            at<float>(&local2, value7 + 12) = local.field_1C;
                            at<float>(&local2, value7 + 16) = local.field_20;
                            at<float>(&local2, value7 + 20) = local.field_24;
                            if (child_02->movieCameraKeyframe_8->field_DC != 0) {
                                movieCameraKeyframe_87 = child_02->movieCameraKeyframe_8.get();
                                local5.field_18 = at<float>(&local3, value7) - movieCameraKeyframe_87->field_4C.x;
                                local5.field_20 = at<float>(&local3, value7 + 8) - movieCameraKeyframe_87->field_4C.z;
                                vector2f.field_0 = local5.field_18;
                                vector2f.field_4 = local5.field_20;
                                lengthWithCutoff = exe::Vector2f_LengthWithCutoff(&vector2f);
                                if (lengthWithCutoff > 3.5e+03f) lengthWithCutoff = 3.5e+03f;
                                local.field_C = at<float>(&local3, value7 + 4);
                                interpolateClamped = exe::Math_InterpolateClamped(6e+02f, 1.0f, 1.2e+03f, 0, local.field_C);
                                local.movieCameraTrack_8->field_64 = 1;
                                at<float>(&local3, value7 + 4) = lengthWithCutoff * 0.35f * weight * interpolateClamped + local.field_C;
                            }
                        }
                        x5 = child_02->movieCameraKeyframe_8->field_C8 * weight + at<float>(&local5, value8 * 4 + 4) * x4;
                        at<float>(&local5, value8 * 4 + 4) = x5;
                        x3 = weight * child_02->movieCameraKeyframe_8->field_D0;
                        local.items_0[value8] = 0;
                        local4.items_4[value8] = x3 + x4 * local4.items_4[value8];
                    }
                    else {
                        if (child_02->movieCameraKeyframe_8->field_27 != 0) {
                            movieCameraKeyframe_88 = child_02->movieCameraKeyframe_8.get();
                            p4 = &movieCameraKeyframe_88->field_4C;
                            value6 = value8 * 12;
                            at<float>(&local3, value6) = movieCameraKeyframe_88->field_4C.x;
                            at<float>(&local3, value6 + 4) = p4->y;
                            at<float>(&local3, value6 + 8) = p4->z;
                            movieCameraKeyframe_86 = child_02->movieCameraKeyframe_8.get();
                            p2 = &movieCameraKeyframe_86->field_70;
                            p5 = as<Vec3>(advance(&local2, value6 + 12));
                            p5->x = movieCameraKeyframe_86->field_70.x;
                            p5->y = p2->y;
                            p5->z = p2->z;
                        }
                        value_BC = child_02->movieCameraKeyframe_8->field_BC;
                        local.movieCameraTrack_8->field_5C = u8(value_BC);
                        if (u8(value_BC) != 0) exe::Matrix_Copy4x4X87(&local.movieCameraTrack_8->field_1C, &child_02->movieCameraKeyframe_8->field_7C);
                        at<float>(&local5, value8 * 4 + 4) = child_02->movieCameraKeyframe_8->field_C8;
                        local4.items_4[value8] = child_02->movieCameraKeyframe_8->field_D0;
                        local.items_0[value8] = 0;
                    }
                }
                ++value8;
            } while (value8 < value5);
        }
        child_02 = child_02->field_0.get();
    }
    if (value5 > 1) {
        s32 value9 = 4;
        float x6{};
        float x_C{};
        float x7{};
        float x8{};
        float x9{};
        float x10{};
        float x11{};
        do {
            s32 value10 = 0;
            s32 value11 = 0;
            while (value11 < value9) {
                local.field_1C = at<float>(&local3, value10 + 12) + at<float>(&local3, value10);
                local.field_20 = at<float>(&local3, value10 + 16) + at<float>(&local3, value10 + 4);
                local.field_24 = at<float>(&local3, value10 + 8) + at<float>(&local3, value10 + 20);
                local.field_34 = local.field_1C * 0.5f;
                local.field_38 = local.field_20 * 0.5f;
                local.field_3C = local.field_24 * 0.5f;
                at<float>(&local3, value10) = local.field_34;
                at<float>(&local3, value10 + 4) = local.field_38;
                at<float>(&local3, value10 + 8) = local.field_3C;
                local.field_10 = at<float>(&local2, value10 + 24) + at<float>(&local2, value10 + 12);
                local.field_14 = at<float>(&local2, value10 + 28) + at<float>(&local2, value10 + 16);
                local.field_18 = at<float>(&local2, value10 + 32) + at<float>(&local2, value10 + 20);
                local.field_28 = local.field_10 * 0.5f;
                local.field_2C = local.field_14 * 0.5f;
                local.field_30 = 0.5f * local.field_18;
                at<float>(&local2, value10 + 12) = local.field_28;
                at<float>(&local2, value10 + 16) = local.field_2C;
                at<float>(&local2, value10 + 20) = local.field_30;
                x10 = at<float>(&local2, value10 + 12);
                x11 = at<float>(&local2, value10 + 16);
                vector2f.field_0 = x11;
                x8 = at<float>(&local2, value10 + 20);
                part<float>(local.items_0, 0) = x8;
                x9 = std::sqrt(x10 * x10 + x11 * x11 + x8 * x8);
                if (x9 > 0.0f) {
                    local.field_C = 1.0f / x9;
                }
                else {
                    local.field_C = 0.0f;
                }
                ++value11;
                x_C = local.field_C;
                value10 += 12;
                local.field_40 = x10 * x_C;
                local.field_44 = vector2f.field_0 * x_C;
                local.field_48 = x_C * part<float>(local.items_0, 0);
                at<float>(&local2, value10) = local.field_40;
                at<float>(&local2, value10 + 4) = local.field_44;
                at<float>(&local2, value10 + 8) = local.field_48;
                x6 = (at<float>(&local5, value11 * 4 + 4) + at<float>(&local5, value11 * 4)) * 0.5f;
                at<float>(&local5, value11 * 4) = x6;
                x7 = (local4.items_4[value11] + at<float>(&local4, value11 * 4)) * 0.5f;
                at<float>(&local4, value11 * 4) = x7;
            }
            --value9;
        } while (value9 > 0);
    }
    auto* movieCameraTrack_83 = local.movieCameraTrack_8.get();
    movieCameraTrack_83->field_4 = local3.field_0;
    movieCameraTrack_83->field_8 = local3.field_4;
    movieCameraTrack_83->field_C = local3.field_8;
    movieCameraTrack_83->field_10 = at<float>(&local2, 12);
    movieCameraTrack_83->field_14 = local2.field_10;
    movieCameraTrack_83->field_18 = local2.field_14;
    movieCameraTrack_83->field_60 = local5.items_4[0];
    movieCameraTrack_83->field_78 = local4.items_4[0];
    if (value5 != 1) movieCameraTrack_83->field_5C = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::MovieCameraTrack_Evaluate), "menu_movie_camera_track_evaluate", "MovieCameraTrack_Evaluate", GAME_MEMBER(MovieCameraTrack_Evaluate)},
};
const bool installed = install(rows);
}  // namespace
}
