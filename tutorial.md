# QJSEngine 示例项目 — 逐行讲解

从零开始，一行一行写出这个项目。每个单元包含：
- **这一行写什么**（代码本身）
- **为什么写这一行**（设计动机）
- **这一行做了什么**（运行时行为）

---

## 第 1 步：CMakeLists.txt（项目骨架）

### 第 1 行：声明 CMake 最低版本

```cmake
cmake_minimum_required(VERSION 3.16)
```

**为什么写这行：** Qt 6 要求 CMake 至少 3.16。不写这行，CMake 会报错。

**做了什么：** 告诉 CMake："我的项目需要 CMake 3.16 或更高版本，低于这个版本就别运行了。"

---

### 第 2 行：定义项目

```cmake
project(QJSEngineDemo VERSION 1.0 LANGUAGES CXX)
```

**为什么写这行：** 每个 CMake 项目都需要一个 `project()` 声明。

**做了什么：**
- `QJSEngineDemo` — 项目名称，也是最终生成的可执行文件名
- `VERSION 1.0` — 版本号
- `LANGUAGES CXX` — 使用 C++ 语言

---

### 第 3-5 行：C++ 标准和自动 MOC

```cmake
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
```

**为什么写这行：**
- Qt 6 需要 C++17
- `CMAKE_AUTOMOC ON` 是 Qt 项目的关键——它让 CMake 自动处理 `Q_OBJECT` 宏，否则信号槽机制无法工作

**做了什么：**
- 第 1 行：使用 C++17 标准
- 第 2 行：如果编译器不支持 C++17 就报错
- 第 3 行：自动调用 Qt 的 `moc` 工具，处理所有包含 `Q_OBJECT` 的头文件

---

### 第 6 行：查找 Qt6 模块

```cmake
find_package(Qt6 REQUIRED COMPONENTS Widgets Qml)
```

**为什么写这行：** 我们用到了 `QWidget`（来自 Widgets 模块）和 `QJSEngine`（来自 Qml 模块）。

**做了什么：** 在系统中查找 Qt6 的 Widgets 和 Qml 模块，找不到就报错。找到后，就可以用 `Qt6::Widgets` 和 `Qt6::Qml` 这两个链接目标。

---

### 第 7-11 行：列出源文件

```cmake
add_executable(QJSEngineDemo
    main.cpp
    widget.h widget.cpp
    scriptapi.h scriptapi.cpp
)
```

**为什么写这行：** 告诉 CMake 要编译哪些文件。

**做了什么：** 创建一个名为 `QJSEngineDemo` 的可执行目标，包含这些源文件。注意 `.h` 文件也要列出来（为了让 `AUTOMOC` 能扫描到 `Q_OBJECT` 宏）。

---

### 第 12-15 行：链接 Qt 库

```cmake
target_link_libraries(QJSEngineDemo PRIVATE
    Qt6::Widgets
    Qt6::Qml
)
```

**为什么写这行：** 光有源文件不够，还需要链接 Qt 的库文件。

**做了什么：** 把 `Qt6::Widgets` 和 `Qt6::Qml` 链接到我们的可执行文件。`PRIVATE` 表示这些库只给当前目标用，不传递给其他依赖者。

---

### 第 16-22 行：自动拷贝 script.js

```cmake
set(SCRIPT_FILE "${CMAKE_CURRENT_SOURCE_DIR}/script.js")
add_custom_command(TARGET QJSEngineDemo POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${SCRIPT_FILE}"
        "$<TARGET_FILE_DIR:QJSEngineDemo>/script.js"
    COMMENT "Copying script.js to build directory"
)
```

**为什么写这行：** `script.js` 是运行时才需要的文件，不会被编译。但它必须和 `.exe` 在同一目录，否则程序找不到它。

**做了什么：** 每次构建完成后，自动把 `script.js` 拷贝到 `build` 目录中 `.exe` 所在的位置。

---

## 第 2 步：scriptapi.h（暴露给 JS 的 C++ 类 - 头文件）

### 第 1-2 行：头文件保护

```cpp
#ifndef SCRIPTAPI_H
#define SCRIPTAPI_H
```

**为什么写这行：** 防止头文件被多次包含时重复定义。这是 C++ 的标准做法。

---

### 第 3-4 行：包含依赖

```cpp
#include <QObject>
#include <QString>
```

**为什么写这行：**
- `QObject` — 我们的类要继承它
- `QString` — `log()` 方法的参数类型

---

### 第 5-7 行：类声明

```cpp
class ScriptApi : public QObject
{
    Q_OBJECT
```

**为什么写这行：**
- 继承 `QObject` 是**必须的**——只有 `QObject` 的子类才能被 `engine.newQObject()` 包装
- `Q_OBJECT` 宏是**必须的**——它让 Qt 的元对象系统识别这个类，使信号槽和 JS 绑定能工作

---

### 第 8-10 行：构造函数

```cpp
public:
    explicit ScriptApi(QObject *parent = nullptr);
```

