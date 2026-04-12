cmake_minimum_required(VERSION 3.16)
project(neolinth VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories($(SOURCE_DIR)/include
                    $(SOURCE_DIR)/util)

find_package(Boost REQUIRED)

# Create the executable from the source in src/
add_executable(neolinth src/main.cpp
                        src/runProg.cpp)

# Link Boost's header-only target (provides include dirs). Use PRIVATE for the
# executable's usage requirements.
target_link_libraries(neolinth PRIVATE Boost::boost)
