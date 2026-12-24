"""Adapt BTstack v1.6.2 lwIP glue to pinned Mbed TLS 3.6."""
from pathlib import Path
src = Path("bt/3rd-party/lwip/core/src/apps/altcp_tls/altcp_tls_mbedtls.c")
s = src.read_text()
for old, new in [
    ('#include "mbedtls/certs.h"', ''),
    ('mbedtls/net.h', 'mbedtls/net_sockets.h'),
    ('#include "mbedtls/ssl_internal.h"', 'int mbedtls_ssl_flush_output(mbedtls_ssl_context *ssl);'),
    ('ssl_context.out_left', 'ssl_context.MBEDTLS_PRIVATE(out_left)'),
    ('MBEDTLS_SSL_MAX_CONTENT_LEN', 'MBEDTLS_SSL_IN_CONTENT_LEN'),
    ('privkey_pass, privkey_pass_len);', 'privkey_pass, privkey_pass_len, mbedtls_ctr_drbg_random, &altcp_tls_entropy_rng->ctr_drbg);'),
    ('MBEDTLS_SSL_VERIFY_OPTIONAL', 'is_server ? MBEDTLS_SSL_VERIFY_NONE : MBEDTLS_SSL_VERIFY_REQUIRED'),
]:
    assert old in s, old
    if old.startswith('privkey_pass'):
        s = ''.join(line.replace(old,new) if 'mbedtls_pk_parse_key(' in line else line for line in s.splitlines(True))
    else:
        s = s.replace(old,new)
Path('tls_adapter.c').write_text(s)
