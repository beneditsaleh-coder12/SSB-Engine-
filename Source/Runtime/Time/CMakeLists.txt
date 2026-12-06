add_library(SSB.Time SHARED
    Private/Clock.cpp
    Private/FrameTimer.cpp
)

target_compile_definitions(SSB.Time
    PRIVATE SSB_TIME_BUILD
)

target_include_directories(SSB.Time
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/Include
)

set_target_properties(SSB.Time PROPERTIES
    CXX_STANDARD 23

    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)
