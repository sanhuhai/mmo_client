# MMO Client

## 项目简介

这是一个基于C++和Lua的MMO游戏客户端项目，支持Windows和Linux平台。

## 功能特性

- 使用Protobuf 3进行网络通信
- 使用Lua作为脚本语言
- 基于Asio的网络库
- 跨平台支持（Windows/Linux）
- 模块化设计

## 目录结构

```
mmo_client/
├── include/          # 头文件
├── src/              # 源代码
├── proto/            # Protocol Buffers文件
├── third_party/      # 第三方库
├── lua/              # Lua脚本
├── config/           # 配置文件
├── CMakeLists.txt    # CMake配置
└── README.md         # 说明文档
```

## 构建方法

### Windows

```bash
mkdir build
cd build
cmake -G "Visual Studio 17 2022" -A x64 ..
cmake --build . --config Release
```

### Linux

```bash
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

## 运行方法

1. 确保服务器已启动
2. 运行客户端可执行文件

```bash
# Windows
build/bin/Release/mmo_client.exe

# Linux
./build/bin/mmo_client
```

## 依赖库

- Lua 5.4
- Protocol Buffers 3
- Asio
- LuaBridge3

## 注意事项

- 客户端默认连接到127.0.0.1:8080
- 可以在config/client.ini中修改服务器地址和端口
- 确保服务器和客户端使用相同的Protocol Buffers定义