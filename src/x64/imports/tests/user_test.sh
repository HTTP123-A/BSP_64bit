#!/bin/bash
# user_test.sh - window, keys, mouse, pads and the film library of the Linux player, without the game, a screen or a sound card (SDL's dummy driver; needs
# libSDL2-2.0.so.0 and g++). Builds and runs clean/linux/native_player/input_test (usr:: and native::input) and imports/tests/user_test (the imports above
# them), then every plant: the same build with one fix taken out must fail.      bash src/x64/imports/tests/user_test.sh [OUT]
# Last line: USER_TEST PASS | USER_TEST FAIL <what>
X="$(cd "$(dirname "$0")/../.." && pwd)"; O="${1:-$(mktemp -d)}"; mkdir -p "$O"; O="$(cd "$O" && pwd)"; bad=""
export SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy INPUT_DATA="$X/clean/linux/native_player"; unset NATIVE_INPUT_PLANT
N="nice -n 19"; G="$N g++ -std=c++20 -O1 -g1 -w -pthread"; M=clean/linux/media
# ---- input_test
cd "$X" || exit 2; IN="-Iclean/linux/native_player -Iimports/linux"
$G $IN -c clean/linux/native_player/native_input.cpp -o "$O/ni.o" && $G $IN -c imports/linux/user_sdl.cpp -o "$O/us.o" && $G $IN -o "$O/input_test" clean/linux/native_player/input_test.cpp "$O/ni.o" "$O/us.o" -ldl || { echo "USER_TEST FAIL build input_test"; exit 1; }
timeout 60 "$O/input_test" > "$O/input.txt" 2>&1 || bad="$bad input_test"; grep -E '^  FAIL|^INPUT' "$O/input.txt"
for p in key text grab keyup keyname layout full steal ime; do
    NATIVE_INPUT_PLANT=$p timeout 60 "$O/input_test" --expect-fail > "$O/plant_$p.txt" 2>&1; grep -q '^INPUT PLANT CAUGHT' "$O/plant_$p.txt" || bad="$bad plant_$p"
    echo "plant $p: $(grep '^INPUT PLANT' "$O/plant_$p.txt") $(grep -m1 '^  FAIL' "$O/plant_$p.txt" | cut -c1-120)"
done
# ---- the imports: a staged copy, so a plant can take one line out
FL="-include clean/linux/native/compat_gcc.h -Iclean/linux/boot/inc -Iruntime -fnon-call-exceptions -Iclean/linux/native_player -Iimports -Iimports/audio"   # boot.mk's own
S="$O/stage"; rm -rf "$S"; mkdir -p "$S/clean/linux" "$S/tests"; cp -r "$X/runtime" "$S/"; cp -r "$X/imports" "$S/"; cp "$X/clean/"*.h "$S/clean/" 2>/dev/null
for d in media native native_player boot; do cp -r "$X/clean/linux/$d" "$S/clean/linux/"; done; cd "$S" || exit 2
printf '%s\n' bink64_video_open bink64_video_decode bink64_video_close bink64_audio_open bink64_audio_decode bink64_audio_flush bink64_audio_close | sed 's/.*/int &(void) { return 0; }/' > bk.c
mkdir -p lib && gcc -shared -fPIC -o lib/libbink64.so bk.c || { echo "USER_TEST FAIL build libbink64"; exit 1; }
$G $FL -c $M/media_rt.cpp -o rt.o && $G $FL -c imports/imp_input.cpp -o in.o && $G $FL -c imports/tests/user_test.cpp -o ut.o && $N gcc -O1 -w -DMA_NO_GENERATION -Iimports/audio -c -x c "$X/imports/audio/miniaudio_impl.c" -o ma.o || { echo "USER_TEST FAIL build"; exit 1; }
L=imports/linux/user_sdl.cpp; F=clean/linux/boot/live_linux.cpp
build() {   # only what differs from the last build
    for f in imports/imp_user32.cpp imports/linux/imp_user32_sdl.inc imports/imp_films.cpp $L; do
        c=$f; case $f in *.inc) c=imports/imp_user32.cpp;; esac; b=b_$(basename $c .cpp).o; k=was_$(basename $f)
        cmp -s $f $k && [ -f $b ] && continue; $G $FL -c $c -o $b || { rm -f $b $k; return 1; }; cp $f $k
    done; $G -o user_test ut.o rt.o in.o b_*.o ma.o "$O/ni.o" -ldl -lm; }
