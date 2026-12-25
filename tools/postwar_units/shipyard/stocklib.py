"""stocklib.py OUT.pkl --game DIR - fittings cut out of the stock ships of the game (boats, rafts, searchlights, anchors, winches ...) for Kit.stock: the triangles and the texture names only,
the textures stay the stock files.  Origin = middle of the foot, bow side = +z as on the ship it comes from."""
import os, pickle, sys
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import numpy as np
import scene, mmodio
from gallery import groups

V, T, L, B, F, I, A = 'rn/Vampire.MMOD', 'rn/tribal.MMOD', 'rn/leander.MMOD', 'us/benson.MMOD', 'us/fletcher.MMOD', 'rn/Illustrious.mmod', 'us/atlanta_1942.mmod'
# name: (ship, textures of the parts that belong together (first = the part searched for), which of the copies by size: 0 = the middle one)
WANT = dict(whaler=(V, 'bm507_whaler_27ft_a'), motorboat=(V, 'bm534_20ft_motor_boat_a'), dinghy=(V, 'bm520_sailng_dinghy_14ft_a'), launch=(T, 'bm513_motor_boat_25ft_a'), motorwhaler=(T, 'bm519_motor_whaler_27ft_a'), usboat=(B, 'am566_motor_boat_26ft_a'), raft=(V, 'bm509_liferaft_type_20_10ft_a'), raft_us=(B, 'am133_boat_7_a'), flotanet=(L, 'bm022_flotanet_a'),
            anchor=(V, 'bm950_anchor_a'), anchor_us=('us/gleaves.mmod', 'cm102_anchor_navy_stockless_a'), capstan=(L, 'bm957_anchor_capstan_big_a'), winch=(L, 'bm965_3ton_electrik_winch_a'), boatwinch=(T, 'bm956_boat_winch_a'), bollard=(L, 'bm952_bollard_a'), bollard_us=(B, 'am001_bollard_2_a'), fairlead=(B, 'am003_fairlead_1_a'), reel=(V, 'bm004_reels_a'), reel2=(T, 'bm026_reels_a'), reel_us=(B, 'am006_reels_1_a'),
            locker=(V, 'bm714_locker_a'), locker2=(L, 'bm700_locker_a'), locker3=(L, 'bm701_locker_a'), ammobox=(L, 'bm709_locker_a'), ammobox_us=(B, 'am520_ammobox_5in_a'), hatch=(L, 'bm751_deck_hatch_a'), hatch_us=(B, 'am068_hatch_3_a'), hatch_big=(L, 'bm762_hatch_a'), vent=(L, 'bm800_ventilators_mushroom_a'), vent2=(B, 'am019_ventilators_1_a'), ventbox=(L, 'bm803_ventilation_box_a'),
            search44=(V, 'bm852_searchlight_44in_a'), search24=(T, 'bm879_searchlight_24in_a'), search18=(L, 'bm870_searchlight_18in_a'), search_us=(B, 'am037_searchlight_900mm_a'), search_us2=(B, 'am038_searchlight_600mm_a'), signal=(V, 'bm850_signal_lamp_10in_a'), signal_us=(B, 'am105_signal_lamp_3_a'), flagbox=(V, 'bm710_flag_box_a'), flagbox_us=(B, 'am132_flag_box_a'), lifebuoy=(I, 'cm081_life_buoy_a'), lookout=(L, 'bm600_sky_lookout_a'), lookout_us=(F, 'am061_sky_lookout_1_a'), pelorus=(V, 'bm602_pelorus_a'), pelorus_us=(B, 'am712_pelorus_a'), binnacle=(V, 'bm603_compass_binnacle_a'), telegraph=(V, 'bm607_telegraph_engine_a'), director_us=(A, 'am176_target_desingnator_a'),
            smoke=(T, 'bm045_smoke_apparatus_a'), smokefloat=(T, 'bm020_smoke_floats_a'), dcroll=(T, 'bm016_depth_charge_roller_rack_a'), dcshelf=(V, 'bm011_depth_charge_shelving_5_a'), dcrack_us=(B, 'am014_depth_charge_roller_track_a'), paravane=(L, 'bm001_paravane_a'), radar285=(I, 'bm452_radar_type_285_a'), hfdf=(I, 'bm681_antenna_hf_df_a'), gangway=(V, 'cm021_accommodation_ladder_a'), hose=(V, 'cm010_fire_hose_reel_a'), siren=(V, 'cm092_siren_a'), bell=(B, 'am072_ships_bell_a'), davit=('us/gleaves.mmod', 'am287_davit_a'), floater=(F, 'am073_floater_net_basket_a'), prop=(V, 'cm001_propeller_a'))


def main():
    a = sys.argv; import ship_gun_models as S
    f = S.Files(a[a.index('--game') + 1], []); cache = {}; out = {}
    for name, (ship, tex) in WANT.items():
        if ship not in cache: cache[ship] = scene.pieces(mmodio.Model(str(f.get('models/ships/' + ship.lower()))))
        G = [(sh, tx, P, N, U, T2[g]) for nm, sh, tx, P, N, U, _, T2 in cache[ship] if tx and os.path.splitext(tx[0])[0].lower() == tex for g in groups(P, T2, .05 if name in ('bollard', 'anchor') else .12)]
        if not G: print('MISSING', name, tex); continue
        size = [np.ptp(P[t].reshape(-1, 3), 0).max() for sh, tx, P, N, U, t in G]; n = [len(t) for *_, t in G]; best = max(n); k = [i for i in range(len(G)) if n[i] == best][0]; sh, tx, P, N, U, t = G[k]; u, inv = np.unique(t, return_inverse=True); Q = P[u]; lo, hi = Q.min(0), Q.max(0); o = np.array([(lo[0] + hi[0]) / 2, lo[1], (lo[2] + hi[2]) / 2])
        out[name] = [dict(P=Q - o, N=N[u], U=U[u], T=inv.reshape(-1, 3), tex=tx, shader=sh)]; print('%-12s %-40s copies %d  size %s  %d triangles' % (name, tex, len(G), np.round(hi - lo, 2), len(t)))
    pickle.dump(out, open(a[1], 'wb'))


if __name__ == '__main__': main()
