cmake_minimum_required(VERSION 3.16)
project(neolinth VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${CMAKE_SOURCE_DIR}/include
                    ${CMAKE_SOURCE_DIR}/util)

find_package(Boost REQUIRED COMPONENTS url)
find_package(OpenSSL REQUIRED)

add_executable(neolinth src/main.cpp
                        src/runProg.cpp)

target_link_libraries(neolinth PRIVATE Boost::boost Boost::url OpenSSL::SSL OpenSSL::Crypto)