run() { LD_LIBRARY_PATH="$S/lib" timeout 60 ./user_test $1 > "$O/user_$1.txt" 2>&1; }
build || { echo "USER_TEST FAIL build user_test"; exit 1; }
for m in main off hidden bink; do run $m || bad="$bad user_test_$m"; echo "$m: $(grep -E '^  FAIL|^USER|^STOP' "$O/user_$m.txt" | tail -3)"; done
# plant FILE CASE NAME SED: the line must change, the case must fail
plant() {
    cp "$1" keep.txt; sed -i "$4" "$1"; if cmp -s "$1" keep.txt; then bad="$bad plant_$3(nothing_changed)"; echo "plant $3: the line was not found"; return; fi
    if build 2>/dev/null && ! run $2 && grep -q '^USER FAIL' "$O/user_$2.txt"; then echo "plant $3: CAUGHT $(grep -m1 '^  FAIL' "$O/user_$2.txt" | cut -c1-120)"; else bad="$bad plant_$3"; echo "plant $3: MISSED"; fi; cp keep.txt "$1"
}
U=imports/linux/imp_user32_sdl.inc
plant $U main desktop 's/RET32(usr::getRect(A(0), r, \(true\|false\)));/if (!usr::isWindow(A(0))) RET32(0); &/'
plant $U main keysign 's/(u32)usr::keyStateShort((int)A(0))/usr::keyState((int)A(0))/'
plant $U main altf4 '/WM_SYSKEYDOWN\*\//d'
plant $U main textfield 's/usr::textMode(plat [^;]*;//'
plant $U main box 's/msgbox::defaultButton(A(3))/1/'
plant $U main cover 's/usr::cover(wnd);//'
plant $U off input0 's/live("input", 1) != 0/true/'
plant $U off pad0 's/o.pads = live("pad", 1) != 0;//'
plant $U off window0 's/o.hidden = live("window", 1) == 0;//'
plant imports/imp_films.cpp bink films 's/media::kBinkByName \&\&/false \&\&/'
plant $L hidden active 's/if (opt.hidden) {} else if (on)/if (opt.hidden) return was; else if (on)/'
# ---- live.ini: read as imp_live.cpp reads it on Windows (blanks round the key, a line without a number is no line, CR), the environment wins
mkdir -p boot; printf ' films = 1\r\nsound=2\r\npad=\r\n;input=0\r\nown_folders=1' > boot/live.ini
cat > lt.cpp <<'C'
#include "runtime/guest.h"
#include <cstdio>
#include <cstdlib>
#include <string>
namespace x32 { int live(const char*, int); const std::string& home() { static const std::string h = "./"; return h; } void glog(const char*, ...) {} }
int main() { setenv("G64_LIVE_sound", "0", 1); using x32::live; const int g[] = {live("films", 0), live("sound", 1), live("pad", 7), live("input", 5), live("own_folders", 0)}; for (int v : g) printf("%d ", v); }
C
livecase() { $G $FL -o lt lt.cpp $F && [ "$(./lt)" = "1 0 7 5 1 " ]; }
if livecase; then echo "live.ini: PASS"; else bad="$bad live_ini"; echo "live.ini: FAIL $(./lt)"; fi
sed -i 's/" %59\[^= \] = %d"/"%59[^=]=%d"/' $F; if cmp -s $F "$X/$F" || livecase; then bad="$bad plant_live"; echo "plant live: MISSED"; else echo "plant live: CAUGHT ($(./lt))"; fi
[ -z "$bad" ] && echo "USER_TEST PASS" || { echo "USER_TEST FAIL$bad"; exit 1; }
