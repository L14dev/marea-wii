#include <sys/types.h>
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
