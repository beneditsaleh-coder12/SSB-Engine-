add_library(SSB.UI STATIC
    Private/UIContext.cpp
    Private/Immediate.cpp
    Private/OpenGLRenderer.cpp
    Private/Widgets.cpp
)
add_library(SSB::UI ALIAS SSB.UI)

set_target_properties(SSB.UI PROPERTIES
    OUTPUT_NAME "SSB.UI"
    CXX_STANDARD 23
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

target_include_directories(SSB.UI PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/Include"
)

target_compile_features(SSB.UI PUBLIC cxx_std_23)
target_link_libraries(SSB.UI PUBLIC GLAD OpenGL::GL)
