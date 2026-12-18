/* Downward ray intersection with the upper spherical object cap.
 * The hardware divider is drained on every path after the asynchronous start. */

#include "nitro/types.h"
#include "game/collision_object.h"
#include "nitro/fx/fx.h"
#include "nitro/fx/fx_vec.h"
#include "nitro/fx/fx_cp.h"


#define MUL(a,b) ((s32)(((s64)(a)*(b)+0x800)>>12))
static inline void WaitDivider(void) { while(*(volatile u16*)0x04000280&0x8000) {} }
static inline void StartDivide(s32 numerator,s32 denominator) {
 *(u64*)0x04000290=(u64)(u32)numerator<<32;
 *(u64*)0x04000298=(u32)denominator;
}
s32 Coll_TestRayAgainstRoundedCap(CollisionObject *object,CollCastState *query)
{
 VecFx32 relativeStart;
 s32 startY,endY,top,dot,radius,discriminant,distance,length,fraction;
 startY=query->modelStart10.y;
 endY=query->modelEnd54.y;
 top=object->position2c.y+object->height3c;
 if(startY<=endY) return -4096;
 if(startY-top < -128 || endY-(top+object->radius38)>128) return -4096;
 VEC_Subtract(&query->modelStart10,&object->position2c,&relativeStart);
 relativeStart.y-=object->height3c;
 dot=VEC_DotProduct(&query->unitDirection44,&relativeStart);
 radius=object->radius38;
 discriminant=MUL(radius,radius)+(MUL(dot,dot)-VEC_DotProduct(&relativeStart,&relativeStart));
 if(discriminant<0) return -4096;
 if(dot>=0) distance=FX_Sqrt(discriminant)-dot;
 else distance=-FX_Sqrt(discriminant)-dot;
 length=query->directionLength50;
 StartDivide(distance,length);
 if(distance>=(s32)(((s64)query->nearestHit78*length)>>27)) { WaitDivider(); return -4096; }
 if(distance<0) {
  relativeStart.y=query->modelStart10.y;
  fraction=0;
  WaitDivider();
 } else if(distance>=query->directionLength50) {
  relativeStart.y=query->modelEnd54.y;
  fraction=1<<27;
  WaitDivider();
 } else {
  relativeStart.y=query->modelStart10.y+MUL(distance,query->unitDirection44.y);
  fraction=(s32)(FX_GetDivResultFx64c()>>5);
 }
 if(relativeStart.y<=object->position2c.y+object->height3c) return -4096;
 query->nearestHit78=fraction;
 return fraction;
}
