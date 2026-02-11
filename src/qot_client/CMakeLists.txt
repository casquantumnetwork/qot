cmake_minimum_required(VERSION 3.12)
project(QOT_CLIENT_SDK)
set(CMAKE_VERBOSE_MAKEFILE 1)

set(CMAKE_BUILD_TYPE "Release")
#set(CMAKE_BUILD_TYPE "Debug")

set(CMAKE_MACOSX_RPATH 1)
SET(EXECUTABLE_OUTPUT_PATH ${PROJECT_BINARY_DIR}/bin/)
SET(LIBRARY_OUTPUT_PATH ${PROJECT_BINARY_DIR}/bin/)
SET(CMAKE_SYSTEM_NAME Linux)
SET(PROJECT_SOURCE_DIR  ${PROJECT_SOURCE_DIR}/src/)

set(C_FLAGS "-Wall -fPIC -fpermissive -Wl,-rpath=. ")
set(CXX_FLAGS ${CXX_FLAGS} "-std=c11 -Wall -fPIC -fpermissive -Wl,-rpath=. ")

set(CMAKE_C_FLAGS ${CMAKE_C_FLAGS} ${C_FLAGS})
set(CMAKE_CXX_FLAGS ${CMAKE_CXX_FLAGS} ${CXX_FLAGS})
add_definitions(-g)
add_definitions(-O0)#优化等级
add_definitions(-fPIC)
add_definitions(-fvisibility=hidden)#适用于(隐式)动态链接库，避免符号冲突。

set(TARGET_QOT_CLIENT_LIB_NAME qot_client)

set(SRC_FILES_LIBQOTCLIENT
    ${PROJECT_SOURCE_DIR}/base/base_log.cpp
    ${PROJECT_SOURCE_DIR}/base/base_funcs.cpp
    ${PROJECT_SOURCE_DIR}/base/tcp_socket.cpp
    ${PROJECT_SOURCE_DIR}/json/json.cpp  
    ${PROJECT_SOURCE_DIR}/tinyxml/tinyxml2.cpp  
    ${PROJECT_SOURCE_DIR}/libqot_client/qot_client_api.cpp
)


add_definitions(-DLINUX)

if(${CMAKE_SYSTEM_PROCESSOR} STREQUAL "aarch64")
    add_definitions(-DARM64)
elseif(${CMAKE_SYSTEM_PROCESSOR} STREQUAL "x86_64")
    add_definitions(-DX86_64)
elseif(${CMAKE_SYSTEM_PROCESSOR} STREQUAL "loongarch64")
    add_definitions(-DARM64)
    add_definitions(-DLOONG)
endif()
 
add_library(${TARGET_QOT_CLIENT_LIB_NAME} SHARED ${SRC_FILES_LIBQOTCLIENT})
target_link_libraries(${TARGET_QOT_CLIENT_LIB_NAME}  )
 
add_custom_command(
    TARGET ${TARGET_QOT_CLIENT_LIB_NAME} POST_BUILD
    COMMAND cp  ${PROJECT_SOURCE_DIR}/libqot_client/*.xml  ${EXECUTABLE_OUTPUT_PATH}
)

