add_library(SSB.Physics SHARED
    Private/Bodies/Rigidbody.cpp


    Private/Collision/Collider.cpp
    Private/Collision/CollisionDetection.cpp
    Private/Collision/CollisionSolver.cpp
    Private/Collision/Broadphase.cpp
    Private/Collision/Trigger.cpp
    Private/Collision/AdvancedCollision.cpp

    Private/Constraints/DistanceJoint.cpp
    Private/Controllers/CharacterController.cpp

    Private/Queries/PhysicsQueries.cpp
    Private/Queries/ShapeCast.cpp

    Private/World/PhysicsWorld.cpp
)

target_include_directories(SSB.Physics
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/Include
)

target_compile_definitions(SSB.Physics
    PRIVATE
        SSB_PHYSICS_BUILD
)

target_compile_features(SSB.Physics
    PUBLIC
        cxx_std_23
)

