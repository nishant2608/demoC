cmake_minimum_required(VERSION 4.1)
project(demoC)

set(CMAKE_CXX_STANDARD 20)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

include(FetchContent)
FetchContent_Declare(SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.0.2
        GIT_SHALLOW ON
        EXCLUDE_FROM_ALL
        SYSTEM)
FetchContent_MakeAvailable(SFML)

add_executable(demoC main.cpp
        Vector2.cpp
        Vector2.h
        Particle.cpp
        Particle.h
        Shapes/Shape.cpp
        Shapes/Shape.h
        Shapes/Circle.cpp
        Shapes/Circle.h
        Shapes/Square.cpp
        Shapes/Square.h
        Shapes/Rectangle.cpp
        Shapes/Rectangle.h
        Shapes/Triangle.cpp
        Shapes/Triangle.h
        RigidBody.cpp
        RigidBody.h
        CircularWorld.cpp
)

target_link_libraries(demoC PRIVATE SFML::Graphics SFML::Audio)

set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT demoC)
