# eb_build

S32K3 MCAL 工程，CMake + Ninja 交叉编译。

## 构建

```bat
build.bat
```

或在 VS Code 中安装 [CMake Tools](https://marketplace.visualstudio.com/items?itemName=ms-vscode.cmake-tools) 扩展，打开工程后选择 preset **default** 并点击 **Build**（配置见 `CMakePresets.json`、`.vscode/settings.json`）。

产物：`build/out/main.elf`、`build/out/main.map`

依赖：CMake、Ninja、S32DS 自带 GCC（路径在 `build.bat` 中配置）。

## 配置

默认参数在 `cmake/project_parameters.cmake`，可用 `-D` 覆盖：

| 变量 | 说明 |
|------|------|
| `PLUGINS_DIR` | RTD 插件目录 |
| `AR_PKG_NAME` | 包名后缀，如 `TS_T40D34M70I1R0` |
| `EXAMPLE_DERIVATIVE` | 芯片型号，如 `S32K344` |
| `LOAD_TO` | `flash` 或 `ram`，选择链接脚本 |
| `MCAL_MODULE_LIST` | 默认从 `config/*.xdm` 文件名推导 |

手动配置示例：

```bat
cmake -S . -B build -G Ninja ^
      -DCMAKE_TOOLCHAIN_FILE=cmake/toolchain-arm-none-eabi-gcc.cmake ^
      -DGCC_DIR=D:/NXP/S32DS.3.6.4/S32DS/build_tools/gcc_v10.2/gcc-10.2-arm32-eabi
cmake --build build
```

## 编译模式

- **无 `generate/`**：只编译 `src/main.c` + Platform 启动代码（当前默认）
- **有 `generate/`**（EB Tresos Generate 后）：自动加入 `config/` 中使能模块的源码及生成代码
