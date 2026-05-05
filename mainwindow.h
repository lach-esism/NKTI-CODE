#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "quizpage.h"
#include "resultpage.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void handleTestFinished(int ei, int sn, int tf, int jp);// 处理测试结束并显示结果的槽函数！

    void handleRestartTest();// 用于处理“再测一次”的槽函数

private:
    QWidget *startPage;
    QuizPage *quizPage;
    ResultPage *resultPage;
};
#endif // MAINWINDOW_H
