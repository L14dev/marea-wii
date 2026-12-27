#ifndef MAREA_MENU_H
#define MAREA_MENU_H
#include "catalog.h"
#include "gx_scroll.h"
enum { CHANNELS, LIBRARY, DETAILS };
enum { TILES=9, ROWS=6, POINT=2 };
typedef struct {
    unsigned view,tile,armed;
    ListCursor cursor;
} Menu;
typedef struct {char name[65],info[32];} Label;
typedef struct {
    unsigned view,state,first,selected,total,progress,shown,invalid,limited;
    Label labels[TILES];
} MenuPage;
extern Catalog catalog;
extern Menu menu;
void menu_reset(void);
void menu_input(unsigned held,int x,int y,uint32_t now);
void menu_page(MenuPage *page);
int menu_json(char *out,size_t space,const MenuPage *page);
void menu_paint(uint32_t *fb,int width,int height,const MenuPage *page);
#endif
