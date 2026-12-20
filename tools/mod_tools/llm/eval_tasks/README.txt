48 tasks (tasks.json: id, kind, answer(gold), prompt). Kinds: verdict(20) class(20) gate(5) bug(3).
Scoring in run.py ok(): verdict = exact word; class = gold substring; gate = all gold substrings; bug = any keyword.
run.py talks to an OpenAI-style server at 127.0.0.1:8765 (model name qwen3-coder); edit URL/model for another backend.
mk.py regenerates the set (seed 1219) from faultsim_data/triage/open_triage_1812.tsv and g2_status.txt.
