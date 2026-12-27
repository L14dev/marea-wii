#include <gccore.h>
#include <ogc/usb.h>
#include <ogc/lwp_watchdog.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "hci_transport.h"
#include "btstack_defines.h"
#include "version.h"
#include "launcher.h"
#include "session_qr.h"
#ifdef MAREA_MENU
#include "menu/menu.h"
#include <fat.h>
extern void invalidate_menu(void);
int menu_mounted;
#endif
#ifdef MAREA_WPAD
#include "wpad/local.h"
extern int test_local_requests(void);
#endif

extern void prepare_pan(void);
extern void start_pan(void);
extern void poll_pan(void);
extern void stop_pan(void);
extern void draw_game(uint32_t *fb,int width,int height);
extern int stage;
char pin[8],route[10];
static volatile int quit;
static s32 fd=-1;
static u8 *evt,*acl,*tx;
static volatile int wr;
static int busy,txcount,completed,lastop,lastEvt,ready;
static u32 sentat,opened;
static const char *phase="Arranque";
extern void notify_sent(void);
static s32 written(s32 n,void *arg){wr=n<0?n:1;return 0;}
static int can_send(uint8_t kind){return !busy;}
static int reserve_buffers(void){
 u32 hi=(u32)SYS_GetArena2Hi(),lo=(u32)SYS_GetArena2Lo();
 if(hi<=lo || hi-lo<8224)return -1;
 u32 base=(hi-8192)&~31u;
 SYS_SetArena2Hi((void*)base);
 evt=(u8*)base;acl=evt+1024;tx=acl+3072;
 memset(evt,0,8192);return 0;
}
static volatile int er,ar;
static int fault,rx;
static void (*deliver)(uint8_t,uint8_t*,uint16_t);
uint32_t hal_time_ms(void){return (uint32_t)ticks_to_millisecs(gettime());}
uint32_t sys_now(void){return hal_time_ms();}
void hal_cpu_disable_irqs(void){}
void hal_cpu_enable_irqs(void){}
void hal_cpu_enable_irqs_and_sleep(void){usleep(1000);}
static void reset(u32 event,void *ctx){quit=1;}
static s32 done(s32 n,void *arg){
 *(volatile int*)arg=n?n:-999;
 return 0;
}
static void read_next(int event){
 int ret=event?USB_ReadIntrMsgAsync(fd,0x81,640,evt+32,done,(void*)&er)
              :USB_ReadBlkMsgAsync(fd,0x82,1760,acl+32,done,(void*)&ar);
 if(ret<0)fault=ret;
}
static void init(const void *config){}
static int begin(void){
 phase="USB init";int r=USB_Initialize();
 if(r>=0)phase="Abrir OH1";if(r>=0)r=USB_OpenDevice(USB_OH1_DEVICE_ID,0x057e,0x0305,&fd);
 if(r<0){fault=r;return -1;}
 phase="Reservar MEM2";
 if(!evt && reserve_buffers()<0){fault=-700;return -1;}
 er=ar=wr=busy=0;opened=hal_time_ms();
 phase="Lectura de eventos";read_next(1);
 if(!fault){phase="Lectura ACL";read_next(0);}
 if(!fault)phase="Esperando comando";
 return fault?-1:0;
}
static int finish(void){
 if(fd>=0)USB_CloseDevice(&fd);
 fd=-1;return 0;
}
static void reg(void (*cb)(uint8_t,uint8_t*,uint16_t)){deliver=cb;}
static int send_hci(uint8_t kind,uint8_t *data,int n){
 if(busy||fd<0||n<=0||n>2048){fault=-701;return -1;}
 memcpy(tx,data,n);
 if(kind==1&&n>=2)lastop=tx[0]|(tx[1]<<8);
 busy=1;wr=0;sentat=hal_time_ms();txcount++;phase="Envio USB";
 int rc=kind==1?USB_WriteCtrlMsgAsync(fd,0x20,0,0,0,n,tx,written,NULL):USB_WriteBlkMsgAsync(fd,2,n,tx,written,NULL);
 if(rc<0){fault=rc;return -1;}return 0;
}
const hci_transport_t wii_transport={
 .name="Wii OH1",.init=init,.open=begin,.close=finish,
 .register_packet_handler=reg,.can_send_packet_now=can_send,.send_packet=send_hci
};
static void pump(void){
 if(wr){
  int result=wr;wr=0;busy=0;
  if(result<0){fault=result;return;}
  completed++;phase="Esperando evento HCI";notify_sent();
 }
 if(busy && hal_time_ms()-sentat>4500){fault=-702;return;}
 if(er){
  int n=er;er=0;
  if(n<2||n>640||n<evt[33]+2){phase="Evento invalido";fault=n;return;}
  n=evt[33]+2;lastEvt=evt[32];phase="Evento recibido";
  if(lastEvt==14&&n>=7&&evt[35]==0x1a&&evt[36]==0x0c)ready=evt[38]==0;
  rx++;deliver(4,evt+32,n);
  if(fd>=0)read_next(1);
 }
 if(ar){
  int n=ar;ar=0;
  if(n<4||n>1760||n!=4+acl[34]+256*acl[35]){fault=n;return;}
  rx++;deliver(2,acl+32,n);
  if(fd>=0)read_next(0);
 }
}
int main(void){
 VIDEO_Init();SYS_SetResetCallback(reset);
 GXRModeObj *mode=VIDEO_GetPreferredMode(NULL);
 void *fb=MEM_K0_TO_K1(SYS_AllocateFramebuffer(mode));
 console_init(fb,20,20,mode->fbWidth,mode->xfbHeight,mode->fbWidth*VI_DISPLAY_PIX_SZ);
 VIDEO_Configure(mode);VIDEO_SetNextFramebuffer(fb);VIDEO_SetBlack(FALSE);VIDEO_Flush();VIDEO_WaitVSync();
 if(mode->viTVMode&VI_NON_INTERLACE)VIDEO_WaitVSync();
 prepare_pan();
#ifdef MAREA_WPAD
 int check=local_start();
 if(!check && !test_local_requests())check=14;
 if(check){
  printf("\x1b[2;2HWPAD TEST ERROR %d. RESET para salir.\n",check);
  fflush(stdout);
  while(!quit)VIDEO_WaitVSync();
  return 1;
 }
#endif
 srand((unsigned)gettime());
 snprintf(pin,sizeof pin,"%04u",1000u+rand()%9000u);
 snprintf(route,sizeof route,"/%06u",100000u+rand()%900000u);
 printf("\x1b[2;2HMAREA PAN " MAREA_VERSION "   /   Bluetooth experimental\n");
#ifdef MAREA_WPAD
 printf("  WPAD TEST PASS   /   Prueba local simulada\n");
#else
 printf("\n");
#endif
 printf("  Iniciando Bluetooth...  RESET para salir.\n");
 fflush(stdout);
 launcher_init();
#ifdef MAREA_MENU
 printf("  Catalogo GX: leyendo SD y USB...\n");fflush(stdout);
 menu_mounted=fatInitDefault();
 if(menu_mounted){
  catalog_scan(&catalog,"sd:",GX_SD);
  catalog_scan(&catalog,"usb:",GX_USB);
  catalog_sort(&catalog);
 }
 int menu_visible=0;
#endif
 start_pan();
 SessionQR qr;
 int showing=0,qr_protocol=-1,qr_ready=0;
 u32 last=hal_time_ms()-200;
 while(!quit){
  if(!fault){pump();poll_pan();}else usleep(10000);
  u32 now=hal_time_ms();
#ifdef MAREA_WPAD
  if(fault)local_close();
  else local_alive(now);
#endif
  if(nav.state==LEAVING && now-nav.started>=350)break;
  if(nav.state!=PLAY && (now-nav.last>750 || stage==5 || fault)){
#ifdef MAREA_MENU
   menu_reset();
#else
   nav_cancel(&nav);
#endif
  }
  if(now-last<(stage==4?33u:150u))continue;
  last=now;
  extern int controller_absent(void);
  int absent=controller_absent();
#ifdef MAREA_MENU
  if(!fault && stage==4 && menu.armed && mode->fbWidth>=480 && mode->xfbHeight>=400){
   if(!menu_visible)invalidate_menu();
   draw_game(fb,mode->fbWidth,mode->xfbHeight);
   menu_visible=1;continue;
  }
  if(menu_visible){
   printf("\x1b[2J\x1b[2;2HMAREA PAN " MAREA_VERSION "   /   WPAD TEST PASS\n");
   menu_visible=0;showing=0;
  }
  if(stage==4 && !menu.armed)absent=1;
#endif
  int waiting=!fault && (stage!=4 || absent) && mode->xfbHeight>=QR_SIDE+200 && mode->fbWidth>=QR_SIDE;
  int repaint=showing!=waiting;
  if(showing!=waiting){
   printf("\x1b[11;0H\x1b[J");
   showing=waiting;
  }
  int secure=0;
  const char *states[]={"Iniciando adaptador","Visible: Marea PAN","Red PAN abierta","Mando web cargado","Datos del mando recibidos","Red cerrada","Error de enlace PAN","Enlace Bluetooth sin PAN"};
  printf("\x1b[4;2H%-32s RX %u    \n",absent?"Sin datos: reconecta el mando":states[stage],rx);
  printf("  Ajustes > Bluetooth > Marea PAN   PIN %s\n",pin);
#ifdef MAREA_TLS
  extern int tls_configured; extern const char *tls_status;
  secure=tls_configured;
  if(tls_configured) printf("  Safari HTTPS (prueba): https://192.168.7.1%s\n",route);
  else printf("  TLS (%s). Tactil: http://192.168.7.1%s\n",tls_status,route);
#else
  printf("  Safari: http://192.168.7.1%s\n",route);
#endif
  printf("  Boton RESET de la consola para salir.\n");
  printf("  TX %d  OK %d  CMD %04X  EVT %02X  SCAN %d    \n",txcount,completed,lastop,lastEvt,ready);
  printf("  %-25s  USB %d   %us      \n",phase,fd,(unsigned)(now-opened)/1000);
  if(!stage && !fault && now-opened>8000)printf("  %s                                     \n",rx?"HCI incompleto":txcount?"Sin eventos del adaptador":"Sin comandos de inicio");
  else printf("                                                \n");
  if(fault)printf("  Error de transporte USB %d         \n",fault);
  else if(waiting){
   if(qr_protocol!=secure){repaint=1;qr_protocol=secure;qr_ready=session_qr(&qr,route,secure);}
   printf("  %s\n",qr_ready?"Conecta Bluetooth y escanea el QR. No compartas la pantalla.":"Escribe la URL completa en Safari.");
  }
#ifndef MAREA_MENU
  else if(stage)draw_game(fb,mode->fbWidth,mode->xfbHeight);
#endif
  fflush(stdout);
  if(waiting && qr_ready && repaint)paint_qr(&qr,fb,mode->fbWidth,mode->xfbHeight);
 }
#ifdef MAREA_WPAD
 local_close();
#endif
 if(!fault){
  stop_pan();
  u32 start=hal_time_ms();
  while(fd>=0&&!fault&&hal_time_ms()-start<1000){pump();poll_pan();}
 }
 finish();
 if(!quit && !fault && nav.state==LEAVING){
  int result=launcher_run();
  VIDEO_SetBlack(FALSE);VIDEO_Flush();
  printf("\x1b[2J\x1b[2;2HNo se pudo abrir el destino (%d). Volviendo a Homebrew.\n",result);
  fflush(stdout);sleep(4);
 }
 return 0;
}

void notify_sent(void){
 uint8_t packet[2]={HCI_EVENT_TRANSPORT_PACKET_SENT,0};
 deliver(4,packet,2);
}
