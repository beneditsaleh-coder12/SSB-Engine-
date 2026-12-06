cmake_minimum_required(VERSION 3.24)

project(
    SSBEngine
    VERSION 0.1.0
    DESCRIPTION "SSB Engine - Game Engine"
    LANGUAGES C CXX
)

# ==========================================
# LANGUAGES
# ==========================================
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# ==========================================
# LIBRARIES PATHS
# ==========================================
set(SSB_ROOT "${CMAKE_CURRENT_SOURCE_DIR}")

set(SDL3_ROOT
    "${SSB_ROOT}/Librairies/SDL3-devel-3.4.12-VC/SDL3-3.4.12"
)

set(GLAD_ROOT
    "${SSB_ROOT}/Librairies/GLAD"
)

# Assimp is vendored with the engine so importing and exporting common 3D
# formats does not depend on a machine-wide package installation.
set(ASSIMP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ASSIMP_TOOLS OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_SAMPLES OFF CACHE BOOL "" FORCE)
set(ASSIMP_INSTALL OFF CACHE BOOL "" FORCE)
set(ASSIMP_WARNINGS_AS_ERRORS OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ALL_IMPORTERS_BY_DEFAULT OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ALL_EXPORTERS_BY_DEFAULT OFF CACHE BOOL "" FORCE)
foreach(format OBJ FBX GLTF COLLADA STL PLY)
    set(ASSIMP_BUILD_${format}_IMPORTER ON CACHE BOOL "" FORCE)
    set(ASSIMP_BUILD_${format}_EXPORTER ON CACHE BOOL "" FORCE)
endforeach()
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
add_subdirectory("${SSB_ROOT}/Librairies/assimp" EXCLUDE_FROM_ALL)
if(MSVC)
    # The bundled zlib C target trips MSVC's PDB manager in this workspace's
    # toolchain; embedded debug records avoid cross-project PDB contention.
    foreach(assimp_target assimp zlibstatic IrrXML)
        if(TARGET ${assimp_target})
            target_compile_options(${assimp_target} PRIVATE
                /Z7
            )
        endif()
    endforeach()
endif()

# ==========================================
# SDL3
# ==========================================
add_library(SDL3::SDL3 SHARED IMPORTED GLOBAL)

set_target_properties(SDL3::SDL3 PROPERTIES
    IMPORTED_IMPLIB

        "${SDL3_ROOT}/lib/x64/SDL3.lib"
    IMPORTED_LOCATION
        "${SDL3_ROOT}/lib/x64/SDL3.dll"
    INTERFACE_INCLUDE_DIRECTORIES
        "${SDL3_ROOT}/include"
)

set(SDL3_IMAGE_ROOT "${SSB_ROOT}/Librairies/SDL3_image-3.2.4")
add_library(SDL3_image::SDL3_image SHARED IMPORTED GLOBAL)
set_target_properties(SDL3_image::SDL3_image PROPERTIES
    IMPORTED_IMPLIB "${SDL3_IMAGE_ROOT}/lib/x64/SDL3_image.lib"
    IMPORTED_LOCATION "${SDL3_IMAGE_ROOT}/lib/x64/SDL3_image.dll"
    INTERFACE_INCLUDE_DIRECTORIES "${SDL3_IMAGE_ROOT}/include"
)

# ==========================================
# OPENGL
# ==========================================
find_package(OpenGL REQUIRED)

# ==========================================
# GLAD
# ==========================================
add_library(GLAD STATIC
    "${GLAD_ROOT}/src/gl.c"
   )

target_include_directories(GLAD PUBLIC
    "${GLAD_ROOT}/include"
)

# ==========================================
# RUNTIME
# ==========================================
add_subdirectory(Source/Runtime)

# ==========================================
# EDITOR SOURCES
# ==========================================
file(GLOB_RECURSE SSB_EDITOR_SOURCES CONFIGURE_DEPENDS
    "${SSB_ROOT}/Source/Editor/*.cpp"

)

# ==========================================
# SSB EDITOR
# ==========================================
add_subdirectory(Librairies/SSB.UI)

if(WIN32)
    add_executable(SSBEditor WIN32 ${SSB_EDITOR_SOURCES})
else()
    add_executable(SSBEditor ${SSB_EDITOR_SOURCES})
endif()

target_include_directories(SSBEditor
    PRIVATE
        "${SSB_ROOT}/Source"
        "${SSB_ROOT}/Source/Editor"
)

target_compile_features(SSBEditor PRIVATE

    cxx_std_23
)

if(MSVC)
    target_compile_options(SSBEditor PRIVATE /Z7)
endif()

target_link_libraries(SSBEditor
    PRIVATE
        SSB.Engine
        SDL3::SDL3
        GLAD
        OpenGL::GL
        SSB::UI
        SDL3_image::SDL3_image
        assimp
)

# ==========================================
# WINDOWS LIBRARIES
# ==========================================
if(WIN32)
    target_link_libraries(SSBEditor PRIVATE

        gdi32
        shell32
        ole32
        psapi
        pdh
        advapi32
    )
    enable_language(RC)

    target_sources(SSBEditor PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/SSBEngine.rc")
endif()

# ==========================================
# AUTOMATIC DLL DEPLOYMENT
# ==========================================
if(WIN32)
    add_custom_command(TARGET SSBEditor POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:SSBEditor>
            $<TARGET_FILE_DIR:SSBEditor>

        COMMAND_EXPAND_LISTS
        COMMENT "Deploying SSB Engine and Editor DLL dependencies..."
    )
    add_custom_command(TARGET SSBEditor POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${SDL3_IMAGE_ROOT}/lib/x64/SDL3_image.dll" "$<TARGET_FILE_DIR:SSBEditor>"
    )
    add_custom_command(TARGET SSBEditor POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:SSBEditor>/Assets/Fonts"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${SSB_ROOT}/Librairies/SSB.UI/Assets/Roboto-Medium.ttf"
            "$<TARGET_FILE_DIR:SSBEditor>/Assets/Fonts/Roboto-Medium.ttf"
    )
    add_custom_command(TARGET SSBEditor POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${SSB_ROOT}/Assets" "$<TARGET_FILE_DIR:SSBEditor>/Assets"
        COMMENT "Deploying SSB starter assets..."
    )
    add_custom_command(TARGET SSBEditor POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${SSB_ROOT}/Docs" "$<TARGET_FILE_DIR:SSBEditor>/Docs"
        COMMENT "Deploying French SSB Engine documentation..."
    )
endif()

