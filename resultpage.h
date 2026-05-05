#ifndef RESULTPAGE_H
#define RESULTPAGE_H

#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QScrollArea>
#include <QPushButton>

class ResultPage : public QScrollArea
{
    Q_OBJECT
public:
    explicit ResultPage(QWidget *parent = nullptr);

    void setPersonality(const QString &name, const QString &englishName,
                        const QString &comment, const QString &highlight,
                        const QString &imagePath = QString());

signals:
    void restartTest();

private:
    QLabel *titleLabel;
    QLabel *englishLabel;
    QLabel *imagePlaceholder;
    QLabel *highlightLabel;
    QLabel *commentLabel;
    QPushButton *restartButton;
};

#endif // RESULTPAGE_H
