// by hand: fix_network, 15.12.2026; the judge: weak
#include "h5d73a0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h5d73a0 {
namespace {
// two colors that the game makes at their first use
const Color* white() {
    if (!(g_E195EC & 1)) g_E195EC |= 1, g_E195DC = {1.0f, 1.0f, 1.0f, 1.0f};
    return &g_E195DC;
}
const Color* red() {
    if (!(g_E19600 & 1)) g_E19600 |= 1, g_E195F0 = {1.0f, 0.0f, 0.0f, 1.0f};
    return &g_E195F0;
}

GuiWidget* child(GuiWidget* parent, std::string_view name) {
    const OwnedString key{name};
    return exe::GuiWidget_FindChildByName(parent, &key, 1);
}
void show(GuiWidget* widget, bool visible) { callVirtual(widget, 13 /* SetVisible */, {visible}); }
void setColor(GuiWidget* widget, const Color* color) { callVirtual(widget, 20, {color}); }
void setFrame(GuiWidget* widget, s32 frame) { callVirtual(widget, 34, {frame, 0, 1.0f}); }
std::string_view viewOf(const Ref<char>& text) { return text ? std::string_view{text.get()} : std::string_view{}; }

void showVoice(GuiWidget* icon, const LobbyPlayer* own, LobbyPlayer* player) {
    show(icon, false);
    if (g_E188A8->field_218C != 0) return;
    if (player->field_89 == 0 && (player->voice != 2 || !exe::PlayerRecord_IsTalking(player))) return;
    show(icon, true);
    if (own && own != player && exe::VoiceMuteTable_IsMutedOneWay(&g_E188A8->muted, own->xuidLow, own->xuidHigh, player->xuidLow, player->xuidHigh)) setFrame(icon, 2);
    else if (exe::PlayerRecord_IsTalking(player)) setFrame(icon, 1);
    else if (player->voice == 1) setFrame(icon, 0);
    else show(icon, false);
}

// 5D73A0
void MultiGameLobbyScreen_RefreshPlayerRows(MultiGameLobbyScreen* self) {
    show(self->field_148.get(), g_E188A8->players[g_E188A8->ownPlayer]->side == 0);
    show(self->field_14C.get(), g_E188A8->players[g_E188A8->ownPlayer]->side == 1);
    LobbyPlayer* const own = g_E188A8->players[g_E188A8->ownPlayer].get();
    if (own && own->side < 2) exe::FrontEndFrame_SetFlag(own->side);
    const float ownQuality = exe::GamePeerRows_GetRowQuality(&g_E188A8->peers, g_E188A8->field_18C8);
    for (s32 i = 0; i < 8; ++i) {
        LobbyPlayer* const player = g_E188A8->players[i].get();
        GuiWidget* const row = self->rows[i].get();
        GuiWidget* const game = child(row, "OutofControl_Group");
        GuiWidget* const connection = child(row, "Connection_Group");
        show(row, true);
        row->field_77 = 0;
        GuiWidget* const flagUs = child(row, "flag_US_Icon");
        GuiWidget* const flagJapan = child(row, "flag_JP_Icon");
        GuiWidget* const tagText = child(row, "player_tag_Text");
        GuiWidget* const nameText = child(row, "player_name_Text");
        GuiWidget* const rank = child(game, "rank_Icon");
        GuiWidget* const dropRate = child(game, "droprate_Icon");
        GuiWidget* const speak = child(game, "speak_Icon");
        GuiWidget* const check = child(row, "check_Icon");
        show(flagUs, player->field_20 >= 0 && player->side == 0);
        show(flagJapan, player->field_20 >= 0 && player->side == 1);
        OwnedString name;
        OwnedString tag{" "};
        const Color gold{0.976471f, 0.858824f, 0.6f, 1.0f};
        if (player->present != 0 && player->field_9 == 0) {
            show(dropRate, false);
            show(check, g_E188A8->field_218C == 0 && player->ready != 0);
            {
                const OwnedString plain{player->name};
                const OwnedString point{"."};
                OwnedString joined;
                name.assign(*exe::NativeString_Concat(&point, &joined, &plain));
            }
            if (name.characters && exe::stricmp(name.characters, kText_globals_newplayer) == 0) name.assign("globals.newplayer");
            if (player->tag[0] != 0 && std::strlen(player->tag) < 4) tag.assign(OwnedString{player->tag});
            show(rank, g_E188A8->field_218C == 0);
            exe::FrontEnd_SetPlayerRankIconFrame(rank, player->rank);
            showVoice(speak, own, player);
            show(connection, g_E188A8->field_218C == 0);
            float quality = ownQuality;
            if (player->field_1C != 0) quality = (exe::GamePeerRows_GetRowQuality(&g_E188A8->peers, player->field_1C) + quality) * 0.5f;
            exe::SessionBrowserRow_UpdatePingIcons(connection, quality + 1e-05f);
            // gold: the player owns everything that the chosen game needs
            const bool complete = (g_E188A8->neededLow & player->ownedLow) == g_E188A8->neededLow && (g_E188A8->neededHigh & player->ownedHigh) == g_E188A8->neededHigh;
            setColor(nameText, complete ? &gold : red());
            setColor(tagText, complete ? &gold : red());
        }
        else {
            if (player->field_9 == 0 || player->field_A == 0) {
                name.assign(viewOf(g_E088F8));
                setColor(nameText, white());
                setColor(tagText, white());
            }
            else {
                name.assign(viewOf(table_E08940[player->skill]));
                setColor(nameText, &gold);
                setColor(tagText, &gold);
            }
            if (player->field_9 != 0) {
                show(rank, false);
                show(dropRate, false);
                show(check, false);
                show(speak, false);
                show(connection, false);
            }
        }
        if (i == g_E08958) {
            const bool same = g_E195D4.length == 0 ? name.length == 0 : name.length != 0 && exe::stricmp(g_E195D4.characters, name.characters) == 0;
            if (same) name.assign(viewOf(g_E088FC));
            else g_E08958 = -1;
        }
        exe::GuiText_SetLocalisedSource(nameText, &name, 1);
        exe::GuiText_SetLocalisedSource(tagText, &tag, 1);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_MultiGameLobbyScreen_RefreshPlayerRows), "auto_network", "MultiGameLobbyScreen_RefreshPlayerRows", GAME_MEMBER(MultiGameLobbyScreen_RefreshPlayerRows)},
};
extern "C" const x32::Fn k3a_005D73A0 = GAME_MEMBER(MultiGameLobbyScreen_RefreshPlayerRows); extern "C" void k3_005D73A0(x32::Cpu& c) { k3a_005D73A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
