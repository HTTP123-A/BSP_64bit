until grep -qE "ALL STEPS|END, NOT CLEAN|STOPPED" a127lap0.out.txt; do sleep 5; done; sleep 8
grep -vE BSPCHECK a127lap0.out.txt | grep -E "menu|USN07|IJN31|crash|QUICK|CLEAN|CRASH" | cut -c1-260 | tail -24
D=../../analysis/campaign_matrix/a127lap0_r; for d in $D $D"_menu"; do grep -aE "exit code|CRASH" $d/cases/bsp_ultra.log | tail -2 | cut -c1-200; done
grep -hE "ERROR|USN07|back|gone" $D"_menu"/*.txt 2>/dev/null | tail -8 | cut -c1-200
