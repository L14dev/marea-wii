#ifndef MAREA_INPUT_H
#define MAREA_INPUT_H
#include <stdio.h>
#include "remote_report.h"

typedef struct {
    int mask,u,v,lx,ly,rx,ry,mode;
    int gyro[3],acc[3],rotation,gravity;
} MareaInput;

// Accept legacy 5/8 fields or an entire sample. Never apply a truncated suffix.
static inline int parse_input(MareaInput *out,const char *path){
    MareaInput i={0};
    int n=0;
    if(sscanf(path,"/k/%5d/%4d/%4d/%4d/%4d%n",&i.mask,&i.u,&i.v,&i.lx,&i.ly,&n)!=5)return 0;
    path+=n;
    if(*path){
        if(sscanf(path,"/%4d/%4d/%1d%n",&i.rx,&i.ry,&i.mode,&n)!=3)return 0;
        path+=n;
        if(i.mode<0||i.mode>2||(!i.mode&&!*path))return 0;
    }
    if(i.mask<0||i.mask>(i.mode==2?32767:16383)||i.u<0||i.u>1000||i.v<0||i.v>1000||
       i.lx < -100||i.lx>100||i.ly < -100||i.ly>100||i.rx < -100||i.rx>100||i.ry < -100||i.ry>100)return 0;
    if(*path){
        if(sscanf(path,"/%5d/%5d/%5d/%4d/%4d/%4d%n",i.gyro,i.gyro+1,i.gyro+2,i.acc,i.acc+1,i.acc+2,&n)!=6||path[n])return 0;
        i.rotation=1;
        i.gravity=!(i.acc[0]==999&&i.acc[1]==999&&i.acc[2]==999);
        for(int j=0;j<3;j++){
            if(i.gyro[j]<-2000||i.gyro[j]>2000)return 0;
            if(i.gravity&&(i.acc[j]<-400||i.acc[j]>400))return 0;
        }
    }
    *out=i;
    return 1;
}

static inline void input_report(RemoteReport *r,const MareaInput *i){
    // X/Y on the Classic profile are not buttons 1/2 on the remote.
    remote_report(r,i->mode==2?i->mask&511:i->mask,i->u,i->v,1);
    if(i->gravity)for(int j=0;j<3;j++)r->bytes[3+j]=(uint8_t)(128+i->acc[j]*26/100);
}

// Six local MotionPlus bytes. Approximate scales; no extension handshake.
static inline void motion_plus(uint8_t out[6],const MareaInput *i){
    int slow[3];
    for(int j=0;j<3;j++){
        int rate=i->gyro[2-j]; // pitch, roll, yaw -> yaw, roll, pitch
        slow[j]=rate>=-440 && rate<=440;
        unsigned value=8192+rate*(slow[j]?13768:3029)/1000;
        out[j]=(uint8_t)value;
        out[j+3]=(uint8_t)((value>>8)<<2);
    }
    out[3]|=(slow[0]<<1)|slow[2];
    out[4]|=slow[1]<<1;
    out[5]|=2;
}
#endif
