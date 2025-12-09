# 编译和构建说明

## 快速开始

### 1. 环境准备

确保您的系统已安装：
- **GCC编译器**（版本支持C23标准，建议GCC 12+）
- **CMake**（版本3.15或更高）

**检查安装**：
```bash
gcc --version
cmake --version
```

### 2. 编译步骤

#### Linux/macOS:
```bash
# 创建构建目录
mkdir build
cd build

# 生成构建文件
cmake ..

# 编译
make

# 运行程序
./bin/library_management
```

#### Windows (PowerShell):
```powershell
# 创建构建目录
mkdir build
cd build

# 生成构建文件（使用MinGW或Visual Studio）
cmake ..

# 编译
cmake --build .

# 运行程序
.\bin\library_management.exe
```

#### Windows (MinGW):
```bash
# 创建构建目录
mkdir build
cd build

# 生成MinGW Makefiles
cmake -G "MinGW Makefiles" ..

# 编译
mingw32-make

# 运行程序
.\bin\library_management.exe
```

### 3. 清理构建

```bash
# 删除构建目录
rm -rf build    # Linux/macOS
rmdir /s build  # Windows
```

## 内存检测

### 使用Valgrind检测内存泄漏

**Linux/macOS**:
```bash
# 安装Valgrind（如果没有）
# Ubuntu/Debian:
sudo apt-get install valgrind

# macOS (使用Homebrew):
brew install valgrind

# 运行检测
cd build
valgrind --leak-check=full --show-leak-kinds=all ./bin/library_management
```

**Windows**:
Windows下可以使用其他工具如Dr. Memory：
```bash
# 下载Dr. Memory: https://drmemory.org/
# 运行检测
drmemory.exe bin\library_management.exe
```

## 故障排除

### 问题1: GCC不支持C23标准
**错误信息**: 
```
error: ISO C23 standard not supported
```

**解决方法**:
1. 升级GCC到12.0或更高版本
2. 或修改CMakeLists.txt，使用C17标准：
   ```cmake
   set(CMAKE_C_STANDARD 17)
   ```

### 问题2: CMake找不到编译器
**错误信息**:
```
CMake Error: Could not find CMAKE_C_COMPILER
```

**解决方法**:
1. 安装GCC编译器
2. 或在CMake中指定编译器路径：
   ```bash
   cmake -DCMAKE_C_COMPILER=/usr/bin/gcc ..
   ```

### 问题3: 链接错误
**错误信息**:
```
undefined reference to ...
```

**解决方法**:
1. 检查所有源文件是否都已添加到CMakeLists.txt
2. 清理并重新构建：
   ```bash
   rm -rf build
   mkdir build && cd build
   cmake ..
   make
   ```

### 问题4: Windows下编译失败
**解决方法**:
1. 确保安装了MinGW或Visual Studio
2. 使用正确的CMake生成器：
   ```bash
   cmake -G "MinGW Makefiles" ..
   # 或
   cmake -G "Visual Studio 16 2019" ..
   ```

## 开发模式

### 启用调试符号
CMakeLists.txt中已包含`-g`选项，编译后的程序包含调试信息。

### 启用警告
CMakeLists.txt中已包含`-Wall -Wextra`选项，编译时会显示警告信息。

### 性能优化
要启用优化，修改CMakeLists.txt：
```cmake
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -O2")
```

## 运行示例

1. **首次运行**：程序会自动创建`books.json`和`records.bin`文件
2. **添加图书**：选择菜单选项1，输入图书信息
3. **查询图书**：选择菜单选项2、3或4进行查询
4. **借阅图书**：选择菜单选项5，输入ISBN和借阅人
5. **导出数据**：选择菜单选项11-14导出数据

## 测试数据

您可以使用以下测试数据验证系统：

**图书1**:
- ISBN: 978-7-121-12345-6
- 书名: C程序设计语言
- 作者: Kernighan
- 出版社: 清华大学出版社
- 数量: 10

**图书2**:
- ISBN: 978-7-302-23456-7
- 书名: 数据结构与算法
- 作者: 严蔚敏
- 出版社: 清华大学出版社
- 数量: 5
