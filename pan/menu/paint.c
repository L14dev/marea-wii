#include "menu.h"
#include <string.h>

// Paired YCbCr pixels in the external Wii framebuffer. Origin in pixels.
typedef struct {uint32_t *fb;int stride;} Canvas;
static const uint32_t sea=0x1e911e74, ink=0x28912872, card=0x39953970,
    white=0xe580e580, mint=0xca8bca28, soft=0xac8bac72, gold=0xc637c697;
static void box(Canvas c,int x,int y,int w,int h,uint32_t color){
    for(int j=0;j<h;j++){
        uint32_t *row=c.fb+(y+j)*c.stride+x/2;
        for(int i=0;i<w/2;i++)row[i]=color;
    }
}
// Five columns, low bit at the top. Only ASCII catalog text reaches the TV.
static const unsigned char letters[][5]={
    {126,9,9,9,126},{127,73,73,73,54},{62,65,65,65,34},{127,65,65,34,28},
    {127,73,73,73,65},{127,9,9,9,1},{62,65,73,73,122},{127,8,8,8,127},
    {65,65,127,65,65},{32,64,65,63,1},{127,8,20,34,65},{127,64,64,64,64},
    {127,2,12,2,127},{127,4,8,16,127},{62,65,65,65,62},{127,9,9,9,6},
    {62,65,81,33,94},{127,9,25,41,70},{38,73,73,73,50},{1,1,127,1,1},
    {63,64,64,64,63},{31,32,64,32,31},{127,32,24,32,127},{99,20,8,20,99},
    {3,4,120,4,3},{97,81,73,69,67},
    {62,81,73,69,62},{0,66,127,64,0},{98,81,73,73,70},{34,65,73,73,54},
    {24,20,18,127,16},{39,69,69,69,57},{62,73,73,73,50},{1,113,9,5,3},
    {54,73,73,73,54},{38,73,73,73,62},{0,0,0,0,0},{64,32,16,8,4},
    {8,8,8,8,8},{8,8,62,8,8},{0,96,96,0,0},{0,54,54,0,0},{99,19,8,100,99},
    {2,1,89,9,6},{32,84,84,84,120},{0,3,0,0,0},{54,73,86,32,80}
};
static void text(Canvas c,int x,int y,int limit,const char *s,uint32_t color){
    for(int k=0;k<limit && s[k];k++){
        int ch=s[k];
        if(ch>='a' && ch<='z')ch-=32;
        const char *punct=" /-+.:%?@'&";
        const char *p=strchr(punct,ch);
        int idx=ch>='A'&&ch<='Z'?ch-'A':ch>='0'&&ch<='9'?26+ch-'0':p?36+(int)(p-punct):43;
        for(int i=0;i<5;i++)for(int j=0;j<7;j++)if(letters[idx][i]&(1u<<j))
            box(c,x+k*12+i*2,y+j*2,2,2,color);
    }
}
void menu_paint(uint32_t *fb,int w,int h,const MenuPage *p){
    if(w<480 || h<400 || w%2)return;
    Canvas c={fb,w/2};
    int left=30,area=w-2*left,top=82,bottom=h-82;
    char status[40];
    box(c,0,0,w,h,sea);
    text(c,left,30,28,p->view==CHANNELS?"MAREA  /  CANALES":"MAREA  /  CATALOGO GX",mint);
    snprintf(status,sizeof status,"%u / %u",p->shown?p->first+p->selected+1:0,p->total);
    text(c,w-170,30,11,status,white);
    text(c,left,54,34,p->view==CHANNELS?"MENU DE MAREA":"USB LOADER GX  /  SOLO LECTURA",soft);
    const Label *current=&p->labels[p->selected];
    if(p->state>=CONFIRM || p->view==DETAILS || !p->shown){
        box(c,left,top,area,bottom-top,card);
        int max=(area-36)/12;
        text(c,left+18,top+24,max,p->shown?current->name:"SIN JUEGOS EN EL CATALOGO",white);
        if((int)strlen(current->name)>max)text(c,left+18,top+46,max,current->name+max,white);
        text(c,left+18,top+72,max,p->shown?current->info:"REVISA LA CACHE GX O SD / USB",mint);
        if(p->state>=CONFIRM){
            text(c,left+18,top+110,max,"SE CORTARA EL CONTROL DEL MOVIL",gold);
            text(c,left+18,top+138,max,"NECESITARAS OTRO MANDO",white);
            box(c,left+18,bottom-30,area-36,10,ink);
            box(c,left+18,bottom-30,(area-36)*(int)p->progress/100,10,mint);
        }else text(c,left+18,top+112,max,p->invalid?"CACHE NO COMPATIBLE":"MAREA NO INICIA JUEGOS",gold);
    }else{
        int cols=p->view==CHANNELS?3:1,rows=cols==3?3:ROWS;
        int cw=area/cols,ch=(bottom-top)/rows;
        for(unsigned j=0;j<p->shown;j++){
            const Label *l=&p->labels[j];
            int x=left+(j%cols)*cw,y=top+(j/cols)*ch,active=j==p->selected;
            box(c,x,y,cw-6,ch-6,active?mint:card);
            int mid=y+(ch-6)/2;
            if(cols==3){
                text(c,x+10,mid-18,(cw-20)/12,l->name,active?sea:white);
                text(c,x+10,mid+6,(cw-20)/12,l->info,active?ink:soft);
            }else{
                text(c,x+12,mid-7,(cw-128)/12,l->name,active?sea:white);
                text(c,x+cw-106,mid-7,6,catalog.games[p->first+j].id,active?ink:soft);
            }
        }
    }
    const char *hint=p->state==LEAVING?"CERRANDO PAN...":p->state>=CONFIRM?"MANTEN + 1.5 S     B CANCELAR":
        p->view==CHANNELS?"A ELEGIR    -/+ PAGINA    HOME INICIO":p->view==DETAILS?"B VOLVER     HOME CANALES":"A FICHA    -/+ PAGINA    B VOLVER";
    text(c,left,h-64,area/12,hint,white);
    text(c,left,h-38,area/12,p->limited?"LISTA PARCIAL / LIMITE ALCANZADO":"WPAD LOCAL  /  RESET PARA SALIR",soft);
}
