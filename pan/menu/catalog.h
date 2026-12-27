#ifndef MAREA_CATALOG_H
#define MAREA_CATALOG_H
#include <stdio.h>
#include <stdint.h>

enum { GX_LIMIT=2048, GX_WII=0, GX_GC=1, GX_CACHE=1, GX_SD=2, GX_USB=4 };
typedef struct {
    char id[7], title[65];
    unsigned char platform, sources;
} Entry;
typedef struct {
    Entry games[GX_LIMIT];
    unsigned count, invalid, limited;
} Catalog;

int catalog_cache(Catalog *c,FILE *file,int platform);
void catalog_scan(Catalog *c,const char *root,int source);
void catalog_sort(Catalog *c);
#endif
