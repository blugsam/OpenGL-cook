add_executable (OpenGL_cook "Program.cpp")

add_library(glew STATIC
    "${CMAKE_SOURCE_DIR}/vendor/glew-2.3.1/src/glew.c")

target_include_directories(glew PUBLIC
    "${CMAKE_SOURCE_DIR}/vendor/glew-2.3.1/include"
)

target_compile_definitions(glew PUBLIC
    GLEW_STATIC
)

target_link_libraries(OpenGL_cook PRIVATE
    glfw
    glew
    opengl32
    glm
    stb
)

add_subdirectory(Backend)
add_subdirectory(API)

add_custom_command(TARGET OpenGL_cook POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/src/Assets/Textures"
        "$<TARGET_FILE_DIR:OpenGL_cook>/Assets/Textures"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/src/Assets/Shaders"
        "$<TARGET_FILE_DIR:OpenGL_cook>/Assets/Shaders"
)