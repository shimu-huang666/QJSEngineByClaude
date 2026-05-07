#ifndef SCRIPTAPI_H
#define SCRIPTAPI_H

#include <QObject>
#include <QString>

// ScriptApi: 暴露给 JS 脚本调用的 C++ 对象
// 继承自 QObject 以支持 Qt 的元对象系统，使 JS 能够调用其 slots
class ScriptApi : public QObject
{
    Q_OBJECT

public:
    explicit ScriptApi(QObject *parent = nullptr);

    // public slots 可以被 JS 直接调用
public slots:
    // 输出日志，JS 中调用 api.log("消息")
    void log(QString text);

    // 两数相加，JS 中调用 api.add(10, 20)，返回值会传回 JS
    int add(int a, int b);

signals:
    // 当 log() 被调用时，发出此信号，Widget 可以连接它来显示日志
    void logMessage(const QString &text);
};

#endif // SCRIPTAPI_H
