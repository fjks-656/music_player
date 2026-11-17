# music_player

## 编译环境

- 构建工具 cmake
- 工具链 MSVC
- 第三方库
    - EasyX(MSVC版)
    - HiEasyX

## 编译命令
```
cmake -S . -B ./build -G "Visual Studio 18 2026" -A x64 -DCMAKE_BUILD_TYPE=Debug
cmake --build ./build --config Debug
```
### 可执行文件在./bin/music_player.exe