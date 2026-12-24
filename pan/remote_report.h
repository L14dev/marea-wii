#ifndef MAREA_REMOTE_REPORT_H
#define MAREA_REMOTE_REPORT_H
#include <stdint.h>
#include <string.h>

// Wiimote report ID 0x33 plus 17 bytes. Local only, no Bluetooth framing.
typedef struct { uint8_t bytes[18]; } RemoteReport;
static inline void ir_point(uint8_t *p, unsigned x, unsigned y){
    p[0]=(uint8_t)x;
    p[1]=(uint8_t)y;
    p[2]=(uint8_t)(((x>>8)<<4)|((y>>8)<<6)|4);
}
static inline void remote_report(RemoteReport *r, unsigned mask, int u, int v, int live){
    static const uint16_t bits[11]={
        0x0800,0x0400,0x0100,0x0200,0x0008,0x0004,
        0x0010,0x0080,0x1000,0x0002,0x0001
    };
    uint16_t keys=0;
    if(live)for(unsigned i=0;i<11;i++)if(mask&(1u<<i))keys|=bits[i];
    uint8_t *p=r->bytes;
    p[0]=0x33;p[1]=(uint8_t)(keys>>8);p[2]=(uint8_t)keys;
    // Nominal stationary pose; it is not an accelerometer measurement.
    p[3]=128;p[4]=128;p[5]=154;
    memset(p+6,0xff,12);
    if(!live||u<0||u>1000||v<0||v>1000)return;
    int x=512-(u-500)*7/10, y=384+(v-500)*5/10;
    ir_point(p+6,x-96,y);
    ir_point(p+9,x+96,y);
}
static inline unsigned remote_keys(const RemoteReport *r){
    return ((unsigned)r->bytes[1]<<8)|r->bytes[2];
}
static inline unsigned ir_x(const uint8_t *p){return p[0]|((p[2]&0x30u)<<4);}
static inline unsigned ir_y(const uint8_t *p){return p[1]|((p[2]&0xc0u)<<2);}
#endif
