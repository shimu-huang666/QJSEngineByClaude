#include "scriptapi.h"
#include <QDebug>

ScriptApi::ScriptApi(QObject *parent)
    : QObject(parent)
{
}

void ScriptApi::log(QString text)
{
    // 在控制台输出日志
    qDebug() << "[JS Log]" << text;

    // 发出信号，让 Widget 界面也能显示日志
    emit logMessage(text);
}

int ScriptApi::add(int a, int b)
{
    int result = a + b;
    qDebug() << "[JS Add]" << a << "+" << b << "=" << result;
    return result;
}
