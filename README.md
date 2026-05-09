# QJSEngineByClaude

基于 Qt 6 QJSEngine 的示例项目，演示 C++ 调用 JS 脚本并暴露 QObject 给 JS。

## 功能说明

- Widget 界面上有一个按钮和一个文本框
- 点击按钮后，C++ 加载并执行 script.js
- C++ 暴露 ScriptApi 对象给 JS，提供 `log()` 和 `add()` 方法
- JS 中调用 C++ 方法，结果显示到界面

## 核心思想

- **C++ 提供稳定能力**：ScriptApi 的 log() 和 add() 是稳定的 C++ 代码
- **JS 编写可变逻辑**：script.js 中的业务逻辑可以随时修改
- **无需重新编译**：修改 script.js 后，直接点击按钮即可看到新效果

## 如何运行

1. 用 Qt Creator 打开 CMakeLists.txt
2. 点击构建运行
3. script.js 会自动拷贝到构建目录

## 详细教程

参见 [tutorial.md](tutorial.md) 获取逐行讲解。

<!-- AUTO-GENERATED -->
## 项目文件

```
.gitignore
.qtcreator/CMakeLists.txt.user
CMakeLists.txt
lesson2.js
main.cpp
script.js
scriptapi.cpp
scriptapi.h
tutorial.md
widget.cpp
widget.h
widget.ui
```
<!-- /AUTO-GENERATED -->
