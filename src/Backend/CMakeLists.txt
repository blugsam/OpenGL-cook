target_sources(OpenGL_cook
    PRIVATE
        FILE_SET modules TYPE CXX_MODULES
        BASE_DIRS
            ${CMAKE_CURRENT_SOURCE_DIR}/..
        FILES
            ${CMAKE_CURRENT_SOURCE_DIR}/Window.cppm
            ${CMAKE_CURRENT_SOURCE_DIR}/Backend.cppm
)