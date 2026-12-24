#include <stdio.h>
extern const char *tls_status;
// The hardware hook consumes OS entropy provisioned off-device, never Wii timers.
int mbedtls_hardware_poll(void *ctx, unsigned char *out, size_t len, size_t *olen){
    static unsigned next;
    char path[64];
    (void)ctx;
    *olen=0;
    if(len<64) return -1;
    while(next<128){
        snprintf(path,sizeof path,"sd:/marea-private/r%03u.bin",next++);
        FILE *f=fopen(path,"rb");
        if(!f) continue;
        int valid=fread(out,1,64,f)==64 && fgetc(f)==EOF && !ferror(f);
        fclose(f);
        if(!valid || remove(path)!=0){tls_status="SD lectura";return -1;}
        *olen=64;
        return 0;
    }
    tls_status="sin semillas";
    return -1;
}

