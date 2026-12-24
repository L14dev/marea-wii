#include <assert.h>
#include <stdio.h>
#include "../pan/launcher.h"
int main(void){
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
    puts("Channel selector and confirmation tests passed");
}
