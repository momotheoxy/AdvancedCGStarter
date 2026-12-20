cmake_minimum_required(VERSION 3.20)
project(AdvancedCGFirstProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(glew CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)

# IMPORTANT:
# Don't glob src/*.cpp (avoids accidental multiple mains later).
set(LIB_FILES
  "${CMAKE_SOURCE_DIR}/src/Libs/Shader.cpp"
  "${CMAKE_SOURCE_DIR}/src/Libs/Window.cpp"
)

add_executable(AdvancedCGStarter
  ${LIB_FILES}
  "${CMAKE_SOURCE_DIR}/src/main.cpp"
)

target_include_directories(AdvancedCGStarter PRIVATE
  ${CMAKE_SOURCE_DIR}/src
  ${CMAKE_SOURCE_DIR}/src/Libs
)

target_link_libraries(AdvancedCGStarter PRIVATE
  OpenGL::GL
  glfw
  GLEW::GLEW
  glm::glm
)

if(APPLE)
  target_compile_definitions(AdvancedCGStarter PRIVATE GL_SILENCE_DEPRECATION)
  target_link_libraries(AdvancedCGStarter PRIVATE
    "-framework Cocoa" "-framework IOKit" "-framework CoreVideo"
  )
endif()

# Copy runtime resources next to the executable on every build.
# A shader-only edit must also be reflected in the run/debug directory.
set(RUNTIME_COPY_COMMANDS
  COMMAND ${CMAKE_COMMAND} -E copy_directory
          "${CMAKE_SOURCE_DIR}/Shaders"
          "$<TARGET_FILE_DIR:AdvancedCGStarter>/Shaders"
)

# Later labs may also supply an Assets directory (reconfigure after adding it).
if(IS_DIRECTORY "${CMAKE_SOURCE_DIR}/Assets")
  list(APPEND RUNTIME_COPY_COMMANDS
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_SOURCE_DIR}/Assets"
            "$<TARGET_FILE_DIR:AdvancedCGStarter>/Assets"
  )
endif()

add_custom_target(AdvancedCGRuntimeFiles ${RUNTIME_COPY_COMMANDS} VERBATIM)
add_dependencies(AdvancedCGStarter AdvancedCGRuntimeFiles)
