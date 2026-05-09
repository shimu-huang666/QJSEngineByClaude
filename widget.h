#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE

class ScriptApi;

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

private slots:
    // 按钮点击时执行 JS 脚本
    void onRunScript();
    void onRunLesson2();

    // 接收 ScriptApi 的 log 信号，显示到界面
    void onLogMessage(const QString &text);


private:
    Ui::Widget *ui;
    ScriptApi *m_scriptApi;
};

#endif // WIDGET_H
