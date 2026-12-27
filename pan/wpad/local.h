#ifndef MAREA_WPAD_LOCAL_H
#define MAREA_WPAD_LOCAL_H
#include "../input.h"

// No libogc Bluetooth types cross into the BTstack translation unit.
typedef struct {
    unsigned held,down,up;
    int u,v,filtered_x,filtered_y,valid;
} LocalReading;

int local_start(void);
int local_submit(const MareaInput *input,uint32_t now,LocalReading *out);
int local_alive(uint32_t now);
void local_close(void);
#endif