**为什么写这行：** 标准的 Qt 类构造函数。`explicit` 防止隐式转换，`parent` 参数用于 Qt 的父子内存管理。

---

### 第 11-16 行：public slots

```cpp
public slots:
    void log(QString text);
    int add(int a, int b);
```

**为什么写这行：** 这是**最关键的部分**——只有 `public slots` 才能被 JS 调用。普通的 `public` 方法不行。

**做了什么：**
- `log()` — JS 调用 `api.log("hello")`，没有返回值
- `add()` — JS 调用 `api.add(10, 20)`，返回 `int`，这个值会传回 JS

---

### 第 17-19 行：signals

```cpp
signals:
    void logMessage(const QString &text);
```

**为什么写这行：** `log()` 被 JS 调用时，我们需要通知界面显示日志。通过信号槽机制，`ScriptApi` 不需要知道 `Widget` 的存在。

---

### 第 20-21 行：结束

```cpp
};

#endif // SCRIPTAPI_H
```

---

## 第 3 步：scriptapi.cpp（实现文件）

### 头文件和构造函数

```cpp
#include "scriptapi.h"
#include <QDebug>

ScriptApi::ScriptApi(QObject *parent)
    : QObject(parent)
{
}
```

**为什么写这行：** 调用父类 `QObject` 的构造函数，传入 `parent`。空函数体——不需要额外初始化。

---

### log() 实现

```cpp
void ScriptApi::log(QString text)
{
    qDebug() << "[JS Log]" << text;
    emit logMessage(text);
}
```

**做了什么：**
1. `qDebug()` — 在控制台输出，方便调试
2. `emit logMessage(text)` — 发出信号，`Widget` 会接收这个信号并显示到界面

---

### add() 实现

```cpp
int ScriptApi::add(int a, int b)
{
    int result = a + b;
    qDebug() << "[JS Add]" << a << "+" << b << "=" << result;
    return result;
}
```

**做了什么：** 计算 `a + b`，打印日志，返回结果。返回值会自动传回 JS——这就是为什么 slot 的返回类型很重要。

---

## 第 4 步：widget.h（主界面 - 头文件）

### 前向声明

```cpp
#include <QWidget>

class QTextEdit;
class QPushButton;
class ScriptApi;
```

**为什么写这行：** 只在头文件中使用指针，不需要完整定义，前向声明就够了。这样可以减少头文件依赖。

---

### 类声明

```cpp
class Widget : public QWidget
{
    Q_OBJECT
```

**为什么继承 QWidget：** `QWidget` 是 Qt 所有界面元素的基类。继承它就能创建窗口。

---

### 成员变量

```cpp
private:
    QTextEdit *m_textEdit;
    QPushButton *m_button;
    ScriptApi *m_scriptApi;
```

**为什么用指针：** Qt 的对象树管理——这些对象会自动被 `Widget` 的析构函数释放（因为设置了 `parent`）。

---

### slots

```cpp
private slots:
    void onRunScript();
    void onLogMessage(const QString &text);
```

**为什么写这行：**
- `onRunScript()` — 按钮点击时执行
- `onLogMessage()` — 接收 `ScriptApi` 的 `logMessage` 信号

---

## 第 5 步：widget.cpp（核心实现）

### 头文件

```cpp
#include "widget.h"
#include "scriptapi.h"

#include <QVBoxLayout>
#include <QPushButton>
#include <QTextEdit>
#include <QFile>
#include <QJSEngine>
#include <QJSValue>
```

**为什么包含这些头文件：**
- `QJSEngine` — JS 引擎
- `QJSValue` — JS 值的包装类
- `QFile` — 读取 script.js
- `QVBoxLayout` — 垂直布局

---

### 构造函数：创建 ScriptApi 并连接信号

```cpp
Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    m_scriptApi = new ScriptApi(this);
    connect(m_scriptApi, &ScriptApi::logMessage,
            this, &Widget::onLogMessage);
```

**做了什么：**
1. 创建 `ScriptApi` 实例，`this` 作为父对象（自动管理内存）
2. 连接信号：当 `ScriptApi` 发出 `logMessage` 时，调用 `Widget::onLogMessage`

---

### 构造函数：创建界面

```cpp
    m_button = new QPushButton(tr("运行 script.js"));
    m_textEdit = new QTextEdit;
    m_textEdit->setReadOnly(true);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(m_button);
    layout->addWidget(m_textEdit);

    connect(m_button, &QPushButton::clicked,
            this, &Widget::onRunScript);

    setWindowTitle(tr("QJSEngine 示例 - C++ 调用 JS 脚本"));
    resize(500, 350);
}
```

**做了什么：** 创建按钮和文本框，垂直排列，连接按钮的 `clicked` 信号到 `onRunScript`。

---

### onRunScript() — 核心 4 步（重点！）

#### 准备工作

```cpp
void Widget::onRunScript()
{
    m_textEdit->clear();
    m_textEdit->append(tr("=== 开始执行 JS 脚本 ===\n"));
```

**做了什么：** 清空文本框，显示开始信息。

---

#### 第 1 步：创建 QJSEngine

