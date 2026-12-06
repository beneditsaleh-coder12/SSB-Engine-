#pragma once
#include "AIAPI.h"
#include "../../../../Physics/Include/SSB/Physics/Math/Vector3.h"
#include "../../../../Scene/Include/SSB/Scene/Scene.h"
#include <cstddef>
#include <vector>

namespace SSB::AI {
class SSB_AI_API NavigationSystem {
public:
    bool Bake(const SSB::Scene& scene,float cellSize=0.75f,float padding=4.0f);
    bool ConfigureGrid(float originX,float originZ,std::size_t width,std::size_t height,float cellSize);
    void Clear() noexcept;
    [[nodiscard]] bool IsBaked() const noexcept { return m_width>0&&m_height>0; }
    [[nodiscard]] std::size_t GetWalkableCellCount() const noexcept { return m_walkableCount; }
    [[nodiscard]] float GetCellSize() const noexcept { return m_cellSize; }
    bool SetBlocked(std::size_t x,std::size_t z,bool blocked) noexcept;
    bool FindPath(const SSB::Physics::Vector3& start,const SSB::Physics::Vector3& goal,
        std::vector<SSB::Physics::Vector3>& output,std::size_t maxVisited=100000) const;
private:
    [[nodiscard]] bool InBounds(int x,int z)const noexcept;
    [[nodiscard]] int Index(int x,int z)const noexcept;
    [[nodiscard]] bool Walkable(int x,int z)const noexcept;
    bool NearestWalkable(int& x,int& z)const noexcept;
    float m_originX{},m_originZ{},m_cellSize{0.75f};
    std::size_t m_width{},m_height{},m_walkableCount{};
    std::vector<std::uint8_t> m_blocked{};
};
}
