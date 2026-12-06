# ============================================================
# RUNTIME SYSTEMS
# ============================================================

add_subdirectory(Platform)
add_subdirectory(Core)
add_subdirectory(Memory)
add_subdirectory(Logger)
add_subdirectory(Math)
add_subdirectory(Camera)
add_subdirectory(Window)
add_subdirectory(Input)
add_subdirectory(Events)
add_subdirectory(Assets)
add_subdirectory(Resources)
add_subdirectory(Jobs)
add_subdirectory(Scene)
add_subdirectory(Lighting)
add_subdirectory(Animation)
add_subdirectory(Time)
add_subdirectory(Audio)
add_subdirectory(Physics)
add_subdirectory(AI)
add_subdirectory(Renderer)
add_subdirectory(Scripting)


add_subdirectory(Engine)


# ============================================================
# SSB ENGINE EXECUTABLE
# ============================================================

add_executable(SSBEngine  main.cpp)

target_compile_features(SSBEngine PRIVATE
    cxx_std_23
)

target_link_libraries(SSBEngine PRIVATE

    SSB.Engine
)


# ============================================================
# COPY DLLs
# ============================================================

if(WIN32)
    add_custom_command(TARGET SSBEngine POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:SSBEngine>
            $<TARGET_FILE_DIR:SSBEngine>
        COMMAND_EXPAND_LISTS
        COMMENT "Deploying SSB Engine runtime DLL dependencies..."
    )
    add_custom_command(TARGET SSBEngine POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${SSB_ROOT}/Assets" "$<TARGET_FILE_DIR:SSBEngine>/Assets"
        COMMENT "Deploying SSB runtime starter assets..."
    )
endif()
