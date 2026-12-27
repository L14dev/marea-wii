#include <assert.h>
#include <stdio.h>
#include "../pan/launcher.h"
#include "../pan/input.h"
int main(void){
    RemoteReport r;
    MareaInput i={0};
    uint8_t mp[6];
    motion_plus(mp,&i);
    assert(!memcmp(mp,(uint8_t[]){0,0,0,131,130,130},6));
    i.gyro[0]=440;i.gyro[1]=-2000;i.gyro[2]=441;
    motion_plus(mp,&i);
    assert((mp[3]&3)==1 && (mp[4]&3)==0 && (mp[5]&3)==2);
    assert(((mp[4]>>2)*256+mp[1])==2134);
    assert(parse_input(&i,"/k/0/500/500/0/0"));
    assert(parse_input(&i,"/k/512/500/500/100/-100/-20/40/2"));
    input_report(&r,&i);assert(!remote_keys(&r));
    assert(parse_input(&i,"/k/16/500/500/0/0/0/0/0/0/-2000/40/-100/0/100"));
    input_report(&r,&i);
    assert(i.gravity&&i.gyro[1]==-2000&&r.bytes[3]==102&&r.bytes[5]==154);
    assert(!parse_input(&i,"/k/0/0/0/0/0/0/0/1/0/3"));
    assert(!parse_input(&i,"/k/0/0/0/0/0/0/0/1/0/0/2001/0/0/0"));
    assert(!parse_input(&i,"/k/0/0/0/0/0/0/0/1/0/0/1/999/0/0"));
    assert(!parse_input(&i,"/k/0/0/0/0/0/0/0/1/0/0/1/999/999/999/"));
    remote_report(&r,16|128,500,500,1);
    assert(remote_keys(&r)==(NAV_HOME|NAV_A));
    const uint8_t expected[18]={0x33,0,0x88,128,128,154,160,128,0x54,96,128,0x64,255,255,255,255,255,255};
    assert(memcmp(r.bytes,expected,sizeof expected)==0);
    for(int u=0;u<=1000;u++){
        remote_report(&r,0x7fff,u,1000-u,1);
        assert(remote_keys(&r)==0x1f9f);
        assert(ir_x(r.bytes+9)-ir_x(r.bytes+6)==192);
        assert(ir_x(r.bytes+9)<1024 && ir_y(r.bytes+6)<768);
    }
    assert(ir_x(r.bytes+6)==16 && ir_y(r.bytes+6)==34);
    remote_report(&r,0x7fff,500,500,0);
    assert(remote_keys(&r)==0);
    for(int i=6;i<18;i++)assert(r.bytes[i]==255);
    assert(channel_allowed(0x000100014c554c5aULL));
    assert(channel_allowed(0x0001000248415941ULL));
    assert(!channel_allowed(0x0000000100000002ULL));
    assert(!channel_allowed(0x0001000048415941ULL));
    assert(!channel_allowed(0x0001000548415941ULL));
    assert(!channel_allowed(0x0001000100012345ULL));
    Navigator n={.count=2};
    assert(!nav_input(&n,NAV_A,1));
    nav_input(&n,NAV_HOME,2);
    nav_input(&n,NAV_MINUS,3);
    assert(n.index==2);
    nav_input(&n,NAV_PLUS,4);
    assert(n.index==0);
    nav_input(&n,NAV_PLUS,5);
    assert(n.index==0);
    nav_input(&n,0,6);nav_input(&n,NAV_PLUS,7);
    assert(n.index==1);
    nav_input(&n,NAV_A,10);nav_input(&n,NAV_PLUS,100);
    nav_input(&n,NAV_PLUS,450);
    assert(n.state==CONFIRM && n.progress==0);
    nav_input(&n,NAV_B,500);assert(n.state==PLAY);
    nav_input(&n,NAV_HOME,600);nav_input(&n,NAV_A,700);
    nav_input(&n,NAV_PLUS,800);nav_input(&n,NAV_PLUS,1900);
    assert(n.state==PLAY);
    n=(Navigator){0};
    nav_input(&n,NAV_HOME,UINT32_MAX-400);nav_input(&n,NAV_A,UINT32_MAX-300);
    for(unsigned i=0;i<15;i++)nav_input(&n,NAV_PLUS,UINT32_MAX-200+i*100);
    assert(n.state==HOLD && n.progress<100);
    nav_input(&n,NAV_PLUS,1299);
    assert(n.state==LEAVING && n.progress==100 && n.index==0);
    n=(Navigator){.count=1};
    unsigned inputs[]={128,0,8,0,16,0,256};
    for(unsigned i=0;i<sizeof(inputs)/sizeof(inputs[0]);i++){
        remote_report(&r,inputs[i],500,500,1);
        nav_input(&n,remote_keys(&r),i*20);
    }
    assert(n.state==HOLD && n.index==1);
    nav_input(&n,0,130);assert(n.state==CONFIRM);
    nav_input(&n,NAV_B,140);assert(n.state==PLAY);
    n=(Navigator){.count=3};
    unsigned arrows[]={128,0,2,2,0,1,0,1,0,8,0,16,0,2,0,4};
    unsigned positions[]={0,0,1,1,1,0,0,3,3,0,0,0,0,0,0,0};
    for(unsigned j=0;j<sizeof(arrows)/sizeof(arrows[0]);j++){
        remote_report(&r,arrows[j],500,500,1);
        assert(nav_input(&n,remote_keys(&r),j*15));
        assert(n.index==positions[j] && n.state==(j<11?BROWSE:CONFIRM));
    }
    puts("IR and translated inputs passed");
    puts("Channel selector and confirmation tests passed");
}
