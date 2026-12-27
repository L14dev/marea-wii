#include "btstack.h"
#include "btstack_run_loop_embedded.h"
#include "classic/btstack_link_key_db_memory.h"
#include "lwip/apps/fs.h"
#include "page.h"
#include "launcher.h"
#include "virtual_remote.h"
#include "board.h"
#ifdef MAREA_MENU
#include "menu/menu.h"
#endif
#ifdef MAREA_WPAD
#include "wpad/local.h"
static LocalReading reading;
#else
static VirtualRemote pad;
static RemoteReport report;
#endif
static BoardCache board;
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern const hci_transport_t wii_transport;
extern char pin[],route[];
int btstack_main(int argc,const char **argv);
int stage,frames,arp,ip4,tcp80,udp67,ipv6,discover,offers,requests,acks,dherr,webhits;
#ifndef MAREA_MENU
static int x=4,y=2,goal=15,points,prev;
#endif
static uint32_t last;
static MareaInput input;
int controller_absent(void){
 return stage==4 && btstack_run_loop_get_time_ms()-last>=3000u;
}
void disconnect_controller(void){
 board.valid=0;
#ifdef MAREA_WPAD
 local_close();
 reading=(LocalReading){0};
#else
 vr_clear(&pad);
#endif
 input=(MareaInput){0};
#ifdef MAREA_MENU
 menu_reset();
#else
 prev=0;
 nav_cancel(&nav);
 nav.previous=0;
#endif
}
static void serve(struct fs_file *f,const char *s){
 memset(f,0,sizeof *f);
 f->data=s;f->len=strlen(s);f->index=f->len;f->flags=FS_FILE_FLAGS_HEADER_INCLUDED;
}
int fs_open_custom(struct fs_file *f,const char *url){
 webhits++;
 if(!strcmp(url,"/")||!strcmp(url,"/index.html")||!strcmp(url,"/index.htm")||!strcmp(url,"/ok")){
  serve(f,"HTTP/1.0 200 OK\r\nContent-Type: text/html; charset=utf-8\r\nConnection: close\r\nCache-Control: no-store\r\n\r\n<!doctype html><meta name=viewport content='width=device-width, initial-scale=1'><title>Marea PAN</title><h2>Conexion PAN correcta</h2><form onsubmit='location.href=String.fromCharCode(47)+this.elements[0].value;return false'><p>Introduce los 6 numeros del final de la URL de la tele.</p><input inputmode=numeric pattern='[0-9]{6}' maxlength=6 required> <button>Abrir mando</button></form>");return 1;
 }
 if(strcmp(url,route)==0){
#ifdef MAREA_MENU
  disconnect_controller();
#endif
  board.valid=0;stage=3;serve(f,page);return 1;
 }
 MareaInput next;
 if(strncmp(url,route,7)||!parse_input(&next,url+7)){
  serve(f,"HTTP/1.0 404 Not Found\r\nConnection: close\r\n\r\n");return 1;
 }
 input=next;
#ifdef MAREA_MENU
 uint32_t now=btstack_run_loop_get_time_ms();
 if(!local_submit(&input,now,&reading)){
  disconnect_controller();
  serve(f,"HTTP/1.0 503 Service Unavailable\r\nConnection: close\r\n\r\n");return 1;
 }
 stage=4;last=now;
 menu_input(reading.held,reading.u,reading.v,now);
 MenuPage snapshot;
 menu_page(&snapshot);
 char body[1200];
 int len=menu_json(body,sizeof body,&snapshot);
 if(!len)return 0;
 char *out=malloc(len+160);if(!out)return 0;
 snprintf(out,len+160,"HTTP/1.1 200 OK\r\nContent-Type: application/json\r\nCache-Control: no-store\r\nContent-Length: %d\r\n\r\n%s",len,body);
#else
 int m=input.mask,mode=input.mode;
 if(stage!=4 || controller_absent())board.valid=0;
 stage=4;uint32_t now=btstack_run_loop_get_time_ms();
 if(now-last>750)prev=0;
 last=now;
 int pressed=m&~prev;prev=m;
#ifdef MAREA_WPAD
 if(!local_submit(&input,now,&reading)){
  disconnect_controller();
  serve(f,"HTTP/1.0 503 Service Unavailable\r\nConnection: close\r\n\r\n");return 1;
 }
 int u=reading.u,v=reading.v;
 unsigned keys=reading.held,led=1;
 int collect=(reading.down&NAV_A)!=0,restart=(reading.down&NAV_B)!=0;
#else
 vr_accept(&pad,&input,now);
 vr_read(&pad,&report);
 uint8_t status[7];
 vr_command(&pad,(uint8_t[]){0x15,0},2,status);
 int u=input.u,v=input.v;
 unsigned keys=remote_keys(&report),led=status[3]>>4;
 int collect=pressed&16,restart=pressed&32;
#endif
 x=(u*8+500)/1000;y=(v*4+500)/1000;
 if(!nav_input(&nav,keys,now)){
 if(mode!=2&&(pressed&8192))goal=(goal+17)%45;
 if(collect&&x+y*9==goal){goal=(goal+17)%45;points++;}
 if(restart){goal=15;points=0;}
 }
 char *out=malloc(320);if(!out)return 0;
 char body[144];
 uint64_t id=nav.state?launcher_target():0;
 int len=snprintf(body,sizeof body,"[%d,%d,%d,%d,%u,%u,%u,%u,%u,%u,%u,%u,%u]",x,y,goal,points,
   nav.state,nav.index,nav.count,(unsigned)(id>>32),(unsigned)id,nav.progress,(unsigned)neighbor_code(-1),(unsigned)neighbor_code(1),led);
 snprintf(out,320,"HTTP/1.1 200 OK\r\nContent-Type: application/json\r\nCache-Control: no-store\r\nContent-Length: %d\r\n\r\n%s",len,body);
#endif
 serve(f,out);f->flags|=FS_FILE_FLAGS_HEADER_PERSISTENT;f->pextension=out;return 1;
}
void fs_close_custom(struct fs_file *f){free(f->pextension);}
#ifdef MAREA_MENU
static int check_menu_request(const char *url,const char *expected){
 struct fs_file f={0};
 if(!fs_open_custom(&f,url))return 0;
 int ok=strstr(f.data,expected)!=NULL;
 fs_close_custom(&f);
 return ok;
}
int test_local_requests(void){
 strcpy(route,"/sample");
 catalog.count=1;
 catalog.games[0]=(Entry){"TST001","Marea",GX_WII,GX_CACHE};
 int ok=check_menu_request("/sample/k/16/1001/0/0/0","404 Not Found") && !stage &&
        check_menu_request("/sample/k/0/0/0/0/0","\"view\":0,\"state\":1") &&
        check_menu_request("/sample/k/16/0/0/0/0","\"view\":1") &&
        check_menu_request("/sample/k/0/0/0/0/0","TST001") &&
        check_menu_request("/sample/k/16/0/0/0/0","\"view\":2") &&
        check_menu_request("/sample/k/128/0/0/0/0","\"view\":0") &&
        check_menu_request("/sample/k/512/500/150/0/0","\"at\":1") &&
        check_menu_request("/sample/k/16/500/150/0/0","\"state\":2") &&
        check_menu_request("/sample/k/32/500/150/0/0","\"state\":1");
 disconnect_controller();
 catalog.count=0;catalog.games[0]=(Entry){0};
 nav=(Navigator){0};stage=webhits=last=0;route[0]=0;
 return ok;
}
void draw_game(uint32_t *fb,int width,int height){
 static MenuPage previous;
 MenuPage current;
 menu_page(&current);
 if(!board.valid || memcmp(&previous,&current,sizeof current)){
  menu_paint(fb,width,height,&current);
  previous=current;board.valid=1;
 }
}
void invalidate_menu(void){board.valid=0;}
#else
#ifdef MAREA_WPAD
// Invoke lwIP's URL handler directly, before HCI is initialized. No session
// exists yet. The sample route is replaced by the normal random route on boot.
static int check_request(const char *path,const char *expected){
 struct fs_file f={0};
 if(!fs_open_custom(&f,path))return 0;
 const char *body=strstr(f.data,"\r\n\r\n");
 int ok=expected?body && !strncmp(f.data,"HTTP/1.1 200 ",13) && !strcmp(body+4,expected):
                 !strncmp(f.data,"HTTP/1.0 404 ",13);
 fs_close_custom(&f);
 return ok;
}
int test_local_requests(void){
 strcpy(route,"/sample");
 int ok=check_request("/sample/k/16/1001/250/0/0",NULL) && !stage &&
        check_request("/sample/k/16/750/250/0/0","[6,1,32,1,0,0,0,0,0,0,0,0,1]") &&
        check_request("/sample/k/32/500/500/0/0","[4,2,15,0,0,0,0,0,0,0,0,0,1]") &&
        check_request("/sample/k/128/500/500/0/0","[4,2,15,0,1,0,0,1,2,0,0,0,1]") &&
        check_request("/sample/k/32/500/500/0/0","[4,2,15,0,0,0,0,0,0,0,0,0,1]");
 disconnect_controller();
 nav=(Navigator){0};
 stage=webhits=last=points=0;
 x=4;y=2;goal=15;
 route[0]=0;
 return ok;
}
#endif
void draw_game(uint32_t *fb,int width,int height){
#ifdef MAREA_WPAD
 if(stage!=4)local_close();
 int live=local_alive(btstack_run_loop_get_time_ms());
#else
 if(stage!=4)vr_clear(&pad);
 int live=!vr_expire(&pad,btstack_run_loop_get_time_ms());
#endif
 if(live)printf("\x1b[11;2H\x1b[36;1mMAREA   /   MOVIL LOCAL     PAN   /   SIN NUMERO DE WII     \x1b[37;1m\n");
  else printf("\x1b[11;2HNET %d  ARP %d  IPv4 %d  IPv6 %d        \n",frames,arp,ip4,ipv6);
 if(live)printf("  A recoge  /  B reinicia  /  HOME selector de Marea             \n");
  else printf("  DHCP %d  D %d  O %d  R %d  ACK %d  ERR %d       \n",udp67,discover,offers,requests,acks,dherr);
 if(!live)input=(MareaInput){0};
#ifdef MAREA_WPAD
 if(live)printf("  WPAD LOCAL %04X  IR %4d %4d  Filtro %s %4d %4d      \n",reading.held,reading.u,reading.v,
     reading.valid?"OK":"--",reading.filtered_x,reading.filtered_y);
#else
 if(!live)vr_read(&pad,&report);
 const uint8_t *left=report.bytes+6,*right=report.bytes+9;
 if(live)printf("  HID 33 local %04X  IR (%4u,%3u) (%4u,%3u)               \n",remote_keys(&report),ir_x(left),ir_y(left),ir_x(right),ir_y(right));
#endif
 else printf("  TCP80 %d  HTTP %d   Prueba: http://192.168.7.1/ok        \n",tcp80,webhits);
 printf("\x1b[14;2HEstrellas: %-6d   Botones: %04X    %-10s\n\n",points,live?prev:0,live?"Activo":"En espera");
 if(nav.state){
  board.valid=0;
  uint64_t id=launcher_target();
  unsigned code=(unsigned)id;
  printf("  MAREA  /  CANALES    %u de %u                                \n",nav.index+1,nav.count+1);
  if(nav.index)printf("  Canal %c%c%c%c   %08X-%08X                            \n",code>>24,(code>>16)&255,(code>>8)&255,code&255,(unsigned)(id>>32),code);
  else printf("  Volver al menu original de Wii                              \n");
  printf("  Al salir, el movil se desconecta. Usa un mando real.        \n");
  if(nav.state==BROWSE)printf("  Inclina y vuelve al centro o usa la cruceta. A elegir, B salir.\n");
  else if(nav.state==LEAVING)printf("  Cerrando PAN...                                             \n");
  else printf("  Manten + durante 1.5 s (%3u%%)    B cancelar                \n",nav.progress);
  printf("\x1b[J");
  return;
 }
 int graphical=width>=480 && !(width%2) && height>=464;
 if(!graphical)for(int j=0;j<5;j++){
  printf("      ");
  for(int i=0;i<9;i++){
   int g=i+j*9==goal;
   if(live&&i==x&&j==y)printf("\x1b[36;1m [%c]\x1b[37;1m ",g?'*':'O');
    else printf("%s",g?"\x1b[33;1m  *  \x1b[37;1m":"  .  ");
  }
  printf("\n");
 }
 printf("  %-9s L %4d %4d    R %4d %4d             \n",input.mode==2?"Clasico":input.mode?"Nunchuk":"Wiimote",input.lx,input.ly,input.rx,input.ry);
 if(input.rotation){
  uint8_t mp[6];motion_plus(mp,&input);
  printf("  Giro %5d %5d %5d d/s  ACC %s  MP local %02X%02X%02X%02X%02X%02X    \n",
    input.gyro[0],input.gyro[1],input.gyro[2],input.gravity?"si":"--",mp[0],mp[1],mp[2],mp[3],mp[4],mp[5]);
 }
  else printf("  Apunta con el dedo. A recoge, B reinicia. HOME: canales.\n");
 if(graphical){
  fflush(stdout);
  paint_board(&board,fb,width,height,live?x+9*y:-1,goal);
 }
}
#endif
void prepare_pan(void){
 btstack_memory_init();
 btstack_run_loop_init(btstack_run_loop_embedded_get_instance());
}
void start_pan(void){
 hci_init(&wii_transport,NULL);
 hci_set_link_key_db(btstack_link_key_db_memory_instance());
 btstack_main(0,NULL);
}
void poll_pan(void){btstack_run_loop_embedded_execute_once();}
void stop_pan(void){hci_power_control(HCI_POWER_OFF);}
