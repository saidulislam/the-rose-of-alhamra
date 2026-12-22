#include <stdio.h>
#include <stdlib.h>
#include <SDL.h>
extern void *eglGetDisplay(void*);
extern unsigned eglInitialize(void*,int*,int*);
extern unsigned eglChooseConfig(void*,const int*,void**,int,int*);
extern void *eglCreatePbufferSurface(void*,void*,const int*);
extern void *eglCreateContext(void*,void*,void*,const int*);
extern unsigned eglMakeCurrent(void*,void*,void*,void*);
extern unsigned eglGetError(void);
#include <fcntl.h>
extern void*gbm_create_device(int);
static void desktop(){
 int fd=open("/dev/dri/card0",O_RDWR|O_CLOEXEC); if(fd<0)exit(5);
 void*gbm=gbm_create_device(fd);if(!gbm)exit(6);
 void *d=eglGetDisplay(gbm),*cfg=0;int count;
 if(!eglInitialize(d,0,0)){printf("init error %x\n",eglGetError());exit(1);}
 const int config[]={0x3033,1,0x3040,4,0x3024,8,0x3023,8,0x3022,8,0x3025,24,0x3038};
 if(!eglChooseConfig(d,config,&cfg,1,&count)||!count){printf("no pbuffer %x\n",eglGetError());exit(7);}
 void *surf=eglCreatePbufferSurface(d,cfg,(int[]){0x3057,1280,0x3056,720,0x3038});
 if(!surf){printf("surface %x\n",eglGetError());exit(8);}
 void *ctx=eglCreateContext(d,cfg,0,(int[]){0x3098,2,0x3038});
 if(!eglMakeCurrent(d,surf,surf,ctx)){printf("bind error %x\n",eglGetError());exit(1);}
}
#define SDL_GL_SwapWindow(w) glFlush()
