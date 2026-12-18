/* Swept sphere versus a polygon face: plane contact followed by finite-edge tests.
 * The wide address carrier and vertex declaration order preserve retail register
 * lifetimes. The carrier holds an ARM9 pointer, not a new game-object layout. */

#include "nitro/types.h"
#include "game/collision_cast_state.h"
#include "nitro/fx/fx.h"
#include "nitro/fx/fx_vec.h"
#include "nitro/fx/fx_cp.h"

typedef struct CollisionPlane { VecFx16 normal; s16 pad06; s32 distance; } CollisionPlane;
typedef struct CollisionFace84 {
 s32 minX00,minZ04,maxX08,maxZ0c;
 u16 flags10,vertexCount12;
 CollisionPlane plane;
 CollisionPlane edges[4];
 VecFx32 vertices50[4];
 u8 pad80[4];
} CollisionFace84;
extern void Vec3ScaleAddQ27(s32,const VecFx32*,const VecFx32*,VecFx32*);
#include "stubs.h"
extern s32 PickCloserAlongEdge(const VecFx32*,const VecFx32*,const VecFx32*,VecFx32*);
extern s32 Coll_ComputeSphereRayOffset(const VecFx32*,const VecFx32*,const VecFx32*,s32,VecFx32*);

#define DOT_XZ(v,n) ((s32)(((s64)(v).x*(n).x+(s64)(v).z*(n).z+0x800)>>12))
s32 Coll_TestSweptSphereFace(CollisionFace84 *face,CollCastState *inputQuery)
{
 VecFx32 shiftedStart,shiftedEnd,entryPoint,exitPoint,edgePoint,sphereOffset;
 CollCastState *query = inputQuery;
 s32 planeDistance;
 s32 startDistance;
 s32 endDistance;
 s32 denominator;
 s32 centerStartDistance;
 s32 centerEndDistance;
 s32 radius;
 s32 edgeIndex;
 s32 vertexCount;
 s32 dot;
 s32 nextIndex;
 CollisionPlane *edge;
 s32 edgeLimit;
 VecFx32 *vertex;
 VecFx32 *vertices;
 s32 fraction;
 if(query->maxX3c<face->minX00 || query->maxZ40<face->minZ04 ||
    query->minX34>face->maxX08 || query->minZ38>face->maxZ0c) return -4096;
 radius=query->radius74;
 shiftedStart.x=query->modelStart10.x-(s32)(((s64)radius*face->plane.normal.x)>>12);
 shiftedStart.z=query->modelStart10.z-(s32)(((s64)radius*face->plane.normal.z)>>12);
 shiftedStart.y=query->modelStart10.y;
 VEC_Add(&shiftedStart,&query->direction1c,&shiftedEnd);
 planeDistance=face->plane.distance;
 startDistance=DOT_XZ(shiftedStart,face->plane.normal);
 endDistance=DOT_XZ(shiftedEnd,face->plane.normal);
 fraction=0;
 startDistance-=planeDistance;
 endDistance-=planeDistance;
 denominator=startDistance-endDistance;
 if(denominator<=4) return -4096;
 if(startDistance < -radius || endDistance>128) return -4096;
 centerStartDistance=startDistance+radius;
 centerEndDistance=endDistance+radius;
 if(startDistance<=0) {
  if(query->nearestHit78<=0) return -4096;
  entryPoint=shiftedStart;
 } else {
  if(startDistance >= (s32)(((s64)query->nearestHit78*denominator)>>27)) return -4096;
  if(endDistance>=0) { entryPoint=shiftedEnd; fraction=1<<27; }
  else {
   fraction=(s32)(FX_DivFx64c(startDistance,denominator)>>5);
   Vec3ScaleAddQ27(fraction,&query->direction1c,&shiftedStart,&entryPoint);
  }
 }
 if(centerEndDistance<=0) {
  if(centerEndDistance>=0) exitPoint=query->modelEnd54;
  else Vec3ScaleAddQ27((s32)(FX_DivFx64c(centerStartDistance,centerStartDistance-centerEndDistance)>>5),&query->direction1c,&query->modelStart10,&exitPoint);
 }
 vertexCount=face->vertexCount12;
 edge=face->edges;
 edgeIndex=0;
 if(edgeIndex<vertexCount) {
 vertex=vertices=face->vertices50;
 do {
  edgeLimit=edge->distance;
  dot=VEC_DotProductFx16(&entryPoint,&edge->normal);
  if(dot<edgeLimit) {
   edgeLimit-=radius;
   if(dot>=edgeLimit) {
    nextIndex=edgeIndex+1;
    if(nextIndex>=vertexCount) nextIndex=0;
    if(PickCloserAlongEdge(&entryPoint,vertex,&vertices[nextIndex],&edgePoint)>=0 &&
       Coll_ComputeSphereRayOffset(&edgePoint,&query->unitDirection44,&query->modelStart10,query->radius74,&sphereOffset)) {
     s32 hitFraction=(s32)(FX_DivFx64c(VEC_Mag(&sphereOffset),query->directionLength50)>>5);
     if(hitFraction<query->nearestHit78) { query->nearestHit78=hitFraction; return hitFraction; }
    }
   }
   if(centerEndDistance>0 || VEC_DotProductFx16(&exitPoint,&edge->normal)<edgeLimit) return -4096;
  }
  edge++; vertex++; edgeIndex++;
 } while(edgeIndex<vertexCount);
 }
 query->nearestHit78=fraction;
 return fraction;
}
