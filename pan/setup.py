from pathlib import Path as P
import os
version=os.environ.get('MAREA_VERSION','1.0.1')
P('version.h').write_text(f'#define MAREA_VERSION "{version}"\n')
P('lwipopts.h').write_text('''#include <sys/types.h>
#undef BYTE_ORDER
#define BYTE_ORDER 4321
#define LWIP_HTTPD_CUSTOM_FILES 1
#define LWIP_HTTPD_DYNAMIC_HEADERS 0
#define LWIP_HTTPD_DYNAMIC_FILE_READ 0
#define LWIP_HTTPD_SUPPORT_11_KEEPALIVE 1
#define LWIP_HTTPD_MAX_REQUEST_URI_LEN 128
#define LWIP_HTTPD_REQ_BUFSIZE 2048
#ifdef MAREA_TLS
#define MEMP_NUM_ALTCP_PCB 16
#define LWIP_ALTCP 1
#define LWIP_ALTCP_TLS 1
#define LWIP_ALTCP_TLS_MBEDTLS 1
#define HTTPD_ENABLE_HTTPS 1
#define MEM_SIZE 524288
#else
#define MEM_SIZE 131072
#endif
#define LWIP_DHCP 0
#define LWIP_IP_ACCEPT_UDP_PORT(port) ((port) == PP_HTONS(67))
#define TCP_MSS 536
#define TCP_SND_BUF (4*TCP_MSS)
#ifdef MAREA_TLS
#define TCP_WND (34*TCP_MSS)
#define PBUF_POOL_SIZE 56
#else
#define TCP_WND (6*TCP_MSS)
#define PBUF_POOL_SIZE 20
#endif
#define PBUF_POOL_BUFSIZE 1664
#define LWIP_HTTPD_MAX_REQ_LENGTH 2048
#define LWIP_HTTPD_REQ_QUEUELEN 8
#define LWIP_PROVIDE_ERRNO 0
#include "bt/platform/lwip/port/lwipopts.h"
#if BYTE_ORDER != 4321
#error Wrong endianness for Wii
#endif
''')
menu=os.environ.get('MAREA_MENU')=='1'
h=P('menu/index.html' if menu else 'index.html').read_text(encoding='utf-8')
if menu:
    assert os.environ.get('MAREA_WPAD')=='1' and version=='1.1.0-alpha2'
elif os.environ.get('MAREA_WPAD')=='1':
    h=h.replace('1.0.1',version).replace("'Móvil local'","'WPAD local'")
b=b'HTTP/1.0 200 OK\r\nCache-Control: no-store\r\nContent-Type: text/html; charset=utf-8\r\nConnection: close\r\n\r\n'+h.encode()
P('page.h').write_text('static const char page[]={'+','.join(map(str,b))+',0};\n')

out=P('SD/apps/marea-pan')
out.mkdir(parents=True,exist_ok=True)
(out/'icon.png').write_bytes(P('icon.png').read_bytes())
description='WPAD local experimental dentro de Marea' if os.environ.get('MAREA_WPAD')=='1' else 'Prueba de Bluetooth sin Wi-Fi'
if menu: description='Menu Marea y catalogo GX de solo lectura'
(out/'meta.xml').write_text(f'''<?xml version="1.0" encoding="UTF-8"?>
<app version="1"><name>Marea PAN {version}</name><coder>Marea</coder><version>{version}</version>
<short_description>{description}</short_description>
<long_description>HTTPS experimental por Bluetooth PAN. Requiere certificados individuales en la SD y confianza en el iPhone. HTTP disponible para control tactil. HOME: selector de canales. Al abrir otro titulo termina PAN. RESET para salir.</long_description></app>''')
licenses=[P('qr/qrcodegen.c'),P('bt/LICENSE'),P('bt/3rd-party/lwip/core/COPYING'),P('bt/3rd-party/lwip/dhcp-server/dhserver.c'),P('bt/example/pan_lwip_http_server.c')]
P('SD/LICENCIAS-Marea-PAN.txt').write_text('Marea PAN - uso personal no comercial. BTstack v1.6.2 y lwIP.\n'+
 '\n'.join(str(p)+'\n'+(p.read_text(errors='replace').split('*/')[0]+'*/' if p.suffix=='.c' else p.read_text(errors='replace')) for p in licenses if p.exists()))
