#include <gccore.h>
#include <fat.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <mbedtls/sha256.h>
#include "target.h"

extern const u8 transfer_start[], transfer_end[];
static const char path[]="sd:/apps/marea-pan-stable/boot.dol";

static int fail(const char *why){
    VIDEO_Init();
    GXRModeObj *mode=VIDEO_GetPreferredMode(NULL);
    void *fb=MEM_K0_TO_K1(SYS_AllocateFramebuffer(mode));
    console_init(fb,20,20,mode->fbWidth,mode->xfbHeight,mode->fbWidth*VI_DISPLAY_PIX_SZ);
    VIDEO_Configure(mode);VIDEO_SetNextFramebuffer(fb);
    VIDEO_SetBlack(FALSE);VIDEO_Flush();VIDEO_WaitVSync();
    printf("\x1b[2J\x1b[3;3HMarea / Acceso SD\n\n  %s\n  %s\n  Vuelve a extraer el ZIP de la 1.0 estable.\n",why,path);
    fflush(stdout);sleep(5);return 1;
}

int main(void){
    if(!fatInitDefault())return fail("No se pudo montar la SD.");
    FILE *f=fopen(path,"rb");
    if(!f)return fail("No se encontro Marea.");
    // Keep the entire transfer in MEM2, outside the validated MEM1 destination.
    u32 lo=((u32)SYS_GetArena2Lo()+31u)&~31u;
    u32 hi=(u32)SYS_GetArena2Hi();
    u32 span=(target_size+31u)&~31u;
    u32 stub=(u32)(transfer_end-transfer_start);
    if(hi<=lo || hi-lo<span+1024 || stub>1024 || lo<0x90000000 || hi>0x94000000){
        fclose(f);return fail("No hay memoria disponible.");
    }
    SYS_SetArena2Lo((void*)(lo+span+1024));
    u8 *image=(u8*)lo,*entry=image+span;
    int ok=fread(image,1,target_size,f)==target_size && fgetc(f)==EOF && !ferror(f);
    fclose(f);
    u8 hash[32];
    if(!ok || mbedtls_sha256(image,target_size,hash,0)!=0 || memcmp(hash,target_sha256,32))
        return fail("El DOL no coincide con esta version.");
    fatUnmount("sd:");
    memcpy(entry,transfer_start,stub);
    DCFlushRange(image,span+1024);
    ICInvalidateRange(entry,1024);
    SYS_ResetSystem(SYS_SHUTDOWN,0,0);
    IRQ_Disable();
    ((void (*)(const u8*))entry)(image);
    __builtin_unreachable();
}
