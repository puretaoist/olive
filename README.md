# Olive++ — 一个轻量级 C++ 软件光栅化图形库

> 从 Tsoding 的 [olive.c](https://github.com/tsoding/olive.c) 移植并扩展的 C++ 实现，用于学习和实验像素级图形绘制。

## 特性

- 纯 C++17，仅依赖单头文件第三方库（位于 `thirdparty/`）
- 基于 `std::vector` 的现代内存管理，无需手动 `malloc/free`
- 目前支持绘制基本图形：
  - 填充矩形（`olive_fill_rect`）
  - 直线（`olive_draw_line`，采用bresenham算法）
  - 实心圆（`olive_fill_circle`，支持抗锯齿）
  - 实心三角形（`olive_fill_triangle`，扫描线填充）
- 导出为 PPM / PNG 格式（PNG 由 [stb_image_write.h](https://github.com/nothings/stb) 支持）
- 动画输出：GIF 动图（由 [gif.h](https://github.com/charlietangora/gif-h) 支持），见 `animation.cpp` 示例
- 可选支持 WebAssembly（需 Emscripten），可在浏览器中运行

## 项目结构

```
├── olive.h / olive.cpp    # 库本体（声明与实现分离）
├── example.cpp            # 静态图形示例（PPM 输出）
├── animation.cpp          # GIF 动画示例
├── wasm.cpp               # WASM 版渲染入口
├── thirdparty/            # 第三方单头文件库
│   ├── gif.h              # GIF 编码
│   └── stb_image_write.h  # PNG 编码
└── example/               # 生成的输出文件（已 gitignore）
```

## 快速开始

### 环境要求

- C++17 编译器（GCC、Clang 或 MSVC）
- （可选）Emscripten SDK 用于 WASM 编译

### 构建与运行

1. 克隆仓库：
   ```bash
   git clone https://github.com/puretaoist31/olivepp.git
   cd olivepp
   ```

2. 编译静态示例（输出 PPM 到 `example/`）：
   ```bash
   g++ -std=c++17 example.cpp olive.cpp -o example.exe
   ./example.exe
   ```

3. 编译 GIF 动画示例（输出 `example/anim.gif` 与 `example/last_frame.png`）：
   ```bash
   g++ -O2 -std=c++17 animation.cpp olive.cpp -o animation.exe
   ./animation.exe
   ```

4. VS Code 用户可直接用 `Ctrl+Shift+B` 选择构建任务。