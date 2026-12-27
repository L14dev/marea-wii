// Private libogc v3.2.1 build. See build.sh for the section and import checks.
// Use the original WPAD queue, event callback, calculations and public readers.
// This translation unit supplies a separate bootstrap; WPAD_Init is discarded.
#include <ogc/conf.h>
#define CONF_GetSensorBarPosition() 1
#define CONF_GetIRSensitivity() 3
#include <wiiuse/wpad.c>
#include "local.h"
#include "peer.h"

static LocalPeer peer;
static struct bte_pcb link_slot;
static int linked,failed;
static uint8_t pending[22];
static int pending_size;

// Single-threaded, private replacement for the BTE callbacks in io_wii.c.
// No L2CAP, physical addresses, controller database or pairing keys.
struct bte_pcb *bte_new(void){
    if(linked)return NULL;
    linked=1;
    link_slot=(struct bte_pcb){0};
    return &link_slot;
}
void bte_free(struct bte_pcb *pcb){if(pcb==&link_slot)linked=0;}
void bte_arg(struct bte_pcb *pcb,void *arg){pcb->cbarg=arg;}
void bte_received(struct bte_pcb *pcb,s32 (*cb)(void *,void *,u16)){pcb->recv=cb;}
void bte_disconnected(struct bte_pcb *pcb,s32 (*cb)(void *,struct bte_pcb *,u8)){pcb->disconn_cfm=cb;}
s32 bte_listenasync(struct bte_pcb *pcb,struct bd_addr *addr,s32 (*cb)(void *,struct bte_pcb *,u8)){
    (void)addr;
    return cb(pcb->cbarg,pcb,ERR_OK);
}
s32 bte_listenasync_step2(struct bte_pcb *pcb,s32 (*cb)(void *,struct bte_pcb *,u8)){
    return cb(pcb->cbarg,pcb,ERR_OK);
}
s32 bte_disconnect(struct bte_pcb *pcb){
    if(!linked || pcb!=&link_slot || !pcb->disconn_cfm)return ERR_CONN;
    return pcb->disconn_cfm(pcb->cbarg,pcb,ERR_OK);
}
void local_ignore_power_delay(u32 duration){(void)duration;}

// wiiuse issues one command at a time. Never re-enter its parser while it is
// still enqueueing a command with interrupts disabled.
s32 bte_senddata(struct bte_pcb *pcb,void *data,u16 len){
    if(!linked || pcb!=&link_slot || pending_size || failed || !data ||
       (pending_size=peer_command(&peer,data,len,pending))<=0){
        failed=1;
        return ERR_VAL;
    }
    return ERR_OK;
}

static int drain(void){
    for(int k=0;k<64 && pending_size>0 && !failed;k++){
        uint8_t reply[sizeof pending];
        int n=pending_size;
        if(n>(int)sizeof reply || n>MAX_PAYLOAD || !linked || !link_slot.recv)return 0;
        memcpy(reply,pending,n);
        pending_size=0;
        if(link_slot.recv(link_slot.cbarg,reply,n)!=ERR_OK)return 0;
    }
    return !failed && !pending_size && !__wpads[0]->cmd_head;
}

static wiimote *local_assign(wiimote_listen *listener,u8 err){
    return !err && listener==&__wpads_listen[0]?__wpads[0]:NULL;
}

static int connect_peer(void){
    struct bd_addr synthetic={{1,0,0,0,0,2}};
    peer_open(&peer);
    // Start at the default format for every negotiation, including reconnects.
    if(WPAD_SetDataFormat(0,WPAD_FMT_BTNS)!=WPAD_ERR_NONE ||
       !wiiuse_accept(&__wpads_listen[0],&synthetic,NULL,local_assign) ||
       WPAD_Probe(0,NULL)!=WPAD_ERR_NOT_READY || !drain())return 0;
    u32 type=WPAD_EXP_UNKNOWN;
    return WPAD_Probe(0,&type)==WPAD_ERR_NONE && type==WPAD_EXP_NONE &&
           WPAD_SetVRes(0,1001,1001)==WPAD_ERR_NONE &&
           WPAD_SetDataFormat(0,WPAD_FMT_BTNS_ACC_IR)==WPAD_ERR_NONE &&
           drain() && peer_ready(&peer);
}

void local_close(void){
    if(linked)bte_disconnect(&link_slot);
    pending_size=0;
    peer=(LocalPeer){0};
}

int local_alive(uint32_t now){
    if(linked && (failed || vr_expire(&peer.remote,now)))local_close();
    return linked;
}

int local_feed(const MareaInput *input,uint32_t now){
    if(!__wpads || failed)return 0;
    if(!local_alive(now) && !connect_peer())goto error;
    RemoteReport report;
    peer_sample(&peer,input,now);
    int n=vr_read(&peer.remote,&report);
    if(n!=sizeof report.bytes || link_slot.recv(link_slot.cbarg,report.bytes,n)!=ERR_OK || !drain())goto error;
    return 1;
error:
    failed=1;
    local_close();
    return 0;
}

int local_bootstrap(void){
    if(__wpads)return 0;
    __wpads=wiiuse_init(WPAD_MAX_DEVICES,__wpad_eventCB);
    if(!__wpads)return 0;
    __wpads_inited=WPAD_STATE_ENABLED;
    return 1;
}
