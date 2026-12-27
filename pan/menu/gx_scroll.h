/***************************************************************************
 * Copyright (C) 2011
 * by Dimok
 *
 * This software is provided 'as-is', without any express or implied
 * warranty. In no event will the authors be held liable for any
 * damages arising from the use of this software.
 *
 * Permission is granted to anyone to use this software for any
 * purpose, including commercial applications, and to alter it and
 * redistribute it freely, subject to the following restrictions:
 *
 * 1. The origin of this software must not be misrepresented; you
 * must not claim that you wrote the original software. If you use
 * this software in a product, an acknowledgment in the product
 * documentation would be appreciated but is not required.
 *
 * 2. Altered source versions must be plainly marked as such, and
 * must not be misrepresented as being the original software.
 *
 * 3. This notice may not be removed or altered from any source
 * distribution.
 ***************************************************************************/
// Altered for Marea: C port of the LISTMODE branches from USB Loader GX
// r1283 source/GUI/gui_scrollbar.cpp (ScrollOneUp/Down, CheckDPadControls).
// Uses WPAD edges and an explicit cursor; omits GUI callbacks and animation.
#ifndef MAREA_GX_SCROLL_H
#define MAREA_GX_SCROLL_H
#include "../launcher.h"
typedef struct {unsigned first,row;} ListCursor;
static inline void gx_scroll(ListCursor *p,unsigned total,unsigned rows,unsigned key){
    if(!total || !rows)return;
    if(key==NAV_UP){
        if(p->row)p->row--;
        else if(p->first)p->first--;
    }else if(key==NAV_DOWN && p->first+p->row+1<total){
        if(p->row==rows-1)p->first++;
        else p->row++;
    }else if(key==NAV_LEFT || key==NAV_MINUS){
        if(p->first<rows)*p=(ListCursor){0};
        else p->first-=rows;
    }else if(key==NAV_RIGHT || key==NAV_PLUS){
        p->first+=rows;
        if(p->first+rows>=total){
            p->first=total>rows?total-rows:0;
            p->row=total-p->first-1;
        }
    }
}
#endif
