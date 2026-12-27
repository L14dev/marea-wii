#ifndef MAREA_WPAD_PEER_H
#define MAREA_WPAD_PEER_H
#include "../virtual_remote.h"

// A single remote, with no extensions. Only wiiuse can submit commands here.
// Neither address space below is backed by memory on the console.
typedef struct {
    VirtualRemote remote;
    unsigned calibrated, camera, registers;
} LocalPeer;

static inline void peer_open(LocalPeer *p){
    *p=(LocalPeer){0};
    vr_clear(&p->remote);
    p->remote.connected=1;
}

static inline int peer_command(LocalPeer *p,const uint8_t *cmd,size_t n,uint8_t out[22]){
    VirtualRemote *v=&p->remote;
    if(!v->connected || n<2)return -1;
    switch(cmd[0]){
        case 0x17: { // Read only the seven calibration bytes at offset 0x16.
            static const uint8_t calibration[]={128,128,128,0,154,154,154};
            if(n!=7 || (cmd[1]&~1) || memcmp(cmd+2,(uint8_t[]){0,0,0x16,0,7},5))return -1;
            memset(out,0,22);
            out[0]=0x21;out[1]=v->sample.bytes[1];out[2]=v->sample.bytes[2];
            out[3]=0x60;out[5]=0x16;
            memcpy(out+6,calibration,sizeof calibration);
            p->calibrated=1;
            v->rumble=cmd[1]&1;
            return 22;
        }
        case 0x1a:
            if(n!=2)return -1;
            p->camera=(cmd[1]&4)!=0;
            if(!p->camera)p->registers=0;
            break;
        case 0x16: // Accept only the four IR writes used for extended mode.
            if(n!=22 || !v->ir || !p->camera || (cmd[1]&~1)!=4 || cmd[2]!=0xb0 || cmd[3])return -1;
            if(cmd[4]==0x30 && cmd[5]==1 && cmd[6]==8)p->registers=1;
            else if(cmd[4]==0 && cmd[5]==9 && p->registers==1)p->registers=3;
            else if(cmd[4]==0x1a && cmd[5]==2 && p->registers==3)p->registers=7;
            else if(cmd[4]==0x33 && cmd[5]==1 && cmd[6]==3 && p->registers==7)p->registers=15;
            else return -1;
            break;
        default:
            return vr_command(v,cmd,n,out);
    }
    v->rumble=cmd[1]&1;
    if(cmd[0]!=0x16 && !(cmd[1]&2))return 0;
    out[0]=0x22;out[1]=v->sample.bytes[1];out[2]=v->sample.bytes[2];
    out[3]=cmd[0];out[4]=0;
    return 5;
}

static inline int peer_ready(const LocalPeer *p){
    const VirtualRemote *v=&p->remote;
    return v->connected && p->calibrated && p->camera && p->registers==15 &&
           v->leds==0x10 && v->ir && v->continuous && v->mode==0x33;
}

static inline void peer_sample(LocalPeer *p,const MareaInput *i,uint32_t now){
    // The phone has already converted its attitude into screen coordinates.
    // Keep the virtual camera level to avoid applying roll a second time.
    RemoteReport *r=&p->remote.sample;
    remote_report(r,i->mode==2?i->mask&511:i->mask,i->u,i->v,1);
    // libogc 4:3: 560 x 420, Y offset +110 for a bar above the TV, mirrored X.
    int x=511-(i->u-500)*560/1000, y=494+(i->v-500)*420/1000;
    ir_point(r->bytes+6,x-96,y);
    ir_point(r->bytes+9,x+96,y);
    p->remote.last=now;
}
#endif
