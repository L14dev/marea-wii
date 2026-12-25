#ifndef MAREA_BOARD_H
#define MAREA_BOARD_H
#include <stdint.h>

// Each framebuffer word holds two pixels with shared chroma. Keep cells even.
typedef struct { int valid,cursor,goal; } BoardCache;
static inline int paint_board(BoardCache *cache,uint32_t *fb,int width,int height,int cursor,int goal){
    if(width<480 || width%2 || height<464 || goal<0 || goal>=45)return 0;
    const int stride=width/2, left=(width-432)/4;
    for(int cell=0;cell<45;cell++){
        if(cache->valid && (cell==goal)==(cell==cache->goal) &&
           (cell==cursor)==(cell==cache->cursor))continue;
        int ox=left+24*(cell%9),oy=312+30*(cell/9);
        for(int j=0;j<30;j++){
            uint32_t *row=fb+(oy+j)*stride+ox;
            for(int k=0;k<24;k++){
                int x=2*k-23,y=j-15;
                int r=x*x+y*y;
                uint32_t color=0x23922376u;
                if(j<2 || k==0)color=0x168b1679u;
                else if(r<8)color=0x50905078u;
                if(cell==cursor && r>=100 && r<=169)color=0xc38ac32bu;
                if(cell==goal){
                    int ax=x<0?-x:x,ay=y<0?-y:y;
                    if(ax+ay<=7 || (ax<=1 && ay<=9) || (ay<=1 && ax<=9))color=0xc434c49bu;
                }
                row[k]=color;
            }
        }
    }
    *cache=(BoardCache){1,cursor,goal};
    return 1;
}
#endif
