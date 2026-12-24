#include "btstack.h"
#include "btstack_run_loop_embedded.h"
#include "classic/btstack_link_key_db_memory.h"
#include "lwip/apps/fs.h"
#include "page.h"
#include "launcher.h"
#include "remote_report.h"
static RemoteReport report;
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern const hci_transport_t wii_transport;
extern char pin[],route[];
int btstack_main(int argc,const char **argv);
int stage,frames,arp,ip4,tcp80,udp67,ipv6,discover,offers,requests,acks,dherr,webhits;
static int x=4,y=2,goal=15,points,prev;
static uint32_t last;
static int axes[4],profile;
static void serve(struct fs_file *f,const char *s){
 memset(f,0,sizeof *f);
 f->data=s;f->len=strlen(s);f->index=f->len;f->flags=FS_FILE_FLAGS_HEADER_INCLUDED;
}
int fs_open_custom(struct fs_file *f,const char *url){
 webhits++;
 if(!strcmp(url,"/")||!strcmp(url,"/index.html")||!strcmp(url,"/index.htm")||!strcmp(url,"/ok")){
  serve(f,"HTTP/1.0 200 OK\r\nContent-Type: text/html; charset=utf-8\r\nConnection: close\r\nCache-Control: no-store\r\n\r\n<!doctype html><meta name=viewport content='width=device-width, initial-scale=1'><title>Marea PAN</title><h2>Conexion PAN correcta</h2><form onsubmit='location.href=String.fromCharCode(47)+this.elements[0].value;return false'><p>Introduce los 6 numeros del final de la URL de la tele.</p><input inputmode=numeric pattern='[0-9]{6}' maxlength=6 required> <button>Abrir mando</button></form>");return 1;
 }
 if(strcmp(url,route)==0){stage=3;serve(f,page);return 1;}
 int m=0,u=0,v=0,p=0,q=0,r=0,t=0,mode=0;char c;
 int count=strncmp(url,route,7)?0:sscanf(url+7,"/k/%5d/%4d/%4d/%4d/%4d/%4d/%4d/%1d%c",&m,&u,&v,&p,&q,&r,&t,&mode,&c);
 int valid=count==8 && (mode==1||mode==2);
 if(count==5)valid=sscanf(url+7,"/k/%5d/%4d/%4d/%4d/%4d%c",&m,&u,&v,&p,&q,&c)==5;
 if(!valid||m<0||m>(mode==2?32767:16383)||u<0||u>1000||v<0||v>1000||
    abs(p)>100||abs(q)>100||abs(r)>100||abs(t)>100){
  serve(f,"HTTP/1.0 404 Not Found\r\nConnection: close\r\n\r\n");return 1;
 }
 axes[0]=p;axes[1]=q;axes[2]=r;axes[3]=t;profile=mode;
 stage=4;uint32_t now=btstack_run_loop_get_time_ms();
 if(now-last>750)prev=0;
 last=now;x=(u*8+500)/1000;y=(v*4+500)/1000;
 int pressed=m&~prev;prev=m;
 remote_report(&report,m,u,v,1);
 if(!nav_input(&nav,remote_keys(&report),now)){
 if(mode!=2&&(pressed&8192))goal=(goal+17)%45;
 if((pressed&16)&&x+y*9==goal){goal=(goal+17)%45;points++;}
 if(pressed&32){goal=15;points=0;}
 }
 char *out=malloc(320);if(!out)return 0;
 char body[144];
 uint64_t id=nav.state?launcher_target():0;
 int len=snprintf(body,sizeof body,"[%d,%d,%d,%d,%u,%u,%u,%u,%u,%u,%u,%u]",x,y,goal,points,
   nav.state,nav.index,nav.count,(unsigned)(id>>32),(unsigned)id,nav.progress,(unsigned)neighbor_code(-1),(unsigned)neighbor_code(1));
 snprintf(out,320,"HTTP/1.1 200 OK\r\nContent-Type: application/json\r\nCache-Control: no-store\r\nContent-Length: %d\r\n\r\n%s",len,body);
 serve(f,out);f->flags|=FS_FILE_FLAGS_HEADER_PERSISTENT;f->pextension=out;return 1;
}
void fs_close_custom(struct fs_file *f){free(f->pextension);}
void draw_game(void){
 int live=stage==4&&btstack_run_loop_get_time_ms()-last<900;
 printf("\x1b[11;2HNET %d  ARP %d  IPv4 %d  IPv6 %d        \n",frames,arp,ip4,ipv6);
 printf("  DHCP %d  D %d  O %d  R %d  ACK %d  ERR %d       \n",udp67,discover,offers,requests,acks,dherr);
 if(!live)remote_report(&report,0,0,0,0);
 const uint8_t *left=report.bytes+6,*right=report.bytes+9;
 if(live)printf("  HID 33 local %04X  IR (%4u,%3u) (%4u,%3u)               \n",remote_keys(&report),ir_x(left),ir_y(left),ir_x(right),ir_y(right));
 else printf("  TCP80 %d  HTTP %d   Prueba: http://192.168.7.1/ok        \n",tcp80,webhits);
 printf("\x1b[14;2HEstrellas: %-6d   Botones: %04X    %-10s\n\n",points,live?prev:0,live?"Activo":"En espera");
 if(nav.state){
  uint64_t id=launcher_target();
  unsigned code=(unsigned)id;
  printf("  MAREA  /  CANALES    %u de %u                                \n",nav.index+1,nav.count+1);
  if(nav.index)printf("  Canal %c%c%c%c   %08X-%08X                            \n",code>>24,(code>>16)&255,(code>>8)&255,code&255,(unsigned)(id>>32),code);
  else printf("  Volver al menu original de Wii                              \n");
  printf("  Al salir, el movil se desconecta. Usa un mando real.        \n");
  if(nav.state==BROWSE)printf("  -/+ cambiar    A seleccionar    B cancelar                  \n");
  else if(nav.state==LEAVING)printf("  Cerrando PAN...                                             \n");
  else printf("  Manten + durante 1.5 s (%3u%%)    B cancelar                \n",nav.progress);
  printf("\x1b[J");
  return;
 }
 for(int j=0;j<5;j++){
  printf("      ");
  for(int i=0;i<9;i++){
   int g=i+j*9==goal;
   printf(" %s ",i==x&&j==y?(g?"[*]":"[O]"):(g?" * ":" . "));
  }
  printf("\n");
 }
 printf("  %-9s L %4d %4d    R %4d %4d             \n",profile==2?"Clasico":profile?"Nunchuk":"Wiimote",live?axes[0]:0,live?axes[1]:0,live?axes[2]:0,live?axes[3]:0);
 printf("  Apunta con el dedo. A recoge, B reinicia. HOME: canales.\n");
}
void start_pan(void){
 btstack_memory_init();
 btstack_run_loop_init(btstack_run_loop_embedded_get_instance());
 hci_init(&wii_transport,NULL);
 hci_set_link_key_db(btstack_link_key_db_memory_instance());
 btstack_main(0,NULL);
}
void poll_pan(void){btstack_run_loop_embedded_execute_once();}
void stop_pan(void){hci_power_control(HCI_POWER_OFF);}
