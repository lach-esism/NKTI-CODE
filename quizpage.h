#ifndef QUIZPAGE_H
#define QUIZPAGE_H

#include <QWidget>
#include <QLabel>
#include <QRadioButton>
#include <QPushButton>
#include <QButtonGroup>
#include <QList>
#include <QFile>
#include <QTextStream>
#include <QAbstractButton>


struct Question {
    QString text;
    QString optA;
    QString optB;
    QString optC;
    int dimension; // 0=EI, 1=SN, 2=TF, 3=JP
};

class QuizPage : public QWidget
{
    Q_OBJECT
public:
    explicit QuizPage(QWidget *parent = nullptr);
    void loadQuestions(const QString &filePath);
    void resetQuiz();

signals:
    void testFinished(int ei, int sn, int tf, int jp);

private slots:
    void showNextQuestion();
    void showPrevQuestion();
    void onOptionSelected(QAbstractButton *button);

private:
    void setupUI();
    void updateQuestionDisplay();
    void calculateAndFinish();

    QLabel *qLabel;
    QRadioButton *radioA;
    QRadioButton *radioB;
    QRadioButton *radioC;
    QPushButton *nextBtn;
    QPushButton *prevBtn;
    QButtonGroup *btnGroup;
    QLabel *tipLabel;

    // Data
    QList<Question> questionList;
    QList<int> userAnswers; // 记录每一题的选择
    int currentIndex = 0;

    // Scores
    int scoreEI = 0;
    int scoreSN = 0;
    int scoreTF = 0;
    int scoreJP = 0;
};

#endif // QUIZPAGE_H
