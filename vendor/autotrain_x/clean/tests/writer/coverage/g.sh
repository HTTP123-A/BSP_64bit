cd /c/BSP/scratch/rnd
bash ubcov.sh $2 > cn.txt; sed '/HITS/,$d' cn.txt| cut -c1-${W:-700} | head -${H:-30}; sed '0,/HITS/d' cn.txt >> cov.txt; python cov.py read < cov.txt > covr.txt; grep -E "$1" covr.txt | grep LOW
