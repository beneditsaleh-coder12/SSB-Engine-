#include <SSB/AI/NavigationSystem.h>
#include <algorithm>
#include <cmath>
#include <queue>
#include <limits>

namespace SSB::AI {
void NavigationSystem::Clear()noexcept{m_width=m_height=m_walkableCount=0;m_blocked.clear();}
bool NavigationSystem::ConfigureGrid(float ox,float oz,std::size_t w,std::size_t h,float cell){if(w==0||h==0||w*h>4000000||!std::isfinite(ox)||!std::isfinite(oz)||!std::isfinite(cell)||cell<=0)return false;m_originX=ox;m_originZ=oz;m_width=w;m_height=h;m_cellSize=cell;m_blocked.assign(w*h,0);m_walkableCount=w*h;return true;}
bool NavigationSystem::InBounds(int x,int z)const noexcept{return x>=0&&z>=0&&static_cast<std::size_t>(x)<m_width&&static_cast<std::size_t>(z)<m_height;}
int NavigationSystem::Index(int x,int z)const noexcept{return z*static_cast<int>(m_width)+x;}
bool NavigationSystem::Walkable(int x,int z)const noexcept{return InBounds(x,z)&&m_blocked[static_cast<std::size_t>(Index(x,z))]==0;}
bool NavigationSystem::SetBlocked(std::size_t x,std::size_t z,bool blocked)noexcept{if(x>=m_width||z>=m_height)return false;auto& cell=m_blocked[z*m_width+x];if((cell!=0)!=blocked){cell=blocked?1:0;if(blocked){if(m_walkableCount>0)--m_walkableCount;}else ++m_walkableCount;}return true;}
bool NavigationSystem::NearestWalkable(int& x,int& z)const noexcept{if(Walkable(x,z))return true;for(int r=1;r<12;++r)for(int dz=-r;dz<=r;++dz)for(int dx=-r;dx<=r;++dx)if(std::abs(dx)==r||std::abs(dz)==r)if(Walkable(x+dx,z+dz)){x+=dx;z+=dz;return true;}return false;}
bool NavigationSystem::Bake(const SSB::Scene& scene,float cellSize,float padding){
    if(!std::isfinite(cellSize)||cellSize<0.1f)cellSize=0.75f;if(!std::isfinite(padding)||padding<1)padding=4;
    float minX=0,maxX=0,minZ=0,maxZ=0;bool any=false;
    for(const auto& [id,e]:scene.GetEntities()){(void)id;if(!e||!e->Active||e->Primitive==SSB::PrimitiveType::Empty||e->Primitive==SSB::PrimitiveType::Plane||e->Camera.Enabled||e->Light.Enabled)continue;const auto p=e->TransformData.Position;if(!any){minX=maxX=p.X;minZ=maxZ=p.Z;any=true;}else{minX=std::min(minX,p.X);maxX=std::max(maxX,p.X);minZ=std::min(minZ,p.Z);maxZ=std::max(maxZ,p.Z);}}
    if(!any){minX=minZ=-10;maxX=maxZ=10;}minX-=padding;minZ-=padding;maxX+=padding;maxZ+=padding;
    const auto w=static_cast<std::size_t>(std::ceil((maxX-minX)/cellSize))+1,h=static_cast<std::size_t>(std::ceil((maxZ-minZ)/cellSize))+1;
    if(!ConfigureGrid(minX,minZ,w,h,cellSize))return false;
    for(const auto& [id,e]:scene.GetEntities()){(void)id;if(!e||!e->Active||e->Primitive==SSB::PrimitiveType::Empty||e->Primitive==SSB::PrimitiveType::Plane||e->Camera.Enabled||e->Light.Enabled)continue;
        const auto p=e->TransformData.Position;const float scale=std::max({std::abs(e->TransformData.Scale.X),std::abs(e->TransformData.Scale.Z),0.5f});const int cx=static_cast<int>(std::lround((p.X-m_originX)/m_cellSize)),cz=static_cast<int>(std::lround((p.Z-m_originZ)/m_cellSize));const int radius=std::max(1,static_cast<int>(std::ceil(scale*0.55f/m_cellSize)));
        for(int z=cz-radius;z<=cz+radius;++z)for(int x=cx-radius;x<=cx+radius;++x)if((x-cx)*(x-cx)+(z-cz)*(z-cz)<=radius*radius&&InBounds(x,z))SetBlocked(static_cast<std::size_t>(x),static_cast<std::size_t>(z),true);
    }
    return true;
}
bool NavigationSystem::FindPath(const SSB::Physics::Vector3& start,const SSB::Physics::Vector3& goal,std::vector<SSB::Physics::Vector3>& output,std::size_t maxVisited)const{
    output.clear();if(!IsBaked()||m_walkableCount==0)return false;
    auto cell=[&](const SSB::Physics::Vector3& p){return std::pair<int,int>{static_cast<int>(std::lround((p.x-m_originX)/m_cellSize)),static_cast<int>(std::lround((p.z-m_originZ)/m_cellSize))};};
    auto [sx,sz]=cell(start);auto [gx,gz]=cell(goal);if(!InBounds(sx,sz)||!InBounds(gx,gz)||!NearestWalkable(sx,sz)||!NearestWalkable(gx,gz))return false;
    const int begin=Index(sx,sz),end=Index(gx,gz),total=static_cast<int>(m_width*m_height);
    struct Node{int Id;float Score;bool operator<(const Node& b)const{return Score>b.Score;}};
    std::priority_queue<Node> open;std::vector<float> cost(static_cast<std::size_t>(total),std::numeric_limits<float>::infinity());std::vector<int> parent(static_cast<std::size_t>(total),-1);std::vector<std::uint8_t> closed(static_cast<std::size_t>(total));
    auto heuristic=[&](int x,int z){const int dx=std::abs(x-gx),dz=std::abs(z-gz);return static_cast<float>(std::max(dx,dz))+(1.41421356f-1.0f)*static_cast<float>(std::min(dx,dz));};
    cost[static_cast<std::size_t>(begin)]=0;open.push({begin,heuristic(sx,sz)});const int steps[8][2]={{1,0},{-1,0},{0,1},{0,-1},{1,1},{1,-1},{-1,1},{-1,-1}};std::size_t visited=0;
    while(!open.empty()&&visited++<maxVisited){const int current=open.top().Id;open.pop();if(closed[static_cast<std::size_t>(current)])continue;closed[static_cast<std::size_t>(current)]=1;if(current==end)break;const int x=current%static_cast<int>(m_width),z=current/static_cast<int>(m_width);
        for(const auto& d:steps){const int nx=x+d[0],nz=z+d[1];if(!Walkable(nx,nz))continue;if(d[0]&&d[1]&&(!Walkable(x+d[0],z)||!Walkable(x,z+d[1])))continue;const int next=Index(nx,nz);const float candidate=cost[static_cast<std::size_t>(current)]+(d[0]&&d[1]?1.41421356f:1.0f);if(candidate>=cost[static_cast<std::size_t>(next)])continue;cost[static_cast<std::size_t>(next)]=candidate;parent[static_cast<std::size_t>(next)]=current;open.push({next,candidate+heuristic(nx,nz)});}
    }
    if(begin!=end&&parent[static_cast<std::size_t>(end)]<0)return false;
    std::vector<int> route;for(int at=end;at>=0;at=parent[static_cast<std::size_t>(at)]){route.push_back(at);if(at==begin)break;}if(route.back()!=begin)return false;std::reverse(route.begin(),route.end());output.reserve(route.size());for(int id:route){const int x=id%static_cast<int>(m_width),z=id/static_cast<int>(m_width);output.push_back({m_originX+x*m_cellSize,start.y,m_originZ+z*m_cellSize});}return true;
}
}
