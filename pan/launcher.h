#ifndef MAREA_LAUNCHER_H
#define MAREA_LAUNCHER_H
#include <stdint.h>
enum { PLAY, BROWSE, CONFIRM, HOLD, LEAVING };
enum { NAV_A=0x08, NAV_B=0x04, NAV_MINUS=0x10, NAV_HOME=0x80, NAV_PLUS=0x1000,
       NAV_LEFT=0x100, NAV_RIGHT=0x200, NAV_DOWN=0x400, NAV_UP=0x800 };
typedef struct {
    unsigned state, index, count, progress;
    uint32_t last, started, previous;
} Navigator;
extern Navigator nav;
static inline int channel_allowed(uint64_t id){
    uint32_t type=(uint32_t)(id>>32);
    if(type!=0x10001 && type!=0x10002) return 0;
    for(int i=0;i<4;i++){
        unsigned ch=(id>>(i*8))&255;
        if(!((ch>='A'&&ch<='Z')||(ch>='0'&&ch<='9')||(ch>='a'&&ch<='z')))return 0;
    }
    return 1;
}
static inline void nav_cancel(Navigator *n){
    if(n->state!=LEAVING){n->state=PLAY;n->progress=0;n->index=0;}
}
static inline int nav_input(Navigator *n,unsigned mask,uint32_t now){
    if(n->state==LEAVING)return 1;
    unsigned pressed=mask&~n->previous;
    uint32_t gap=now-n->last;
    n->previous=mask;n->last=now;
    if(gap>750 && n->state!=PLAY){nav_cancel(n);return 1;}
    if(pressed&NAV_HOME){
        if(n->state==PLAY && mask==NAV_HOME){n->state=BROWSE;n->index=0;}
        else nav_cancel(n);
        return 1;
    }
    if(n->state==PLAY)return 0;
    if(pressed&NAV_B){nav_cancel(n);return 1;}
    if(n->state==BROWSE){
        if(pressed==NAV_PLUS||pressed==NAV_RIGHT||pressed==NAV_DOWN)n->index=(n->index+1)%(n->count+1);
        if(pressed==NAV_MINUS||pressed==NAV_LEFT||pressed==NAV_UP)n->index=n->index?n->index-1:n->count;
        if(pressed==NAV_A && mask==NAV_A)n->state=CONFIRM;
    }else if(n->state==CONFIRM){
        if(mask==NAV_PLUS && pressed==NAV_PLUS){
            n->state=HOLD;n->started=now;
        }
    }else if(n->state==HOLD){
        if(mask!=NAV_PLUS || gap>300){n->state=CONFIRM;n->progress=0;}
        else{
            unsigned elapsed=now-n->started;
            n->progress=elapsed>=1500?100:elapsed/15;
            if(n->progress==100){n->state=LEAVING;n->started=now;}
        }
    }
    return 1;
}
void launcher_init(void);
uint64_t launcher_at(unsigned index);
uint64_t launcher_target(void);
uint32_t neighbor_code(int direction);
int launcher_run(void);
#endif
