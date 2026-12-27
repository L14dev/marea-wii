#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include "../pan/menu/menu.h"
#include "../pan/input.h"

Navigator nav;
uint64_t launcher_at(unsigned i){
    assert(i<=nav.count);
    return i?0x0001000148414341ULL:0x100000002ULL;
}
static uint32_t now;
static void send_key(unsigned k){menu_input(k,500,500,++now);}
static void tap(unsigned k){send_key(k);send_key(0);}
static MenuPage page;
static void paint(void){
    menu_page(&page);
    char json[1200];
    assert(!menu_json(json,10,&page));
    assert(menu_json(json,sizeof json,&page)>0);
    assert(!strstr(json,"\\") && !strstr(json,"\n"));
    for(int w=480;w<=640;w+=160){
        int h=w==480?400:480;
        size_t n=(size_t)w*h/2;
        uint32_t *fb=calloc(n+2,sizeof *fb);
        assert(fb);
        menu_paint(fb+1,w,h,&page);
        assert(!fb[0] && !fb[n+1] && fb[1] && fb[n]);
        if(getenv("MAREA_PREVIEW") && w==640){
            char name[50];snprintf(name,sizeof name,"dist/menu-%u-%u.pgm",page.view,page.state);
            FILE *f=fopen(name,"wb");assert(f);
            fprintf(f,"P5\n%d %d\n255\n",w,h);
            for(size_t i=1;i<=n;i++){fputc(fb[i]>>24,f);fputc((fb[i]>>8)&255,f);}
            fclose(f);
        }
        free(fb);
    }
}
static void fixtures(void){
    unsigned char blob[4+2*364]={0,0,5,2};
    memcpy(blob+4,"TST001",6);
    memcpy(blob+36,"Alpha\n\"\\ Test",14);
    memcpy(blob+4+364,"INVAL!",6);
    FILE *f=tmpfile();assert(f);
    assert(fwrite(blob,1,sizeof blob-1,f)==sizeof blob-1);
    assert(!catalog_cache(&catalog,f,GX_WII) && !catalog.count);
    fseek(f,0,SEEK_END);fputc(0,f);
    assert(catalog_cache(&catalog,f,GX_WII) && catalog.count==1);
    assert(!strcmp(catalog.games[0].title,"Alpha Test"));
    assert(catalog_cache(&catalog,f,GX_WII) && catalog.count==1);
    rewind(f);fputc(1,f);
    assert(!catalog_cache(&catalog,f,GX_WII));fclose(f);
    f=tmpfile();assert(f);
    assert(fwrite(blob,1,562,f)==562);
    assert(catalog_cache(&catalog,f,GX_GC) && catalog.count==2);
    fclose(f);
    for(int i=2;i<19;i++){
        Entry *e=&catalog.games[catalog.count++];
        *e=(Entry){"TST002","",GX_WII,GX_USB};
        memset(e->title,'A'+i,64);
    }
    catalog_sort(&catalog);
}
static void browse(void){
    nav.count=18;
    send_key(NAV_A);assert(!menu.armed);
    send_key(0);assert(menu.armed && nav.state==BROWSE);
    paint();assert(page.total==20 && page.shown==9);
    tap(NAV_A);paint();assert(menu.view==LIBRARY && !page.shown);
    tap(NAV_A);assert(menu.view==LIBRARY);tap(NAV_B);
    fixtures();
    tap(NAV_A);paint();assert(page.shown==6 && !page.first);
    send_key(NAV_DOWN);send_key(NAV_DOWN);assert(menu.cursor.row==1);
    send_key(0);tap(NAV_RIGHT);assert(menu.cursor.first==6 && menu.cursor.row==1);
    menu_input(POINT,500,999,++now);send_key(0);assert(menu.cursor.row==5);
    tap(NAV_PLUS);tap(NAV_PLUS);assert(menu.cursor.first==13 && menu.cursor.row==5);
    tap(NAV_DOWN);tap(NAV_A);paint();assert(menu.view==DETAILS && page.selected==5);
    for(int i=0;i<20;i++){now+=100;send_key(NAV_PLUS);}
    assert(nav.state==BROWSE);tap(NAV_B);assert(menu.view==LIBRARY);
    tap(NAV_HOME);tap(NAV_MINUS);assert(menu.tile==18);
    menu_input(POINT,999,999,++now);send_key(0);assert(menu.tile==18);
    tap(NAV_PLUS);assert(!menu.tile);
    menu_input(POINT,999,1,++now);send_key(0);tap(NAV_A);
    assert(nav.index==1 && nav.state==CONFIRM);paint();
    send_key(NAV_PLUS);now+=301;send_key(NAV_PLUS);assert(nav.state==CONFIRM && !nav.progress);
    tap(NAV_B);assert(nav.state==BROWSE && !nav.index);
    tap(NAV_A);send_key(NAV_PLUS);now+=751;send_key(NAV_PLUS);
    assert(!menu.armed && nav.state==PLAY);send_key(NAV_A);assert(!menu.armed);
    send_key(0);tap(NAV_RIGHT);tap(NAV_A);assert(nav.state==CONFIRM && nav.index==0);
    send_key(NAV_PLUS);for(int i=0;i<15;i++){now+=99;send_key(NAV_PLUS);}
    assert(nav.state==LEAVING && nav.progress==100);
}
static void scroll_boundaries(void){
    const unsigned keys[]={NAV_UP,NAV_DOWN,NAV_RIGHT,NAV_LEFT,NAV_MINUS,NAV_PLUS};
    for(unsigned total=1;total<=40;total++){
        unsigned last=total<ROWS?0:total-ROWS;
        for(unsigned first=0;first<=last;first++)for(unsigned row=0;row<ROWS && first+row<total;row++){
            for(unsigned k=0;k<sizeof keys/sizeof keys[0];k++){
                ListCursor s={first,row};
                gx_scroll(&s,total,ROWS,keys[k]);
                assert(s.first<=last && s.row<ROWS && s.first+s.row<total);
            }
        }
    }
}
// The browser fixture connects the real menu state machine and JSON encoder
// to a synthetic controller. PowerPC tests cover the WPAD path separately.
static void browser(void){
    fixtures();nav.count=15;
    char line[160],json[1200];
    while(fgets(line,sizeof line,stdin)){
        line[strcspn(line,"\r\n")]=0;
        MareaInput sample;
        assert(parse_input(&sample,line));
        RemoteReport report;
        input_report(&report,&sample);
        now+=100;
        menu_input(remote_keys(&report),sample.u,sample.v,now);
        menu_page(&page);
        assert(menu_json(json,sizeof json,&page)>0);
        puts(json);fflush(stdout);
    }
}
int main(int argc,char **argv){
    if(argc==2 && !strcmp(argv[1],"--browser")){browser();return 0;}
    if(argc==2){
        catalog_scan(&catalog,argv[1],GX_SD);catalog_sort(&catalog);
        assert(catalog.count==4 && catalog.invalid==1);
        assert(!strcmp(catalog.games[0].title,"A folder"));
        assert(!strcmp(catalog.games[1].title,"Beta"));
        assert(catalog.games[1].sources==(GX_SD|GX_CACHE));
        assert(!strcmp(catalog.games[2].title,"GC example"));
        assert(!strcmp(catalog.games[3].title,"TST003"));
    }else {scroll_boundaries();browse();}
    puts("Catalog, menu and framebuffer OK");
}
