#include <sys/types.h>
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
