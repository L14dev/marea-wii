#!/bin/bash
set -eu
export PATH="$DEVKITPPC/bin:$DEVKITPRO/tools/bin:$PATH"
LIB=$DEVKITPRO/libogc
powerpc-eabi-gcc -mrvl -mcpu=750 -meabi -mhard-float -DGEKKO -O2 -ffunction-sections -fdata-sections -Wl,--gc-sections -I"$LIB/include" -Imbedtls/include forwarder/main.c forwarder/transfer.S -Lmbedtls/library -lmbedcrypto -L"$LIB/lib/wii" -lfat -logc -lm -o forwarder/loader.elf
elf2dol forwarder/loader.elf forwarder/boot.dol
