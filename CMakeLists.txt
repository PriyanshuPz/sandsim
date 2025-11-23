cmake_minimum_required(VERSION 3.10)


project(SandSim )

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)    

find_package(SDL2 CONFIG REQUIRED)

file(GLOB_RECURSE SOURCES "src/*.cpp")

add_executable(SandSim ${SOURCES})

target_link_libraries(SandSim PRIVATE
    SDL2::SDL2
    SDL2::SDL2main
)

add_custom_target(run
    COMMAND SandSim
    DEPENDS SandSim
    COMMENT "Running SandSim..."
)
