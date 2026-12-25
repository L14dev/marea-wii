#include <assert.h>
#include "../pan/virtual_remote.h"
#include "../pan/session_qr.h"
#include "../pan/board.h"

static void test_qr(int secure){
    SessionQR qr;
    static uint32_t pixels[480][320];
    assert(session_qr(&qr,"/123456",secure));
    paint_qr(&qr,pixels[0],640,480);
    FILE *f=fopen(secure?"https.pgm":"http.pgm","wb");
    assert(f);
    fprintf(f,"P5\n640 480\n255\n");
    for(int y=0;y<480;y++)for(int x=0;x<640;x++)fputc(pixels[y][x/2]>>24,f);
    assert(fclose(f)==0);
}

int main(void){
    static uint32_t screen[320*480];
    BoardCache cache={0};
    assert(!paint_board(&cache,screen,640,400,0,44));
    assert(!paint_board(&cache,screen,639,480,0,44));
    assert(paint_board(&cache,screen,640,480,0,44));
    assert(screen[327*320+52+17]==0xc38ac32bu);
    assert(screen[447*320+52+8*24+11]==0xc434c49bu);
    assert(!screen[311*320+52] && !screen[462*320+52]);
    assert(paint_board(&cache,screen,640,480,1,1));
    assert(screen[327*320+52+17]!=0xc38ac32bu);
    assert(screen[327*320+52+24+11]==0xc434c49bu);
    assert(screen[327*320+52+24+17]==0xc38ac32bu);
    VirtualRemote v={0};RemoteReport out;uint8_t response[7];
    MareaInput i={.mask=16,.u=500,.v=500};
    assert(!vr_read(&v,&out));
    vr_accept(&v,&i,UINT32_MAX-100);
    assert(vr_read(&v,&out)==18 && out.bytes[0]==0x33 && remote_keys(&out)==8);
    assert(vr_command(&v,(uint8_t[]){0x15,0},2,response)==7);
    assert(!memcmp(response,(uint8_t[]){0x20,0,8,0x18,0,0,0},7));
    assert(vr_command(&v,(uint8_t[]){0x11,0x23},2,response)==5);
    assert(v.leds==0x20 && v.rumble && response[0]==0x22 && response[3]==0x11);
    assert(vr_command(&v,(uint8_t[]){0x12,0,0x32},3,response)<0);
    assert(vr_command(&v,(uint8_t[]){0x12,0},2,response)<0);
    assert(v.mode==0x33 && v.rumble);
    assert(!vr_command(&v,(uint8_t[]){0x13,0},2,response));
    assert(vr_read(&v,&out)==18 && out.bytes[6]==255);
    assert(!vr_command(&v,(uint8_t[]){0x12,0,0x31},3,response));
    assert(vr_read(&v,&out)==6 && out.bytes[0]==0x31);
    assert(!vr_command(&v,(uint8_t[]){0x12,0,0x30},3,response));
    assert(vr_read(&v,&out)==3 && out.bytes[0]==0x30);
    assert(!vr_expire(&v,649) && vr_expire(&v,650));
    assert(!vr_read(&v,&out) && !remote_keys(&out) && !v.leds);
    vr_accept(&v,&i,700);assert(v.mode==0x33 && v.leds==0x10);
    test_qr(0);test_qr(1);
    puts("Local report modes, status, ACK, disconnect and reconnection passed");
}
