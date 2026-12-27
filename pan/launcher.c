#include <gccore.h>
#include <ogc/es.h>
#include <ogc/wiilaunch.h>
#include "launcher.h"

Navigator nav;
static u64 titles[1024] __attribute__((aligned(32)));
static const u64 menu=0x0000000100000002ULL;

static int ticket_ok(u64 id){
    u32 count=0;
    return ES_GetNumTicketViews(id,&count)>=0 && count>0 && count<=4;
}
void launcher_init(void){
    u32 total=0;
    nav=(Navigator){0};
    if(ES_GetNumTitles(&total)<0 || total==0 || total>1024)return;
    if(ES_GetTitles(titles,total)<0)return;
    for(u32 i=0;i<total;i++){
        u64 id=titles[i];
#ifdef MAREA_MENU
        // Use our read-only catalog instead of starting a GX forwarder.
        if((u32)id==0x554e454f || (u32)id==0x554c4e52)continue;
#endif
        if(channel_allowed(id) && ticket_ok(id))titles[nav.count++]=id;
    }
}
uint64_t launcher_at(unsigned index){
    if(!index)return menu;
    return index<=nav.count?titles[index-1]:0;
}
uint64_t launcher_target(void){return launcher_at(nav.index);}
uint32_t neighbor_code(int direction){
    if(nav.state!=BROWSE || !nav.count)return 0;
    unsigned i=direction<0?(nav.index?nav.index-1:nav.count):(nav.index+1)%(nav.count+1);
    return i?(uint32_t)titles[i-1]:0;
}
int launcher_run(void){
    u64 id=launcher_target();
    if(nav.state!=LEAVING || (id!=menu && !channel_allowed(id)) || !ticket_ok(id))return -1;
    int rc=WII_Initialize();
    if(rc<0)return rc;
    return id==menu?WII_ReturnToMenu():WII_LaunchTitle(id);
}