```cpp
    QJSEngine engine;
```

**为什么写这行：** `QJSEngine` 是一个独立的 JavaScript 引擎。它不依赖 QML，可以在纯 C++ 项目中使用。每次点击按钮都创建一个新的引擎实例，这样每次执行都是干净的状态。

---

#### 第 2 步：包装 C++ 对象

```cpp
    QJSValue apiObj = engine.newQObject(m_scriptApi);
```

**为什么写这行：** 这是**暴露 C++ 对象给 JS 的关键**。

**做了什么：** `newQObject()` 把 `m_scriptApi`（一个 C++ QObject）包装成一个 JS 对象。包装后，`ScriptApi` 的所有 `public slots` 会自动变成这个 JS 对象的方法。

---

#### 第 3 步：注册为全局变量

```cpp
    engine.globalObject().setProperty("api", apiObj);
```

**为什么写这行：** 如果不注册，JS 代码里就无法访问这个对象。

**做了什么：** 把包装后的 JS 对象设置为引擎全局作用域中的变量 `api`。这样 JS 里写 `api.log(...)` 就能调用到 C++ 的 `ScriptApi::log()`。

---

#### 第 4 步：读取并执行 JS

```cpp
    QFile scriptFile("script.js");
    if (!scriptFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        m_textEdit->append(tr("错误：无法打开 script.js 文件！"));
        return;
    }
    QString scriptCode = QString::fromUtf8(scriptFile.readAll());
    scriptFile.close();

    QJSValue result = engine.evaluate(scriptCode);
```

**做了什么：**
1. 打开 `script.js` 文件（和 .exe 同目录）
2. 读取全部内容为字符串
3. `engine.evaluate()` 解析并执行这个 JS 字符串
4. 返回值是 JS 中最后一个表达式的值（即 `result;` 那一行）

---

#### 显示结果

```cpp
    if (result.isError()) {
        m_textEdit->append(tr("JS 执行出错：%1").arg(result.toString()));
    } else {
        m_textEdit->append(tr("\n=== 脚本执行完成 ==="));
        m_textEdit->append(tr("JS 返回值：%1").arg(result.toString()));
    }
}
```

**做了什么：** 如果 JS 执行出错，显示错误信息；否则显示返回值。

---

### onLogMessage() — 接收日志

```cpp
void Widget::onLogMessage(const QString &text)
{
    m_textEdit->append(tr("[JS] %1").arg(text));
}
```

**做了什么：** 当 JS 调用 `api.log("...")` 时，`ScriptApi` 发出 `logMessage` 信号，这里接收并显示到文本框。

---

## 第 6 步：main.cpp（程序入口）

```cpp
#include "widget.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    Widget w;
    w.show();
    return a.exec();
}
```

**逐行解释：**
1. `#include "widget.h"` — 包含我们的 Widget 类
2. `#include <QApplication>` — Qt 应用程序类，管理事件循环
3. `QApplication a(argc, argv)` — 创建应用实例，处理命令行参数
4. `Widget w` — 创建我们的窗口
5. `w.show()` — 显示窗口
6. `return a.exec()` — 进入事件循环，程序在此等待用户操作

---

## 第 7 步：script.js（JS 脚本）

```js
api.log("JS 脚本开始执行");

let result = api.add(10, 20);

api.log("计算完成，10 + 20 = " + result);

result;
```

**逐行解释：**
1. `api.log(...)` — 调用 C++ 的 `ScriptApi::log()`，参数是字符串
2. `let result = api.add(10, 20)` — 调用 C++ 的 `ScriptApi::add(10, 20)`，返回值 30 存入 `result`
3. `api.log(...)` — 再次调用 `log()`，拼接字符串显示结果
4. `result;` — JS 的最后一个表达式，`engine.evaluate()` 会返回这个值（30）

---

## 运行说明

### 如何运行

1. 用 Qt Creator 打开 `CMakeLists.txt`
2. 点击构建运行按钮
3. `script.js` 会自动拷贝到构建目录

### script.js 放在哪里

必须和可执行文件（`.exe`）在同一目录。CMakeLists.txt 中的 `add_custom_command` 会自动完成拷贝。

### 如果 script.js 没有被找到

程序会显示："错误：无法打开 script.js 文件！请确保 script.js 在程序运行目录下。"

在 Qt Creator 中，如果自动拷贝没有生效，手动把 `script.js` 复制到构建目录（如 `build/Qt_6_11_MinGW-Debug/`）。

### 预期效果

点击"运行 script.js"按钮后，文本框显示：

```
=== 开始执行 JS 脚本 ===

[JS] JS 脚本开始执行
[JS] 计算完成，10 + 20 = 30

=== 脚本执行完成 ===
JS 返回值：30
```

---

## 核心思想

- **C++ 提供稳定能力**：`ScriptApi` 的 `log()` 和 `add()` 是稳定的 C++ 代码
- **JS 编写可变逻辑**：`script.js` 中的业务逻辑可以随时修改
- **无需重新编译**：修改 `script.js` 后，直接点击按钮即可看到新效果
