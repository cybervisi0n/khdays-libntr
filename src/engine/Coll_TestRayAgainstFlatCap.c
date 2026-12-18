/* Downward ray intersection with the flat upper cylinder cap.
 * The hardware divider is drained on every path after the asynchronous start. */

#include "nitro/types.h"
#include "game/collision_object.h"
#include "nitro/fx/fx.h"
#include "nitro/fx/fx_cp.h"
#include "game/engine.h"

#define MUL(a,b) ((s32)(((s64)(a)*(b)+0x800)>>12))
static inline void WaitDivider(void) { while(*(volatile u16*)0x04000280&0x8000) {} }
static inline void StartDivide(s32 numerator,s32 denominator) {
 *(u64*)0x04000290=(u64)(u32)numerator<<32;
 *(u64*)0x04000298=(u32)denominator;
}
s32 Coll_TestRayAgainstFlatCap(CollisionObject *object,CollCastState *query)
{
 VecFx32 hitPoint;
 s32 startY,endY,top,distance,denominator,fraction,dx,dz,radius;
 startY=query->modelStart10.y;
 endY=query->modelEnd54.y;
 top=object->position2c.y+object->height3c;
 if(startY<=endY) return -4096;
 distance=startY-top;
 if(distance < -128) return -4096;
 if(endY-top > 128) return -4096;
 denominator=startY-endY;
 StartDivide(distance,denominator);
 if(distance>=(s32)(((s64)query->nearestHit78*denominator)>>27)) { WaitDivider(); return -4096; }
 if(distance<0) {
  hitPoint=query->modelStart10;
  fraction=0;
  WaitDivider();
 } else if(distance>=denominator) {
  hitPoint=query->modelEnd54;
  fraction=1<<27;
  WaitDivider();
 } else {
  fraction=(s32)(FX_GetDivResultFx64c()>>5);
  Vec3ScaleAddQ27(fraction,&query->direction1c,&query->modelStart10,&hitPoint);
 }
 dz=hitPoint.z-object->position2c.z;
 dx=hitPoint.x-object->position2c.x;
 radius=object->radius38;
 if(MUL(dx,dx)+MUL(dz,dz)>MUL(radius,radius)) return -4096;
 query->nearestHit78=fraction;
 return fraction;
}
