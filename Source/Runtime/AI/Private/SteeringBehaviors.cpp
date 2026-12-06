#include <SSB/AI/SteeringBehaviors.h>
#include <algorithm>
#include <cmath>
namespace SSB::AI::Steering {
using V=SSB::Physics::Vector3;
static V Normalize(V v){float l=std::sqrt(v.x*v.x+v.y*v.y+v.z*v.z);return l>1e-5f?V{v.x/l,v.y/l,v.z/l}:V{};}
V Seek(const V& a,const V& b,float s,float stop) noexcept {V d{b.x-a.x,b.y-a.y,b.z-a.z};float l=std::sqrt(d.x*d.x+d.y*d.y+d.z*d.z);return l<=std::max(0.0f,stop)?V{}:Normalize(d)*std::max(0.0f,s);}
V Flee(const V& a,const V& b,float s,float radius) noexcept {V d{a.x-b.x,a.y-b.y,a.z-b.z};float l=std::sqrt(d.x*d.x+d.y*d.y+d.z*d.z);return l>=radius?V{}:Normalize(d)*std::max(0.0f,s);}
V Arrive(const V& a,const V& b,float s,float r) noexcept {V d{b.x-a.x,b.y-a.y,b.z-a.z};float l=std::sqrt(d.x*d.x+d.y*d.y+d.z*d.z);return l<1e-5f?V{}:Normalize(d)*(std::max(0.0f,s)*(r>0?std::min(1.0f,l/r):1.0f));}
V Accelerate(const V& current,const V& desired,float maxA,float dt) noexcept {V d{desired.x-current.x,desired.y-current.y,desired.z-current.z};float l=std::sqrt(d.x*d.x+d.y*d.y+d.z*d.z),m=std::max(0.0f,maxA)*std::max(0.0f,dt);if(l>m&&l>0)d=d*(m/l);return current+d;}
}
