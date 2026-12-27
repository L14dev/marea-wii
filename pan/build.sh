#!/bin/bash
set -eu
L=bt/3rd-party/lwip/core/src
B=bt/src
S="bt/platform/lwip/bnep_lwip.c bt/platform/embedded/btstack_run_loop_embedded.c bt/3rd-party/lwip/dhcp-server/dhserver.c"
INC="-I. -I$B -Ibt/platform/embedded -Ibt/platform/lwip -Ibt/platform/lwip/port -Ibt/3rd-party/lwip/dhcp-server -I$L/include -Ibt/3rd-party/micro-ecc -Ibt/3rd-party/rijndael -Ibt/3rd-party/bluedroid/encoder/include -Ibt/3rd-party/bluedroid/decoder/include -Ibt/3rd-party/md5 -Ibt/3rd-party/yxml -Ibt/3rd-party/hxcmod-player -Ibt/3rd-party/hxcmod-player/mods"
SRC=($B/{ad_parser,btstack_memory,btstack_memory_pool,btstack_linked_list,btstack_linked_queue,btstack_ring_buffer,btstack_util,btstack_run_loop,btstack_run_loop_base,btstack_tlv,hci,hci_cmd,hci_dump,hci_event,hci_event_builder,l2cap,l2cap_signaling}.c $B/classic/{btstack_link_key_db_memory,bnep,pan,sdp_server,sdp_client,sdp_util}.c)
NET=($L/core/*.c $L/core/ipv4/*.c $L/netif/ethernet.c $L/apps/http/{fs,httpd}.c)
export PATH="$DEVKITPPC/bin:$DEVKITPRO/tools/bin:$PATH"
CC="powerpc-eabi-gcc -mrvl -mcpu=750 -meabi -mhard-float -DGEKKO -O2 -ffunction-sections -fdata-sections -std=gnu11"
LIB=$DEVKITPRO/libogc
EXTRA=()
LIBS=()
if [[ ${MAREA_TLS:-0} == 1 ]]; then
  WII_MBEDTLS=mbedtls
  cp marea_mbedtls.h mbedtls/include/mbedtls/mbedtls_config.h
  make -s -C mbedtls/library -j4 libmbedtls.a libmbedx509.a libmbedcrypto.a CC=powerpc-eabi-gcc AR=powerpc-eabi-ar CFLAGS="-mrvl -mcpu=750 -meabi -mhard-float -O2 -ffunction-sections -fdata-sections"
  CC+=" -DMAREA_TLS"
  INC+=" -I$WII_MBEDTLS/include -Imbedtls/library -I$L/apps/altcp_tls -I$LIB/include"
  EXTRA=(tls.c sd_entropy.c tls_adapter.c "$L"/apps/altcp_tls/altcp_tls_mbedtls_mem.c)
  LIBS=(-L"$WII_MBEDTLS/library" -lmbedtls -lmbedx509 -lmbedcrypto -lfat)
fi
if [[ ${MAREA_WPAD:-0} == 1 ]]; then
  source wpad/build.sh
  EXTRA+=(local-wpad.o)
  CC+=" -DMAREA_WPAD"
fi
if [[ ${MAREA_MENU:-0} == 1 ]]; then
  test "$MAREA_WPAD" = 1 && test "$MAREA_TLS" = 1 || exit 1
  CC+=" -DMAREA_MENU"
  EXTRA+=(menu/menu.c menu/catalog.c menu/paint.c)
fi
$CC -I$B -I. -I$LIB/include -c wii.c -o wii.o
$CC -I. -I$LIB/include -c launcher.c -o launcher.o
$CC $INC -Wl,--gc-sections wii.o launcher.o pan.c qr/qrcodegen.c service.c $S "${SRC[@]}" "${NET[@]}" "${EXTRA[@]}" "${LIBS[@]}" -L$LIB/lib/wii -logc -lm -o pan.elf
elf2dol pan.elf SD/apps/marea-pan/boot.dol
