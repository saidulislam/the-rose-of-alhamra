// Both performers share the same interpolation phase. The curves are
// displacements about the authored approach, in metres and radians.
#include "exchange3d.h"
typedef struct {float forward,across,sink,lean,turn,lift,reach,sweep,stride,width,roll;} Shift3;
static Shift3 pairedTake(int chapter,int rival,float phase){
 if(chapter<0||chapter>6||phase<=0||phase>=1)return (Shift3){0};
 float x=phase*20;
 int k=min(19,(int)x);
 const Motion3 *a=&exchanges[chapter][k][rival],*b=&exchanges[chapter][k+1][rival];
 #define CHANNEL(q) (.0001f*(a->q+(b->q-a->q)*(x-k)))
 return (Shift3){CHANNEL(forward),CHANNEL(across),CHANNEL(sink),CHANNEL(lean),CHANNEL(turn),
   CHANNEL(lift),CHANNEL(reach),CHANNEL(sweep),CHANNEL(stride),CHANNEL(width),CHANNEL(roll)};
 #undef CHANNEL
}

// Paired upper-body motion, recorded during a separate sword exchange.
// Nearest neighbors beyond the endpoints extend zero slope at handoff.
#include "release3d.h"
static Shift3 partingTake(int chapter,int rival,float phase){
 if(chapter<0||chapter>6||phase<=0||phase>=1)return (Shift3){0};
 float x=phase*20;
 int k=min(19,(int)x);
 float u=x-k,u2=u*u,u3=u2*u;
 const RecoveryKey (*row)[2]=recovery[chapter];
 RecoveryKey l=row[max(0,k-1)][rival],a=row[k][rival],b=row[k+1][rival],r=row[min(20,k+2)][rival];
 float w0=.5f*(-u+2*u2-u3),w1=1-2.5f*u2+1.5f*u3;
 float w2=.5f*(u+4*u2-3*u3),w3=.5f*(u3-u2);
 #define R3(q) (.0001f*(l.q*w0+a.q*w1+b.q*w2+r.q*w3))
 return (Shift3){.lean=R3(lean),.turn=R3(turn),.lift=R3(lift),.reach=R3(reach),.sweep=R3(sweep),.roll=R3(roll)};
 #undef R3
}
