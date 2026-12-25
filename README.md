# GAMES101 图形学实验

使用 C++17、Eigen 和 CMake 完成的个人课程练习。

## [Lab 0 · 二维点的齐次变换](Lab0/main.cpp)

将点 `(2, 1)` 绕原点逆时针旋转 45°，再平移 `(1, 2)`。程序分别输出单独旋转、单独平移和组合变换的结果，便于对照检查。[课程作业说明（第 8 页）](https://games-cn.org/wp-content/uploads/2023/10/pa0.pdf#page=8)

| 对原始点执行的变换 | 齐次坐标（近似值） |
| --- | --- |
| 单独旋转 | `(0.707107, 2.12132, 1)` |
| 单独平移 | `(3, 3, 1)` |
| 先旋转再平移 | `(1.70711, 4.12132, 1)` |

代码使用列向量。`R1` 表示旋转，`R2` 表示平移，因此组合写作 `R2 * (R1 * p)`。调用 `std::sin` 和 `std::cos` 前先将角度换算为弧度。

## 构建与运行

需要 CMake 3.15 或更高版本、支持 C++17 的编译器和 Eigen 头文件。已在 Windows、Visual Studio 2022 和 Eigen 3.4.0 下验证。Eigen 单独安装，无需链接额外的二进制库。

在仓库根目录运行以下命令。若 Eigen 位于非标准目录，配置时追加 `-DEIGEN3_INCLUDE_DIR="路径"`，该目录下应能找到 `Eigen/Dense`。

### Windows · Visual Studio 2022

```powershell
cmake -S Lab0 -B build0 -G "Visual Studio 17 2022" -A x64
cmake --build build0 --config Release --target Transformation
.\build0\Release\Transformation.exe
```

### Linux · 单配置生成器

```sh
cmake -S Lab0 -B build0 -DCMAKE_BUILD_TYPE=Release
cmake --build build0 --target Transformation
./build0/Transformation
```
