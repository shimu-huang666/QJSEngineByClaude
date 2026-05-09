#include "widget.h"
#include "ui_widget.h"
#include "scriptapi.h"

#include <QFile>
#include <QJSEngine>
#include <QJSValue>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    // 初始化 UI（从 .ui 文件加载界面）
    ui->setupUi(this);

    // 创建 ScriptApi 实例，用于暴露给 JS
    m_scriptApi = new ScriptApi(this);

    // 连接 logMessage 信号，将 JS 的日志输出到界面
    connect(m_scriptApi, &ScriptApi::logMessage,
            this, &Widget::onLogMessage);

    // 连接按钮点击信号
    connect(ui->runButton, &QPushButton::clicked,
            this, &Widget::onRunScript);
    connect(ui->lesson2Button, &QPushButton::clicked,
            this, &Widget::onRunLesson2);
}

Widget::~Widget()
{
    delete ui;
}

void Widget::onRunScript()
{
    ui->textEdit->clear();
    ui->textEdit->append(tr("=== 开始执行 JS 脚本 ===\n"));

    // 1. 创建 QJSEngine 实例
    // QJSEngine 是一个独立的 JavaScript 引擎，不依赖 QML，
    // 可以在纯 C++ 项目中执行 JS 代码
    QJSEngine engine;

    // 2. 将 C++ 对象暴露给 JS
    // engine.newQObject() 把 QObject 包装成 JS 可访问的对象
    // 包装后，QObject 的 public slots 会成为 JS 对象的方法
    QJSValue apiObj = engine.newQObject(m_scriptApi);

    // 3. 将包装后的对象设置为 JS 全局变量 "api"
    // 这样在 JS 中就可以直接使用 api.log()、api.add() 等
    engine.globalObject().setProperty("api", apiObj);

    // 4. 读取 script.js 文件
    QFile scriptFile("script.js");
    if (!scriptFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        ui->textEdit->append(tr("错误：无法打开 script.js 文件！"));
        ui->textEdit->append(tr("请确保 script.js 在程序运行目录下。"));
        return;
    }
    QString scriptCode = QString::fromUtf8(scriptFile.readAll());
    scriptFile.close();

    // 5. 执行 JS 代码
    // engine.evaluate() 会解析并执行传入的 JS 字符串
    // 返回值是 JS 表达式的最后一个值（这里应该是 api.add 的结果）
    QJSValue result = engine.evaluate(scriptCode);

    // 6. 检查执行结果
    if (result.isError()) {
        ui->textEdit->append(tr("JS 执行出错：%1").arg(result.toString()));
    } else {
        ui->textEdit->append(tr("\n=== 脚本执行完成 ==="));
        ui->textEdit->append(tr("JS 返回值：%1").arg(result.toString()));
    }
}

void Widget::onLogMessage(const QString &text)
{
    // 将 ScriptApi 的日志显示到文本框
    ui->textEdit->append(tr("[JS] %1").arg(text));
}

