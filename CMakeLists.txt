cmake_minimum_required(VERSION 3.15)
project(mmo_client CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set runtime library to static
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# Set runtime library for all targets
set_property(GLOBAL PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# 平台检测
if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
    set(PLATFORM_WINDOWS ON)
    add_definitions(-DWIN32)
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    set(PLATFORM_LINUX ON)
    add_definitions(-DLINUX)
else()
    message(FATAL_ERROR "Unsupported platform: ${CMAKE_SYSTEM_NAME}")
endif()

# 输出目录设置
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# 包含目录
include_directories(
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/proto
    ${CMAKE_BINARY_DIR}/proto
    ${CMAKE_SOURCE_DIR}/third_party/lua/src
    ${CMAKE_SOURCE_DIR}/third_party/LuaBridge3/Source
    ${CMAKE_SOURCE_DIR}/third_party/asio/include
    ${CMAKE_SOURCE_DIR}/third_party/protobuf/src
)

# 第三方库
# 设置Lua使用动态运行时库
set(LUA_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
add_subdirectory(third_party/lua)
# 设置Protobuf使用动态运行时库
set(protobuf_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
add_subdirectory(third_party/protobuf)

# proto文件处理
set(PROTO_FILES
    proto/common.proto
    proto/login.proto
    proto/player.proto
    proto/game.proto
    proto/chat.proto
)

set(PROTO_SRCS)
set(PROTO_HDRS)
foreach(PROTO_FILE ${PROTO_FILES})
    get_filename_component(PROTO_NAME ${PROTO_FILE} NAME_WE)
    list(APPEND PROTO_SRCS ${CMAKE_BINARY_DIR}/proto/${PROTO_NAME}.pb.cc)
    list(APPEND PROTO_HDRS ${CMAKE_BINARY_DIR}/proto/${PROTO_NAME}.pb.h)
    add_custom_command(
        OUTPUT ${CMAKE_BINARY_DIR}/proto/${PROTO_NAME}.pb.cc ${CMAKE_BINARY_DIR}/proto/${PROTO_NAME}.pb.h
        COMMAND protoc
        ARGS --cpp_out=${CMAKE_BINARY_DIR}/proto
             --proto_path=${CMAKE_SOURCE_DIR}/proto
             ${CMAKE_SOURCE_DIR}/${PROTO_FILE}
        DEPENDS ${CMAKE_SOURCE_DIR}/${PROTO_FILE} protoc
        COMMENT "Generating protobuf files for ${PROTO_NAME}"
    )
endforeach()

add_library(proto_module STATIC ${PROTO_SRCS})
target_include_directories(proto_module PUBLIC ${CMAKE_BINARY_DIR}/proto)
target_link_libraries(proto_module libprotobuf)

# 源文件
set(SOURCE_FILES
    src/main.cpp
    src/core/application.cpp
    src/core/message_router.cpp
    src/network/tcp_client.cpp
    src/network/proto_connection.cpp
    src/proto/message_codec.cpp
    src/script/lua_engine.cpp
    src/script/lua_register.cpp
    src/core/logger.cpp
    src/ecs/world.cpp
)

# 头文件
set(HEADER_FILES
    include/core/application.h
    include/core/application_impl.h
    include/core/logger.h
    include/core/message_router.h
    include/network/tcp_client.h
    include/network/proto_connection.h
    include/proto/message_codec.h
    include/script/lua_engine.h
    include/script/lua_register.h
    include/ecs/entity.h
    include/ecs/component.h
    include/ecs/system.h
    include/ecs/world.h
    include/component/transform_component.h
    include/component/player_component.h
    include/component/weapon_component.h
    include/component/attack_component.h
    include/component/mail_component.h
    include/component/chat_component.h
    include/component/task_component.h
    include/system/weapon_system.h
    include/system/mail_system.h
    include/system/chat_system.h
    include/system/task_system.h
)

# 可执行文件
add_executable(mmo_client ${SOURCE_FILES} ${HEADER_FILES})

# 链接库
target_link_libraries(mmo_client
    proto_module
    lua_static
    libprotobuf
)

# 平台特定设置
if(PLATFORM_WINDOWS)
    target_link_libraries(mmo_client ws2_32)
elseif(PLATFORM_LINUX)
    target_link_libraries(mmo_client pthread)
endif()

# 复制lua文件
file(COPY ${CMAKE_SOURCE_DIR}/lua/ DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/lua)

# 复制配置文件
file(COPY ${CMAKE_SOURCE_DIR}/config/ DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/config)