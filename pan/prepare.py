"""Run from pan/ after cloning the pinned BTstack dependency."""
from pathlib import Path
import runpy
import subprocess

revision=subprocess.check_output(['git','-C','bt','rev-parse','HEAD'],text=True).strip()
assert revision=='565100c1cae73dc1c5f9b239953dbdd14ae283d3', revision
service = Path('service.c').read_bytes()
try:
    runpy.run_path('setup.py')
finally:
    Path('service.c').write_bytes(service)
marker=Path('bt/.marea04-patched')
if not marker.exists():
    runpy.run_path('patch_dependencies.py')
    marker.write_text(revision)
p=Path('lwipopts.h')
s=p.read_text().replace('#define LWIP_DHCP 0', '''#define LWIP_DHCP 0
#define LWIP_IP_ACCEPT_UDP_PORT(port) ((port) == PP_HTONS(67))
#define TCP_MSS 536
#define TCP_SND_BUF (4*TCP_MSS)
#define TCP_WND (6*TCP_MSS)
#define PBUF_POOL_BUFSIZE 1664
#define PBUF_POOL_SIZE 20
#define LWIP_HTTPD_MAX_REQ_LENGTH 2048
#define LWIP_HTTPD_REQ_QUEUELEN 8''')
p.write_text(s)
