add_library(SSB.Resources SHARED

    Private/Resource.cpp
    Private/ResourceManager.cpp
    Private/ResourceCache.cpp
)

target_include_directories(SSB.Resources
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/Include
)


target_compile_definitions(SSB.Resources
    PRIVATE
        SSB_RESOURCES_BUILD
)

target_compile_features(SSB.Resources
    PUBLIC
        cxx_std_23
)

target_link_libraries(SSB.Resources
    PUBLIC
        SSB.Assets
)

set_target_properties(SSB.Resources PROPERTIES
    CXX_STANDARD 23
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF

)
