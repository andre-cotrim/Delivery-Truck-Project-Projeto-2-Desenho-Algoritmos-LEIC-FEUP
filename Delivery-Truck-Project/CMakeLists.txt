cmake_minimum_required(VERSION 3.26)
project(Delivery-Truck-Project)

set(CMAKE_CXX_STANDARD 14)
set( CMAKE_BUILD_TYPE_TMP "${CMAKE_BUILD_TYPE}" )
set( CMAKE_BUILD_TYPE "Release" )
add_subdirectory(lib/googletest)
include_directories(lib/googletest/googletest/include)
include_directories(lib/googletest/googlemock/include)

set( CMAKE_BUILD_TYPE ${CMAKE_BUILD_TYPE_TMP} )

include_directories(src)
include_directories(data_structures)

#find_package(GTest REQUIRED)
#enable_testing()

add_executable(Delivery-Truck-Project
        src/main.cpp
        #src/xterminal.cpp
        data_structures/truck.cpp
        data_structures/truck.h
        src/parse.h
        src/greedy.cpp
        src/bruteForceBacktracking.cpp
        src/bruteForce.cpp
        src/dynamicProg.cpp
        src/bruteForce.cpp
        src/bruteForce.h
)

#add_definitions(-D_ITERATOR_DEBUG_LEVEL=0)
#set(CMAKE_CXX_FLAGS_DEBUG "/MDd")  # Para Debug
#set(CMAKE_CXX_FLAGS_RELEASE "/MD") # Para Release

target_link_libraries(Delivery-Truck-Project gtest gtest_main gmock gmock_main)