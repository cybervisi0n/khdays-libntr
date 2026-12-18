/* Sphere sweep against the shared cylindrical object bounds.
 * Keep per-product Q12 rounding and separate wide-offset lifetimes.
 * Common-expression folding otherwise promotes direction squares to wide multiplies. */
#pragma opt_common_subs off

#include "nitro/types.h"
#include "game/collision_object.h"
#include "nitro/fx/fx.h"
#include "nitro/fx/fx_cp.h"

#define MUL(a,b) ((s32)(((s64)(a)*(b)+0x800)>>12))
s32 Coll_TestSphereAgainstCylinder(CollisionObject *object,CollCastState *query)
{
 s32 startY,bottom,endY,height,top,dirX,dirZ,fraction;
 bottom=object->position2c.y;
 startY=query->modelStart10.y;
 endY=query->modelEnd54.y;
 if(bottom>startY && bottom>endY) return -4096;
 height=object->height3c;
 top=bottom+height;
 if(top<startY && top<endY) return -4096;
 dirZ=query->direction1c.z;
 dirX=query->direction1c.x;
 if(dirX|dirZ) {
  s64 dx,dz;
  s32 dot,distance2,radius,radius2,speed2,discriminant,numerator,hitY;
  dx=query->modelStart10.x-object->position2c.x;
  dz=query->modelStart10.z-object->position2c.z;
  dot=MUL((s32)dx,dirX)+MUL((s32)dz,dirZ);
  fraction=0;
  if(dot>=-4) return -4096;
  distance2=MUL(dx,dx)+MUL(dz,dz);
  radius=object->radius38+query->radius74;
  radius2=MUL(radius,radius);
  if(distance2>radius2) {
   speed2=MUL(dirX,dirX)+MUL(dirZ,dirZ);
   discriminant=MUL(dot,dot)-MUL(speed2,distance2-radius2);
   if(discriminant<0) return -4096;
   numerator=-(dot+FX_Sqrt(discriminant));
   if(numerator<0) return -4096;
   if(numerator>speed2) return -4096;
   fraction=(s32)(FX_DivFx64c(numerator,speed2)>>5);
  }
  if(fraction>=query->nearestHit78) return -4096;
  startY=query->modelStart10.y;
  hitY=startY+(s32)(((s64)fraction*query->direction1c.y)>>27);
  bottom=object->position2c.y;
  if(hitY<bottom || hitY>bottom+object->height3c) return -4096;
 } else {
  s32 dx,dz,distance2,radius;
  dz=query->modelStart10.z-object->position2c.z;
  dx=query->modelStart10.x-object->position2c.x;
  distance2=MUL(dx,dx)+MUL(dz,dz);
  radius=object->radius38+query->radius74;
  fraction=0;
  if(distance2<=MUL(radius,radius)) {
   if(query->nearestHit78<=0) return -4096;
   if(startY<bottom || startY>bottom+height) return -4096;
  } else return -4096;
 }
 query->nearestHit78=fraction;
 return fraction;
}
