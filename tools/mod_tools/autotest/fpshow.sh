# fpshow.sh RUN : frame packet lines of a run
L="/c/BSP/Battlestation Pacifics/MOD/analysis/campaign_matrix/$1/cases/bsp_ultra.log"; grep -aE "CRASH AV|ERROR" "$L" | tail -2 | cut -c1-500
for k in shadow drsh scne refl gui; do grep -aE "frame_packet $k( \(exit\))?: mode" "$L" | tail -1 | cut -c17-520; done; grep -aE "frame_packet changed" "$L" | tail -1 | cut -c17-520; grep -a "HITCH summary" "$L" | tail -1 | cut -c17-220
