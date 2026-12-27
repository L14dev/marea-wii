#!/bin/bash
# Sourced by pan/build.sh, with CC and LIB set. Compile only the pinned wiiuse
# sources. Never link libbte or the stock WPAD startup/shutdown paths.
set -o pipefail
O="$PWD/ogc-src"
mkdir -p wpad-obj
flags=(-DHW_RVL -fno-strict-aliasing -I"$O" -I"$O/gc" -I"$O/libogc" -I"$O/wiiuse"
       -I"$O/gc/ogc" -I"$O/gc/ogc/machine" -I"$O/gc/bte" -I"$O/gc/wiiuse" -I"$LIB/include")
# Marea modification to libogc 3.2.1 io.c: the handshake reads seven bytes but
# the calibration calculation uses byte 8 as well. Initialize its low bits.
sed '/buf = __lwp_wkspace_allocate(sizeof(ubyte)\*8);/a\            if (!buf) return; buf[7] = 0; /* Marea: unused calibration bits */' \
    "$O/wiiuse/io.c" > wpad-obj/io.c
grep -q 'Marea: unused calibration bits' wpad-obj/io.c
for f in "$O"/wiiuse/{classic,dynamics,events,guitar_hero_3,io_wii,ir,nunchuk,wiiboard,wiiuse,speaker,motion_plus}.c \
         wpad-obj/io.c wpad/{transport,reader}.c; do
    name=$(basename "$f" .c)
    $CC "${flags[@]}" -D__SYS_DisablePowerButton=local_ignore_power_delay -c "$f" -o "wpad-obj/$name.o"
done
powerpc-eabi-ld -r --gc-sections -u local_start -u local_submit -u local_alive -u local_close \
    wpad-obj/*.o -o local-wpad.o
# ld -r keeps undefined names from discarded sections. Only drop entries with
# no remaining relocation. objcopy also refuses to strip a referenced symbol.
export LC_ALL=C
powerpc-eabi-nm -u local-wpad.o | awk '{print $NF}' | sort -u > wpad-obj/undefined
powerpc-eabi-objdump -r local-wpad.o | awk '$2~/^R_PPC_/ {sub(/[+-].*/,"",$3); print $3}' | sort -u > wpad-obj/used
comm -23 wpad-obj/undefined wpad-obj/used > wpad-obj/unused
powerpc-eabi-objcopy --strip-symbols=wpad-obj/unused local-wpad.o
powerpc-eabi-nm local-wpad.o > wpad-obj/symbols
for s in WPAD_Probe WPAD_ScanPads WPAD_IR WPAD_ButtonsHeld WPAD_ReadEvent wiiuse_handshake parse_event; do
    grep -q " T $s\$" wpad-obj/symbols || { echo "Missing: $s"; exit 1; }
done
if grep -E ' (CONF_|BTE_|WPAD_(Init|Shutdown|StartPairing|WipeSavedControllers)|_*wiiuse_sensorbar_enable|__SYS_|__wpad_conf)' wpad-obj/symbols; then
    echo 'Unexpected controller setup or hardware access'; exit 1
fi
# Any new dependency of the isolated object must be reviewed before linking.
powerpc-eabi-nm -u local-wpad.o | awk '{print $NF}' > wpad-obj/imports
if grep -Ev '^(__lwp_heap_(allocate|free)|__lwp_queue_(initialize|get|append)|__wkspace_heap|malloc|calloc|free|mem(cpy|set|cmp|move)|strn(cpy|cmp)|sscanf|_?sscanf_r|printf|puts|abs|fabsf?|sqrtf?|atan2?f?|asinf?|acosf?|sincosf?|sinf?|cosf?|tanf?|hypotf?|floorf?|powf?|__restoregpr_[0-9]+_x|__savegpr_[0-9]+)$' wpad-obj/imports; then
    echo 'Unexpected dependency in the WPAD adapter'; exit 1
fi
echo 'Isolated libogc WPAD object verified'
