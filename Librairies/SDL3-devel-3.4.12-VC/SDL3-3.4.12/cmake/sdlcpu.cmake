cmake_minimum_required(VERSION 3.24)

project(SSBEngine
    VERSION 0.1.0
    DESCRIPTION "SSB Engine - 2D Graphics Engine"
    LANGUAGES C CXX
)

# ==================================================
# 1. Configuration C++
# ==================================================

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)


# ==================================================
# 2. Chemins des bibliotheques
# ==================================================

set(SSB_LIBRARIES_DIR
    "${CMAKE_CURRENT_SOURCE_DIR}/Librairies"
)

set(SDL3_ROOT "${SSB_LIBRARIES_DIR}/SDL3-devel-3.4.12-VC/SDL3-3.4.12")
set(SDL3_IMAGE_ROOT "${SSB_LIBRARIES_DIR}/SDL3_image-3.4.6")
set(SDL3_TTF_ROOT "${SSB_LIBRARIES_DIR}/SDL3_ttf-3.2.2")

# ==================================================
# 3. Creation de l'executable
# ==================================================

add_executable(SSBEngine
    main.cpp
)

# ==================================================
# 4. Inclusion des repertoires d'en-tete (include)
# ==================================================

target_include_directories(SSBEngine PRIVATE
    "${SDL3_ROOT}/include"
    "${SDL3_IMAGE_ROOT}/include"
    "${SDL3_TTF_ROOT}/include"
)

# ==================================================
# 5. Liaison manuelle des bibliotheques (.lib)
# ==================================================

target_link_libraries(SSBEngine
    PRIVATE
        "${SDL3_ROOT}/lib/x64/SDL3.lib"
        "${SDL3_IMAGE_ROOT}/lib/x64/SDL3_image.lib"

        "${SDL3_TTF_ROOT}/lib/x64/SDL3_ttf.lib"
)

# ==================================================
# 6. Options du compilateur
# ==================================================

if(MSVC)
    target_compile_options(SSBEngine PRIVATE
        /W4
        /permissive-
        /Zc:__cplusplus
    )
else()
    target_compile_options(SSBEngine 

PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()

# ==================================================
# 7. Copie des DLL sous Windows
# ==================================================

if(WIN32)
    add_custom_command(TARGET SSBEngine POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${SDL3_ROOT}/lib/x64/SDL3.dll"

            $<TARGET_FILE_DIR:SSBEngine>
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${SDL3_IMAGE_ROOT}/lib/x64/SDL3_image.dll"
            $<TARGET_FILE_DIR:SSBEngine>
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${SDL3_TTF_ROOT}/lib/x64/SDL3_ttf.dll"
            $<TARGET_FILE_DIR:SSBEngine>
        COMMENT "Copie des DLL SDL3 dans le dossier de build"
    )
endif()

