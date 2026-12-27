#!/bin/bash
# Run from pan/ after the regular Marea DOL build. This executable has no PAN.
set -euo pipefail
export PATH="$DEVKITPPC/bin:$DEVKITPRO/tools/bin:$PATH"
powerpc-eabi-g++ -mrvl -mcpu=750 -meabi -mhard-float -DGEKKO -DHW_RVL -O2 -std=gnu++17 \
    -ffunction-sections -fdata-sections -fno-exceptions -fno-rtti -Igx-test -I. -Iogc-src/gc \
    -I"$DEVKITPRO/libogc/include" -Wl,--gc-sections /tools/gx_input.cpp local-wpad.o \
    -L"$DEVKITPRO/libogc/lib/wii" -logc -lm -o gx-test/inputs.elf
powerpc-eabi-nm -C gx-test/inputs.elf > gx-test/inputs.symbols
if grep -E 'WPAD_Init|btstack_|MagicPatches|IosPatch_|StartUpProcess|GameBooter' gx-test/inputs.symbols; then exit 1; fi
elf2dol gx-test/inputs.elf gx-test/inputs.dol
