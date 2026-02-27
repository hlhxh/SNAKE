# SnakeGame (新手说明 / Beginner Notes)

这个项目是一个基于 Windows 控制台的 C 语言贪吃蛇小游戏。  
This project is a C Snake game running in the Windows console.

## 目录说明 / Project Structure

- `src/main.c`：程序入口，负责初始化和启动主循环。  
  Entry point, initializes state and starts the main loop.
- `src/snake.c`：游戏核心逻辑（渲染、移动、碰撞、计分）。  
  Core gameplay logic (rendering, movement, collision, scoring).
- `include/snake.h`：共享结构体、全局变量声明、函数声明。  
  Shared structs, global declarations, and function declarations.
- `CmakeLists.txt`：CMake 构建配置。  
  CMake build configuration.

## 构建步骤 / Build Steps

```bash
# 1) 进入项目根目录（这一层需要有 CmakeLists.txt）
# 1) Enter project root (must contain CmakeLists.txt)
cd SNAKE

# 2) 创建构建目录（将编译产物与源码分离）
# 2) Create build directory (separate build artifacts from source)
mkdir build

# 3) 进入构建目录
# 3) Enter build directory
cd build

# 4) 生成构建系统文件
# 4) Configure project
cmake ..

# 5) 编译
# 5) Build
cmake --build .
```

## 运行方式 / Run

```bash
./snake_game.exe
```

也可以在 Windows 资源管理器中双击 `snake_game.exe`。  
You can also double-click `snake_game.exe` in Windows Explorer.

## 常见问题 / Common Issues

- 若报 `snake.h not found`，通常是 include 路径未正确配置。  
  If `snake.h not found` appears, include path is usually misconfigured.
- 推荐通过 CMake 打开项目，clangd/IntelliSense 更容易读取正确参数。  
  Opening via CMake helps clangd/IntelliSense pick correct compile flags.
- `snake.h` 只做 `extern` 声明；全局变量定义放在 `snake.c`。  
  Keep only `extern` declarations in `snake.h`; define globals in `snake.c`.
