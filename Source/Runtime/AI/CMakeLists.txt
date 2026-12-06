add_library(SSB.AI SHARED
    Private/AISystem.cpp
    Private/SteeringBehaviors.cpp
    Private/PerceptionSystem.cpp
    Private/Blackboard.cpp
    Private/NavigationSystem.cpp
)

target_compile_definitions(SSB.AI PRIVATE SSB_AI_BUILD)
target_include_directories(SSB.AI PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/Include)
target_compile_features(SSB.AI PUBLIC cxx_std_23)
target_link_libraries(SSB.AI PUBLIC SSB.Physics SSB.Scene)
