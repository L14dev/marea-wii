#include "menu.h"
#include <string.h>

Catalog catalog;
Menu menu;

void menu_reset(void){
    if(nav.state==LEAVING)return;
    nav_cancel(&nav);
    nav.previous=0;
    menu=(Menu){0};
}
static void grid_move(unsigned key){
    unsigned total=nav.count+2, at=menu.tile;
    if(key==NAV_RIGHT)at=(at+1)%total;
    if(key==NAV_LEFT)at=at?at-1:total-1;
    if(key==NAV_UP && at>=3)at-=3;
    if(key==NAV_DOWN && at+3<total)at+=3;
    if(key==NAV_PLUS)at=(at/TILES+1)*TILES;
    if(key==NAV_MINUS)at=(at/TILES?at/TILES-1:(total-1)/TILES)*TILES;
    menu.tile=at<total?at:0;
}
static void point(int x,int y){
    if(x<0 || x>1000 || y<0 || y>1000)return;
    if(menu.view==CHANNELS){
        unsigned slot=menu.tile/TILES*TILES+(y*3/1001)*3+x*3/1001;
        if(slot<nav.count+2)menu.tile=slot;
    }else if(menu.view==LIBRARY){
        unsigned row=y*ROWS/1001;
        if(menu.cursor.first+row<catalog.count)menu.cursor.row=row;
    }
}
void menu_input(unsigned held,int x,int y,uint32_t now){
    if(nav.state==LEAVING)return;
    if(now-nav.last>750)menu_reset();
    if(!menu.armed){
        // Require a neutral report at startup and after loss of contact.
        nav.last=now;
        if(!held){menu.armed=1;nav.state=BROWSE;}
        return;
    }
    if(nav.state==CONFIRM || nav.state==HOLD){
        nav_input(&nav,held,now);
        if(nav.state==PLAY){
            nav.state=BROWSE;
            if(held&NAV_HOME)menu.tile=0;
        }
        return;
    }
    unsigned key=held&~nav.previous;
    nav.previous=held;nav.last=now;
    if(held==POINT){point(x,y);return;}
    if(!key || held!=key)return;
    if(key==NAV_HOME){menu.view=CHANNELS;menu.tile=0;return;}
    if(key==NAV_B){
        if(menu.view==DETAILS)menu.view=LIBRARY;
        else menu.view=CHANNELS;
        return;
    }
    if(menu.view==DETAILS)return;
    if(menu.view==LIBRARY){
        if(key==NAV_A && catalog.count)menu.view=DETAILS;
        else gx_scroll(&menu.cursor,catalog.count,ROWS,key);
        return;
    }
    if(key!=NAV_A){grid_move(key);return;}
    if(!menu.tile){menu.view=LIBRARY;return;}
    // Channel index 0 is the Wii menu. Library entries never enter nav.index.
    nav.index=menu.tile-1;
    nav.progress=0;nav.state=CONFIRM;
}
static void channel(Label *l,unsigned tile){
    if(tile==0){
        strcpy(l->name,"Catalogo GX");
        snprintf(l->info,sizeof l->info,"%u juegos",catalog.count);
        return;
    }
    if(tile==1){strcpy(l->name,"Menu Wii");strcpy(l->info,"Salir de Marea");return;}
    uint64_t id=launcher_at(tile-1);
    uint32_t code=(uint32_t)id;
    snprintf(l->info,sizeof l->info,"%c%c%c%c",code>>24,(code>>16)&255,(code>>8)&255,code&255);
    const char *name=NULL;
    if(!strcmp(l->info,"LULZ") || !strcmp(l->info,"JODI") || !strcmp(l->info,"HAXX"))name="Homebrew";
    if(!strcmp(l->info,"HACA"))name="Mii";
    if(!strcmp(l->info,"HAAA") || !strcmp(l->info,"HAYA"))name="Fotos";
    if(!strncmp(l->info,"HAF",3))name="Tiempo";
    if(!strncmp(l->info,"HAG",3))name="Noticias";
    if(!strncmp(l->info,"HAB",3))name="Tienda Wii";
    if(name)strcpy(l->name,name);
    else snprintf(l->name,sizeof l->name,"Canal %.4s",l->info);
}
void menu_page(MenuPage *p){
    *p=(MenuPage){.view=menu.view,.state=nav.state,.progress=nav.progress,
        .invalid=catalog.invalid,.limited=catalog.limited};
    if(menu.view==CHANNELS){
        p->total=nav.count+2;
        p->first=menu.tile/TILES*TILES;
        p->selected=menu.tile-p->first;
        for(;p->shown<TILES && p->first+p->shown<p->total;p->shown++)
            channel(&p->labels[p->shown],p->first+p->shown);
    }else{
        p->total=catalog.count;p->first=menu.cursor.first;p->selected=menu.cursor.row;
        for(;p->shown<ROWS && p->first+p->shown<p->total;p->shown++){
            const Entry *e=&catalog.games[p->first+p->shown];
            Label *l=&p->labels[p->shown];
            strcpy(l->name,e->title);
            snprintf(l->info,sizeof l->info,"%s / %s / %s",e->platform?"GC":"Wii",e->id,
                (e->sources&GX_USB)?"USB":(e->sources&GX_SD)?"SD":"Cache GX");
        }
    }
}
int menu_json(char *out,size_t space,const MenuPage *p){
    int n=snprintf(out,space,"{\"view\":%u,\"state\":%u,\"first\":%u,\"at\":%u,\"total\":%u,\"pct\":%u,\"invalid\":%u,\"limited\":%u,\"rows\":[",
        p->view,p->state,p->first,p->selected,p->total,p->progress,p->invalid,p->limited);
    if(n<0 || (size_t)n>=space)return 0;
    for(unsigned j=0;j<p->shown;j++){
        const Label *l=&p->labels[j];
        if(strpbrk(l->name,"\"\\\r\n") || strpbrk(l->info,"\"\\\r\n"))return 0;
        int k=snprintf(out+n,space-n,"%s[\"%s\",\"%s\"]",j?",":"",l->name,l->info);
        if(k<0 || (size_t)k>=space-n)return 0;
        n+=k;
    }
    if(space-n<3)return 0;
    memcpy(out+n,"]}",3);
    return n+2;
}
