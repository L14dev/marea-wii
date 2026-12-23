from pathlib import Path as P
import zipfile
t=P('bt/example/pan_lwip_http_server.c').read_text()
t=t[:t.index('#ifdef ENABLE_TEST_FILE_DOWNLOAD')]+t[t.index('/* @section DHCP Server Setup'):]
t=t.replace('#include <stdio.h>','#include <stdio.h>\nextern int stage; extern char pin[];\n#define printf(...) ((void)0)')
t=t.replace('PAN HTTP 00:00:00:00:00:00','Marea PAN').replace('event_addr, "0000"','event_addr, pin')
t=t.replace('case HCI_EVENT_PIN_CODE_REQUEST:', '''case BTSTACK_EVENT_STATE:
                    if(btstack_event_state_get_state(packet)==HCI_STATE_WORKING)stage=1;
                    break;
                case HCI_EVENT_CONNECTION_COMPLETE:
                    if(!hci_event_connection_complete_get_status(packet))stage=7;
                    break;
                case HCI_EVENT_PIN_CODE_REQUEST:''')
t=t.replace('case BNEP_EVENT_CHANNEL_OPENED:', 'case BNEP_EVENT_CHANNEL_OPENED: stage=bnep_event_channel_opened_get_status(packet)?6:2;')
t=t.replace('case BNEP_EVENT_CHANNEL_CLOSED:', 'case BNEP_EVENT_CHANNEL_CLOSED: stage=5;')
P('service.c').write_text(t)
P('lwipopts.h').write_text('''#include <sys/types.h>
#undef BYTE_ORDER
#define BYTE_ORDER 4321
#define LWIP_HTTPD_CUSTOM_FILES 1
#define LWIP_HTTPD_DYNAMIC_HEADERS 0
#define LWIP_HTTPD_DYNAMIC_FILE_READ 0
#define LWIP_HTTPD_SUPPORT_11_KEEPALIVE 0
#define LWIP_HTTPD_MAX_REQUEST_URI_LEN 128
#define LWIP_HTTPD_REQ_BUFSIZE 2048
#define MEM_SIZE 131072
#define LWIP_DHCP 0
#define LWIP_PROVIDE_ERRNO 0
#include "bt/platform/lwip/port/lwipopts.h"
#if BYTE_ORDER != 4321
#error Wrong endianness for Wii
#endif
''')
h=P('index.html').read_text(encoding='utf-8')
b=b'HTTP/1.0 200 OK\r\nCache-Control: no-store\r\nContent-Type: text/html; charset=utf-8\r\nConnection: close\r\n\r\n'+h.encode()
P('page.h').write_text('static const char page[]={'+','.join(map(str,b))+',0};\n')

out=P('SD/apps/marea-pan')
out.mkdir(parents=True,exist_ok=True)
(out/'icon.png').write_bytes(P('icon.png').read_bytes())
(out/'meta.xml').write_text('''<?xml version="1.0" encoding="UTF-8"?>
<app version="1"><name>Marea PAN 0.5 (desarrollo)</name><coder>Marea</coder><version>0.5-dev</version>
<short_description>Prueba de Bluetooth sin Wi-Fi</short_description>
<long_description>Abre Ajustes y Bluetooth en el iPhone. Busca Marea PAN. Si se abre la red, introduce la URL de la tele en Safari. Usa RESET para salir. No controla otros juegos. Uso personal.</long_description></app>''')
licenses=[P('bt/LICENSE'),P('bt/3rd-party/lwip/core/COPYING'),P('bt/3rd-party/lwip/dhcp-server/dhserver.c'),P('bt/example/pan_lwip_http_server.c')]
P('SD/LICENCIAS-Marea-PAN.txt').write_text('Marea PAN - uso personal no comercial. BTstack v1.6.2 y lwIP.\n'+
 '\n'.join(str(p)+'\n'+(p.read_text(errors='replace').split('*/')[0]+'*/' if p.suffix=='.c' else p.read_text(errors='replace')) for p in licenses if p.exists()))
