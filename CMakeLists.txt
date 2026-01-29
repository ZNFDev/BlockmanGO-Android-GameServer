cmake_minimum_required(VERSION 3.12)
project(mcserver)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_FLAGS "-O2")

include_directories(
    RakNet/Source
    src
)

# Automatically include any new .cpp files
file(GLOB_RECURSE ALL_SRC
    CONFIGURE_DEPENDS
    RakNet/Source/*.cpp
    src/*.cpp
)

file(GLOB_RECURSE ALL_HEADERS
    CONFIGURE_DEPENDS
    RakNet/Source/*.h
    src/*.h
)

add_executable(bgserver
    ${ALL_SRC}
    ${ALL_HEADERS}   # Including headers ensures IDEs track them
)

target_link_libraries(bgserver
    pthread
)