void Widget::onRunLesson2()
{
    ui->textEdit->clear();
    ui->textEdit->append(tr("=== Lesson 2: C++ <-> JS 双向数据交互 ===\n"));

    // --- 准备工作：创建引擎，暴露 C++ 对象 ---
    QJSEngine engine;
    QJSValue apiObj = engine.newQObject(m_scriptApi);
    engine.globalObject().setProperty("api", apiObj);

    // --- 读取并执行 lesson2.js ---
    QFile scriptFile("lesson2.js");
    if (!scriptFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        ui->textEdit->append(tr("错误：无法打开 lesson2.js 文件！"));
        return;
    }
    QString scriptCode = QString::fromUtf8(scriptFile.readAll());
    scriptFile.close();

    QJSValue result = engine.evaluate(scriptCode);
    if (result.isError()) {
        ui->textEdit->append(tr("JS 执行出错：%1").arg(result.toString()));
        return;
    }

    // ========================================================
    // 演示 1: C++ 调用 JS 函数 — QJSValue::call()
    // ========================================================
    ui->textEdit->append(tr("--- 演示 1: C++ 调用 JS 函数 ---"));

    // lesson2.js 在全局定义了 greet(name) 函数
    // 通过 engine.globalObject().property() 获取该函数的引用
    QJSValue greetFunc = engine.globalObject().property("greet");

    // isCallable() 检查这个值是不是一个可以调用的函数
    ui->textEdit->append(tr("greet 是否可调用？%1")
        .arg(greetFunc.isCallable() ? "是" : "否"));

    // 用 call() 调用 JS 函数，参数通过 QJSValueList 传入
    QJSValueList greetArgs;
    greetArgs << QString("Qt");
    QJSValue greetResult = greetFunc.call(greetArgs);
    ui->textEdit->append(tr("C++ 调用 greet(\"Qt\") 的返回值: %1")
        .arg(greetResult.toString()));

    // ========================================================
    // 演示 2: C++ 读取 JS 属性 — QJSValue::property()
    // ========================================================
    ui->textEdit->append(tr("\n--- 演示 2: C++ 读取 JS 对象属性 ---"));

    // lesson2.js 在全局定义了 person 对象: { name: "...", age: N, skills: [...] }
    QJSValue person = engine.globalObject().property("person");

    // property() 通过属性名读取值
    QString name = person.property("name").toString();
    int age = person.property("age").toInt();
    ui->textEdit->append(tr("person.name = %1").arg(name));
    ui->textEdit->append(tr("person.age = %1").arg(age));

    // ========================================================
    // 演示 3: QJSValue 类型检查
    // ========================================================
    ui->textEdit->append(tr("\n--- 演示 3: QJSValue 类型检查 ---"));

    QJSValue skillsArray = person.property("skills");

    // 各种 isXxx() 方法检查 JS 值的类型
    ui->textEdit->append(tr("person 是对象？%1")
        .arg(person.isObject() ? "是" : "否"));
    ui->textEdit->append(tr("person.name 是字符串？%1")
        .arg(person.property("name").isString() ? "是" : "否"));
    ui->textEdit->append(tr("person.age 是数字？%1")
        .arg(person.property("age").isNumber() ? "是" : "否"));
    ui->textEdit->append(tr("person.skills 是数组？%1")
        .arg(skillsArray.isArray() ? "是" : "否"));
    ui->textEdit->append(tr("greet 是可调用的？%1")
        .arg(greetFunc.isCallable() ? "是" : "否"));
    ui->textEdit->append(tr("person 是 undefined？%1")
        .arg(person.isUndefined() ? "是" : "否"));

    // ========================================================
    // 演示 4: C++ 遍历 JS 数组
    // ========================================================
    ui->textEdit->append(tr("\n--- 演示 4: C++ 遍历 JS 数组 ---"));

    // QJSValue::property("length") 获取数组长度
    quint32 len = skillsArray.property("length").toUInt();
    ui->textEdit->append(tr("skills 数组长度: %1").arg(len));

    // 用数字索引遍历数组元素
    for (quint32 i = 0; i < len; ++i) {
        QString skill = skillsArray.property(i).toString();
        ui->textEdit->append(tr("  skills[%1] = %2").arg(i).arg(skill));
    }

    // ========================================================
    // 演示 5: C++ 读取 JS 返回的复杂对象
    // ========================================================
    ui->textEdit->append(tr("\n--- 演示 5: C++ 读取 JS 返回的复杂对象 ---"));

    // lesson2.js 定义了 getReport()，返回一个嵌套对象
    QJSValue getReportFunc = engine.globalObject().property("getReport");
    QJSValue report = getReportFunc.call();

    // 读取嵌套属性：report.summary.total
    int total = report.property("summary").property("total").toInt();
    double avg = report.property("summary").property("average").toNumber();
    ui->textEdit->append(tr("report.summary.total = %1").arg(total));
    ui->textEdit->append(tr("report.summary.average = %1").arg(avg));

    // 遍历 report.items 数组，每个元素是一个对象
    QJSValue items = report.property("items");
    quint32 itemCount = items.property("length").toUInt();
    for (quint32 i = 0; i < itemCount; ++i) {
        QJSValue item = items.property(i);
        QString itemName = item.property("name").toString();
        int score = item.property("score").toInt();
        ui->textEdit->append(tr("  items[%1]: name=%2, score=%3")
            .arg(i).arg(itemName).arg(score));
    }

    // ========================================================
    // 演示 6: C++ 创建 JS 数据结构传给 JS
    // ========================================================
    ui->textEdit->append(tr("\n--- 演示 6: C++ 创建 JS 数据结构 ---"));

    // engine.newArray() 创建一个 JS 数组
    QJSValue newArray = engine.newArray(3);
    newArray.setProperty(0, 100);
    newArray.setProperty(1, 200);
    newArray.setProperty(2, 300);

    // engine.newObject() 创建一个 JS 对象
    QJSValue newObject = engine.newObject();
    newObject.setProperty("title", QString("来自 C++ 的数据"));
    newObject.setProperty("values", newArray);

    // 调用 JS 函数 processCppData(data)，让 JS 处理 C++ 创建的数据
    QJSValue processFunc = engine.globalObject().property("processCppData");
    QJSValueList processArgs;
    processArgs << newObject;
    QJSValue processResult = processFunc.call(processArgs);
    ui->textEdit->append(tr("JS 处理 C++ 数据的结果: %1")
        .arg(processResult.toString()));

    ui->textEdit->append(tr("\n=== Lesson 2 执行完成 ==="));
}


