cmake_minimum_required(VERSION 3.16)
project(simfriend C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_EXTENSIONS OFF)

find_package(SDL2 REQUIRED)

set(CORE_SOURCES
    src/core/pet.c
    src/core/render.c
    src/core/game.c
)

set(SIM_SOURCES
    src/sim/main.c
    src/sim/display.c
    src/sim/input.c
    src/sim/audio.c
    src/sim/storage.c
    src/sim/timing.c
)

add_executable(simfriend ${CORE_SOURCES} ${SIM_SOURCES})

target_include_directories(simfriend PRIVATE src ${SDL2_INCLUDE_DIRS})
target_link_libraries(simfriend PRIVATE ${SDL2_LIBRARIES} m)
target_compile_options(simfriend PRIVATE -Wall -Wextra -Wpedantic)

# Debug build with address sanitizer
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_options(simfriend PRIVATE -fsanitize=address)
    target_link_options(simfriend PRIVATE -fsanitize=address)
endif()
