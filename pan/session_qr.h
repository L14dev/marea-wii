#ifndef MAREA_SESSION_QR_H
#define MAREA_SESSION_QR_H
#include <stdio.h>
#include "qr/qrcodegen.h"

// Fixed version 3, four quiet modules on every side, six pixels per module.
enum { QR_SIZE=29, QR_SIDE=(QR_SIZE+8)*6 };
typedef struct {
    uint8_t matrix[qrcodegen_BUFFER_LEN_FOR_VERSION(3)];
} SessionQR;

static inline bool session_qr(SessionQR *qr, const char *route, int secure){
    char url[40];
    uint8_t scratch[sizeof qr->matrix];
    int n=snprintf(url,sizeof url,"%s://192.168.7.1%s",secure?"https":"http",route);
    return n>0 && n<(int)sizeof url && qrcodegen_encodeText(url,scratch,qr->matrix,
        qrcodegen_Ecc_MEDIUM,3,3,qrcodegen_Mask_AUTO,true);
}

// Each uint32_t is a pair of pixels in Wii XFB YCbCr 4:2:2, not RGB.
static inline void paint_qr(const SessionQR *qr,uint32_t *fb,int width,int height){
    if(width<QR_SIDE || width%2 || height<QR_SIDE+200)return;
    int left=(width-QR_SIDE)/4;
    for(int y=0;y<QR_SIDE;y++){
        uint32_t *row=fb+(y+192)*(width/2)+left;
        for(int x=0;x<QR_SIDE;x+=2){
            bool dark=qrcodegen_getModule(qr->matrix,x/6-4,y/6-4);
            row[x/2]=dark?0x10801080u:0xeb80eb80u;
        }
    }
}
#endif
