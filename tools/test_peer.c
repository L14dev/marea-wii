#include <assert.h>
#include "../pan/wpad/peer.h"

int main(void){
    LocalPeer p={0};
    uint8_t reply[22];
    uint8_t read[]={0x17,0,0,0,0x16,0,7};
    assert(peer_command(&p,read,7,reply)<0);
    peer_open(&p);
    assert(!peer_ready(&p) && p.remote.mode==0x30);
    for(size_t i=0;i<7;i++)assert(peer_command(&p,read,i,reply)<0);
    for(size_t i=1;i<7;i++){
        read[i]^=0x80;
        assert(peer_command(&p,read,7,reply)<0);
        read[i]^=0x80;
    }
    assert(!p.calibrated && peer_command(&p,read,7,reply)==22);
    assert(!memcmp(reply,(uint8_t[22]){0x21,0,0,0x60,0,0x16,128,128,128,0,154,154,154},22));
    uint8_t reg[22]={0x16,4,0xb0,0,0x30,1,8};
    assert(peer_command(&p,reg,22,reply)<0);
    assert(peer_command(&p,(uint8_t[]){0x11,0x12},2,reply)==5);
    assert(peer_command(&p,(uint8_t[]){0x13,6},2,reply)==5);
    assert(peer_command(&p,(uint8_t[]){0x1a,6},2,reply)==5 && reply[3]==0x1a);
    for(size_t i=0;i<22;i++)assert(peer_command(&p,reg,i,reply)<0);
    reg[2]=0xa4;assert(peer_command(&p,reg,22,reply)<0);
    reg[2]=0xb0;assert(peer_command(&p,reg,22,reply)==5 && reply[3]==0x16);
    reg[4]=0x33;reg[6]=3;assert(peer_command(&p,reg,22,reply)<0);
    reg[4]=0;reg[5]=9;assert(peer_command(&p,reg,22,reply)==5);
    reg[4]=0x1a;reg[5]=2;assert(peer_command(&p,reg,22,reply)==5);
    reg[4]=0x33;reg[5]=1;reg[6]=3;assert(peer_command(&p,reg,22,reply)==5);
    assert(!peer_ready(&p));
    assert(peer_command(&p,(uint8_t[]){0x12,6,0x33},3,reply)==5 && peer_ready(&p));
    for(int u=0;u<=1000;u++){
        MareaInput i={.mask=48,.u=u,.v=1000-u};
        RemoteReport report;
        peer_sample(&p,&i,UINT32_MAX-20);
        assert(vr_read(&p.remote,&report)==18 && remote_keys(&report)==12);
        uint8_t *a=report.bytes+6,*b=a+3;
        assert(ir_x(b)==ir_x(a)+192 && ir_y(a)==ir_y(b));
        assert(ir_x(a)>=135 && ir_x(b)<=887 && ir_y(a)>=284 && ir_y(a)<=704);
    }
    assert(!vr_expire(&p.remote,729) && vr_expire(&p.remote,730) && !peer_ready(&p));
    peer_open(&p);
    assert(!p.registers && !p.calibrated && !p.camera && !remote_keys(&p.remote.sample));
    puts("Local calibration, IR negotiation, bounds, expiry and reset passed");
}
