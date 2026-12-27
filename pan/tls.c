#include <stdio.h>
#include <string.h>
#include <fat.h>
#include <mbedtls/build_info.h>
#include "lwip/altcp_tls.h"
#include "lwip/apps/httpd.h"

#if !defined(MBEDTLS_ENTROPY_HARDWARE_ALT) || defined(MBEDTLS_TEST_NULL_ENTROPY) || defined(MBEDTLS_NO_DEFAULT_ENTROPY_SOURCES)
#error Require the one-use SD entropy provider
#endif

int tls_configured;
const char *tls_status="SD";

static size_t read_der(const char *path, unsigned char *buf, size_t capacity){
    FILE *f = fopen(path, "rb");
    if (!f) return 0;
    size_t n = fread(buf, 1, capacity, f);
    int ok = feof(f) && !ferror(f);
    fclose(f);
    return ok ? n : 0;
}

void marea_start_tls(void){
    static unsigned char key[2048], cert[4096];
#ifdef MAREA_MENU
    extern int menu_mounted;
    if (!menu_mounted) return;
#else
    if (!fatInitDefault()) return;
#endif
    tls_status="cert/clave";
    size_t cn = read_der("sd:/marea-private/server.der", cert, sizeof cert);
    size_t kn = read_der("sd:/marea-private/key.der", key, sizeof key);
    struct altcp_tls_config *cfg = NULL;
    if (cn && kn)
        cfg = altcp_tls_create_config_server_privkey_cert(key, kn, NULL, 0, cert, cn);
    for (size_t i=0; i<sizeof key; ++i) ((volatile unsigned char *)key)[i]=0;
    if (!cfg) return;
    httpd_inits(cfg);
    tls_configured = 1; /* lwIP returns void. Only a client can confirm the handshake. */
}
