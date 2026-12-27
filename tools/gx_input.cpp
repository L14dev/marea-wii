// Test DOL only. GX r1283 input and list navigation with simulated reports.
// Nothing from this executable is installed or shipped in the SD package.
#include <cstddef>
#include <cstdio>
#include "gx-types.inc"
extern "C" {
#include "wpad/local.h"
int local_feed(const MareaInput *,uint32_t);
}
static_assert(GAME_HEADER_CACHE_VERSION==1282 && offsetof(discHdr,title)==32);
static_assert(sizeof(wiiCache)==364 && sizeof(gcCache)==558);

// Substitute only the surrounding application: Wii U, screenshots, vibration,
// geometry, and the view's listChanged callback. Actual PAD and WPAD readers.
constexpr struct {int rumble;} Settings={0};
constexpr int ON=1;
void DoRumble(int){}
void ScreenShot(){}
bool WiiDRC_Inited(){return false;}
bool WiiDRC_Connected(){return false;}
bool WiiDRC_ScanPads(){return false;}
u32 WiiDRC_ButtonsDown(){return 0;}
u32 WiiDRC_ButtonsUp(){return 0;}
u32 WiiDRC_ButtonsHeld(){return 0;}
s16 WiiDRC_lStickX(){return 0;}
s16 WiiDRC_lStickY(){return 0;}
s16 WiiDRC_rStickX(){return 0;}
s16 WiiDRC_rStickY(){return 0;}
u32 wiidrc_to_pad(u32){return 0;}
#ifndef MAX
#define MAX(x,y) ((x)>(y)?(x):(y))
#endif
#define LIMIT(v,lo,hi) ((v)<(lo)?(lo):(v)>(hi)?(hi):(v))
struct Geometry {
    int GetTop(){return 0;}
    int GetLeft(){return 0;}
    int GetHeight(){return 300;}
    void SetPosition(int,int,int){}
} geometry;
Geometry *pointer[4]={&geometry,&geometry,&geometry,&geometry};
struct GuiScrollbar {
    enum {LISTMODE,ICONMODE};
    int Mode=LISTMODE,SelInd=0,SelItem=0,RowSize=1,PageSize=6,EntryCount=19,selection=0;
    bool MovePointer=false;
    Geometry *arrowDownBtn=&geometry,*arrowUpBtn=&geometry,*scrollbarBoxBtn=&geometry;
    void listChanged(int row,int offset){selection=row+offset;}
    void ScrollOneUp();
    void ScrollOneDown();
    void CheckDPadControls(GuiTrigger *t);
};
#include "gx-input.inc"

static unsigned now;
static GuiScrollbar list;
static bool step(int mask){
    MareaInput sample={};sample.u=sample.v=500;sample.mask=mask;
    // UpdatePads owns the single scan. Calling local_submit would scan twice.
    if(!local_feed(&sample,++now))return false;
    UpdatePads();
    list.CheckDPadControls(&userInput[0]);
    return userInput[0].chan==0 && !userInput[0].wpad.err && !userInput[1].wpad.btns_h;
}
static int exercise(){
    if(local_start())return 1;
    for(int j=0;j<36;j++)if(!step(0))return 2;
    const WPADData &d=userInput[0].wpad;
    if(!d.ir.valid || d.ir.x<490 || d.ir.x>510 || d.ir.y<490 || d.ir.y>510)return 3;
    if(!step(2)||list.selection!=1||!step(2)||list.selection!=1||!step(0))return 4;
    if(!step(8)||list.selection!=7||!step(0)||!step(1)||list.selection!=6)return 5;
    if(!step(0)||!step(4)||list.selection!=0||!step(0))return 6;
    GuiTrigger a;a.SetSimpleTrigger(-1,WPAD_BUTTON_A,0);
    if(!step(16)||d.btns_d!=a.wpad.btns_d||!step(16)||d.btns_d||d.btns_h!=WPAD_BUTTON_A)return 7;
    if(!step(0)||d.btns_u!=WPAD_BUTTON_A||!step(32)||d.btns_d!=WPAD_BUTTON_B)return 8;
    now+=751;
    if(local_alive(now)||WPAD_Probe(0,nullptr)!=WPAD_ERR_NO_CONTROLLER)return 9;
    if(!step(0)||d.btns_d||d.btns_h||d.btns_u)return 10;
    local_close();return 0;
}
int main(){
    VIDEO_Init();PAD_Init();
    auto *mode=VIDEO_GetPreferredMode(nullptr);
    void *fb=MEM_K0_TO_K1(SYS_AllocateFramebuffer(mode));
    console_init(fb,20,20,mode->fbWidth,mode->xfbHeight,mode->fbWidth*VI_DISPLAY_PIX_SZ);
    VIDEO_Configure(mode);VIDEO_SetNextFramebuffer(fb);VIDEO_SetBlack(FALSE);VIDEO_Flush();VIDEO_WaitVSync();
    int code=exercise();
    printf("\x1b[3;3HMAREA   /   GX INPUT TEST\n\n");
    if(code)printf("   ERROR %d\n",code);
    else printf("   GX TEST PASS\n");
    fflush(stdout);for(;;)VIDEO_WaitVSync();
}
