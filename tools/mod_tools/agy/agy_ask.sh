#!/bin/bash
# Ask Gemini (Antigravity CLI, owner's Google AI Pro login) a read-only question.
# usage: agy_ask.sh <workdir> <prompt_file> <out_file> [model]   (default model gemini-4-neon-high)
# agy runs headless; tools needing approval are soft-denied, so it can read but not write.
# The answer text goes to <out_file>; the JSON envelope goes to <out_file>.json.
set -u
WD="$1"; PF="$2"; OUT="$3"; M="${4:-gemini-4-neon-high}"
A="$LOCALAPPDATA/agy/bin/agy"
cd "$WD" || exit 2
"$A" -p "$(cat "$PF")" --output-format json --model "$M" --print-timeout 1800s > "$OUT.json" 2> "$OUT.err"
rc=$?
python -c "import json,sys;d=json.load(open(sys.argv[1]));open(sys.argv[2],'w',encoding='utf-8').write(d.get('response') or '');print(d.get('status'),d.get('duration_seconds'),(d.get('usage') or {}).get('total_tokens'))" "$OUT.json" "$OUT"
exit $rc
