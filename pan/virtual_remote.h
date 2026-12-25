#ifndef MAREA_VIRTUAL_REMOTE_H
#define MAREA_VIRTUAL_REMOTE_H
#include "input.h"

// Report IDs and payload only. This endpoint is private to the current DOL.
typedef struct {
    RemoteReport sample;
    uint8_t mode,leds,rumble,ir,continuous;
    uint32_t last;
    int connected;
} VirtualRemote;

static inline void vr_clear(VirtualRemote *v){
    *v=(VirtualRemote){.mode=0x30};
    remote_report(&v->sample,0,0,0,0);
}

// Output reports: LED, rumble, reporting mode, IR and status request.
// Returns response size, 0 for no response, -1 for unsupported/malformed.
static inline int vr_command(VirtualRemote *v,const uint8_t *cmd,size_t len,uint8_t reply[7]){
    if(!v->connected || len<2 || len!=(cmd[0]==0x12?3u:2u))return -1;
    switch(cmd[0]){
        case 0x10: break;
        case 0x11: v->leds=cmd[1]&0xf0;break;
        case 0x12:
            if(cmd[2]!=0x30 && cmd[2]!=0x31 && cmd[2]!=0x33)return -1;
            v->mode=cmd[2];v->continuous=(cmd[1]&4)!=0;break;
        case 0x13: v->ir=(cmd[1]&4)!=0;break;
        case 0x15: break;
        default: return -1;
    }
    v->rumble=cmd[1]&1;
    reply[1]=v->sample.bytes[1];reply[2]=v->sample.bytes[2];
    if(cmd[0]==0x15){
        reply[0]=0x20;reply[3]=v->leds|(v->ir?8:0);
        reply[4]=reply[5]=reply[6]=0; // No phone battery data.
        return 7;
    }
    if(cmd[0]==0x10 || !(cmd[1]&2))return 0;
    reply[0]=0x22;reply[3]=cmd[0];reply[4]=0;
    return 5;
}

static inline int vr_expire(VirtualRemote *v,uint32_t now){
    if(v->connected && now-v->last>750)vr_clear(v);
    return !v->connected;
}

static inline void vr_accept(VirtualRemote *v,const MareaInput *i,uint32_t now){
    if(vr_expire(v,now)){
        vr_clear(v);v->connected=1;
        uint8_t reply[7];
        vr_command(v,(uint8_t[]){0x11,0x10},2,reply);
        vr_command(v,(uint8_t[]){0x13,4},2,reply);
        vr_command(v,(uint8_t[]){0x12,4,0x33},3,reply);
    }
    v->last=now;
    input_report(&v->sample,i);
}

static inline int vr_read(const VirtualRemote *v,RemoteReport *out){
    if(!v->connected){remote_report(out,0,0,0,0);return 0;}
    int n=v->mode==0x30?3:v->mode==0x31?6:18;
    memset(out->bytes,0xff,sizeof out->bytes);
    memcpy(out->bytes,v->sample.bytes,v->ir?n:(n>6?6:n));
    out->bytes[0]=v->mode;
    return n;
}
#endif
