#include <stdlib.h>
#include <wiiuse/wpad.h>
#include "local.h"

int local_bootstrap(void);
int local_feed(const MareaInput *input,uint32_t now);

// Consumer side: use only public WPAD calls to get input back from the driver.
int local_submit(const MareaInput *input,uint32_t now,LocalReading *out){
    *out=(LocalReading){0};
    if(!local_feed(input,now) || WPAD_Probe(0,NULL)!=WPAD_ERR_NONE || WPAD_ScanPads()!=1)return 0;
    const WPADData *d=WPAD_Data(0);
    const unsigned required=WPAD_DATA_BUTTONS|WPAD_DATA_ACCEL|WPAD_DATA_IR;
    if(!d || d->err || (d->data_present&required)!=required)return 0;
    out->held=WPAD_ButtonsHeld(0);
    out->down=WPAD_ButtonsDown(0);
    out->up=WPAD_ButtonsUp(0);
    struct ir_t ir;
    WPAD_IR(0,&ir);
    if(!ir.raw_valid || ir.num_dots!=2)return 0;
    // Use libogc's unsmoothed center for taps. Show its filtered result separately.
    out->u=((int)ir.ax-232)*1000/560;
    out->v=((int)ir.ay-284)*1000/420;
    out->valid=ir.valid;
    out->filtered_x=(int)(ir.x+0.5f);
    out->filtered_y=(int)(ir.y+0.5f);
    return out->u>=0 && out->u<=1000 && out->v>=0 && out->v<=1000;
}

// Boot test in the same DOL and with the same adapter as live PAN input.
// Fail closed before opening Bluetooth if any requirement is missing.
int local_start(void){
    MareaInput i;
    LocalReading r;
    if(!local_bootstrap() || WPAD_Probe(0,NULL)!=WPAD_ERR_NO_CONTROLLER)return 1;
    if(!parse_input(&i,"/k/16/500/500/0/0") || !local_submit(&i,0,&r))return 2;
    if(r.down!=WPAD_BUTTON_A || r.held!=WPAD_BUTTON_A || r.up || r.u!=500 || r.v!=500)return 3;
    if(!local_submit(&i,1,&r) || r.down || r.up || r.held!=WPAD_BUTTON_A)return 4;
    i.mask=0;
    if(!local_submit(&i,2,&r) || r.down || r.held || r.up!=WPAD_BUTTON_A)return 5;
    const unsigned buttons[]={WPAD_BUTTON_UP,WPAD_BUTTON_DOWN,WPAD_BUTTON_LEFT,WPAD_BUTTON_RIGHT,
        WPAD_BUTTON_A,WPAD_BUTTON_B,WPAD_BUTTON_MINUS,WPAD_BUTTON_HOME,WPAD_BUTTON_PLUS,
        WPAD_BUTTON_1,WPAD_BUTTON_2};
    unsigned prev=0;
    uint32_t now=3;
    for(unsigned k=0;k<sizeof buttons/sizeof *buttons;k++){
        i.mask=1<<k;
        if(!local_submit(&i,now++,&r) || r.down!=buttons[k] || r.held!=buttons[k] || r.up!=prev)return 6;
        prev=buttons[k];
    }
    i.mask=0;
    const int points[][2]={{500,500},{0,0},{1000,0},{1000,1000},{0,1000}};
    for(unsigned j=0;j<sizeof points/sizeof *points;j++){
        i.u=points[j][0];i.v=points[j][1];
        // Let the real IR glitch filter and smoothing settle after each jump.
        for(int k=0;k<36;k++)if(!local_submit(&i,now++,&r))return 7;
        // The filter in ir.c may retain exactly SMOOTH_IR_RADIUS (8 camera
        // pixels) after an axis-aligned jump. Check that radius in its own
        // units and check virtual coordinates against the filtered center.
        struct ir_t ir;
        WPAD_IR(0,&ir);
        float dx=ir.sx-ir.ax,dy=ir.sy-ir.ay;
        if(!r.valid || r.u!=i.u || r.v!=i.v || dx*dx+dy*dy>64.01f ||
           abs(r.filtered_x-(int)((ir.sx-232)*1000/560+0.5f))>1 ||
           abs(r.filtered_y-(int)((ir.sy-284)*1000/420+0.5f))>1){
            printf("\x1b[5;2HPoint %u valid %d raw %d %d filter %d %d\n",j,r.valid,r.u,r.v,r.filtered_x,r.filtered_y);
            return 8;
        }
    }
    i.mask=32;
    if(!local_submit(&i,now,&r) || r.held!=WPAD_BUTTON_B || !local_alive(now+750))return 9;
    if(local_alive(now+751) || WPAD_Probe(0,NULL)!=WPAD_ERR_NO_CONTROLLER || WPAD_ButtonsHeld(0))return 10;
    if(!parse_input(&i,"/k/0/500/500/0/0") || !local_submit(&i,now+752,&r) || r.held || r.down || r.up)return 11;
    if(WPAD_Probe(1,NULL)!=WPAD_ERR_NO_CONTROLLER || WPAD_DroppedEvents(0))return 12;
    local_close();
    return WPAD_Probe(0,NULL)==WPAD_ERR_NO_CONTROLLER?0:13;
}
