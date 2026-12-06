add_library(SSB.Audio SHARED
    Private/AudioClip.cpp
    Private/AudioSystem.cpp
)

target_compile_definitions(SSB.Audio
    PRIVATE SSB_AUDIO_BUILD
)

target_include_directories(SSB.Audio
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/

Include
)

target_link_libraries(SSB.Audio
    PUBLIC
        SDL3::SDL3
)

target_compile_features(SSB.Audio
    PUBLIC cxx_std_23
)
