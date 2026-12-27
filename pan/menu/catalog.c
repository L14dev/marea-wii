#include "catalog.h"
#include <dirent.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>

// USB Loader GX r1283: cache/cache.hpp, usbloader/disc.h (PowerPC, big endian).
// Read only the ID and display title. Never follow paths stored in the cache.
static int valid_id(const char *s){
    for(int i=0;i<6;i++)if(!(s[i]>='A'&&s[i]<='Z') && !(s[i]>='0'&&s[i]<='9'))return 0;
    return 1;
}
static void add(Catalog *c,int platform,int source,const char *id,const char *title,size_t n){
    if(!valid_id(id))return;
    for(unsigned i=0;i<c->count;i++){
        Entry *e=&c->games[i];
        if(e->platform==platform&&!memcmp(e->id,id,6)){
            e->sources|=source;
            return;
        }
    }
    if(c->count==GX_LIMIT){c->limited=1;return;}
    Entry *e=&c->games[c->count++];
    *e=(Entry){.platform=platform,.sources=source};
    memcpy(e->id,id,6);
    // The framebuffer has an ASCII font. Keep display strings JSON-safe too.
    size_t k=0;
    for(size_t j=0;j<n && title[j] && k<64;j++){
        unsigned char ch=(unsigned char)title[j];
        if(ch<32 || ch>126 || ch=='"' || ch=='\\')ch=' ';
        if(ch!=' ' || (k && e->title[k-1]!=' '))e->title[k++]=(char)ch;
    }
    if(k && e->title[k-1]==' ')e->title[--k]=0;
    if(!k)memcpy(e->title,e->id,7);
}
int catalog_cache(Catalog *c,FILE *file,int platform){
    unsigned char record[558];
    size_t stride=platform==GX_GC?558:364;
    if(fseek(file,0,SEEK_END))return 0;
    long size=ftell(file);
    if(size<4 || (size-4)%stride || fseek(file,0,SEEK_SET))return 0;
    if(fread(record,1,4,file)!=4 || memcmp(record,"\x00\x00\x05\x02",4))return 0;
    size_t count=(size-4)/stride;
    if(count>GX_LIMIT){count=GX_LIMIT;c->limited=1;}
    for(size_t j=0;j<count;j++){
        if(fread(record,1,stride,file)!=stride)return 0;
        add(c,platform,GX_CACHE,(const char*)record,(const char*)record+32,64);
    }
    return 1;
}

static int regular(const char *path){
    struct stat s;
    return !stat(path,&s) && S_ISREG(s.st_mode) && s.st_size!=0;
}
// Common FAT layouts: title [ID6]/ID6.wbfs, ID6.wbfs, title [ID6]/game.iso.
// No reading, mounting or launching disc images. One directory level at most.
static void scan_folder(Catalog *c,const char *dir,int platform,int source){
    DIR *d=opendir(dir);
    if(!d)return;
    struct dirent *e;
    unsigned seen=0;
    while((e=readdir(d))){
        if(++seen>4096){c->limited=1;break;}
        const char *name=e->d_name;
        if(name[0]=='.' || strpbrk(name,"/\\:"))continue;
        size_t n=strlen(name),len=n;
        int flat=platform==GX_WII && n>5 && !strcasecmp(name+n-5,".wbfs");
        if(flat)len-=5;
        const char *id=NULL;
        size_t text=0;
        if(len>=8 && name[len-1]==']' && name[len-8]=='['){id=name+len-7;text=len-8;}
        else if(len==6)id=name;
        if(!id || !valid_id(id))continue;
        char path[384];
        char tail[20]={0};
        if(!flat && platform==GX_WII)snprintf(tail,sizeof tail,"/%.6s.wbfs",id);
        if(platform==GX_GC)strcpy(tail,"/game.iso");
        int k=snprintf(path,sizeof path,"%s/%s%s",dir,name,tail);
        if(k<0 || (size_t)k>=sizeof path || !regular(path))continue;
        add(c,platform,source,id,name,text);
    }
    closedir(d);
}
void catalog_scan(Catalog *c,const char *root,int source){
    char path[256];
    for(int slot=0;slot<2;slot++){
        int n=snprintf(path,sizeof path,"%s/apps/usbloader_gx/cache/%s.cache",root,slot?"GAMECUBE":"WII");
        if(n<0 || (size_t)n>=sizeof path)return;
        FILE *file=fopen(path,"rb");
        if(file){
            if(!catalog_cache(c,file,slot))c->invalid++;
            fclose(file);
        }
    }
    snprintf(path,sizeof path,"%s/wbfs",root);
    scan_folder(c,path,GX_WII,source);
    snprintf(path,sizeof path,"%s/games",root);
    scan_folder(c,path,GX_GC,source);
}
static int compare(const void *a,const void *b){
    const Entry *x=a,*y=b;
    int order=strcasecmp(x->title,y->title);
    if(!order)order=strcmp(x->id,y->id);
    return order?order:(int)x->platform-y->platform;
}
void catalog_sort(Catalog *c){qsort(c->games,c->count,sizeof(Entry),compare);}
