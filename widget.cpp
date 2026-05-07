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
