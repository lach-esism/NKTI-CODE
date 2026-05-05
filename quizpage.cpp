#include "quizpage.h"
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPropertyAnimation>
#include <QDebug>

QuizPage::QuizPage(QWidget *parent) : QWidget(parent)
{
    setupUI();
    loadQuestions(":/questions.txt");
}

void QuizPage::setupUI()
{
    this->setStyleSheet("background-color: #F6F1FB;");

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setAlignment(Qt::AlignCenter);
    layout->setContentsMargins(60, 40, 60, 40);
    layout->setSpacing(15);

    layout->addStretch(1);

    qLabel = new QLabel("题目加载中...");
    qLabel->setWordWrap(true);
    qLabel->setAlignment(Qt::AlignCenter);
    qLabel->setStyleSheet("font-size: 20px; font-weight: bold; color: #3A2E4D; margin-bottom: 10px;");
    layout->addWidget(qLabel);

    tipLabel = new QLabel("先选择一个选项再继续,小笨蛋");
    tipLabel->setAlignment(Qt::AlignCenter);
    tipLabel->setStyleSheet(R"(
        color: #7A3EB1;
        font-size: 14px;
        font-weight: bold;
        background-color: rgba(94, 43, 151, 0.12);
        padding: 8px;
        border-radius: 8px;
    )");
    tipLabel->hide();
    layout->addWidget(tipLabel);

    radioA = new QRadioButton();
    radioB = new QRadioButton();
    radioC = new QRadioButton();

    QString radioStyle = R"(
        QRadioButton {
            background-color: #FFFFFF;
            color: #3A2E4D;
            border: 1px solid #D8C7EE;
            border-radius: 12px;
            padding: 16px 20px 16px 25px;
            font-size: 16px;
            text-align: left;
        }
        QRadioButton:hover {
            background-color: #F2EAFE;
            border-color: #B997E8;
        }
        QRadioButton::indicator {
            width: 0;
            height: 0;
            background: transparent;
            border: none;
        }
        QRadioButton:checked {
            background-color: #5E2B97;
            color: white;
            border-color: #5E2B97;
            font-weight: bold;
        }
    )";

    radioA->setStyleSheet(radioStyle);
    radioB->setStyleSheet(radioStyle);
    radioC->setStyleSheet(radioStyle);

    btnGroup = new QButtonGroup(this);
    btnGroup->addButton(radioA, 0);
    btnGroup->addButton(radioB, 1);
    btnGroup->addButton(radioC, 2);

    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->setAlignment(Qt::AlignCenter);
    btnLayout->setSpacing(20);

    prevBtn = new QPushButton("上一题");
    prevBtn->setFixedSize(120, 42);
    prevBtn->setStyleSheet(R"(
        QPushButton {
            background-color: #BCA8D9;
            color: white;
            border-radius: 10px;
            font-size: 16px;
        }
        QPushButton:hover {
            background-color: #A58BCB;
        }
        QPushButton:disabled {
            background-color: #E6DCF3;
            color: #B5A9C8;
        }
    )");
    prevBtn->setEnabled(false);

    nextBtn = new QPushButton("下一题");
    nextBtn->setFixedSize(120, 42);
    nextBtn->setStyleSheet(R"(
        QPushButton {
            background-color: #5E2B97;
            color: white;
            border-radius: 10px;
            font-size: 16px;
            font-weight: bold;
        }
        QPushButton:hover {
            background-color: #4B217A;
        }
    )");

    btnLayout->addWidget(prevBtn);
    btnLayout->addWidget(nextBtn);

    layout->addWidget(radioA);
    layout->addWidget(radioB);
    layout->addWidget(radioC);
    layout->addStretch(1);
    layout->addLayout(btnLayout);

    connect(nextBtn, &QPushButton::clicked, this, &QuizPage::showNextQuestion);
    connect(prevBtn, &QPushButton::clicked, this, &QuizPage::showPrevQuestion);
    connect(btnGroup, QOverload<QAbstractButton *>::of(&QButtonGroup::buttonClicked),
            this, &QuizPage::onOptionSelected);
}

void QuizPage::loadQuestions(const QString &filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "错误", "无法加载题目文件 questions.txt");
        return;
    }

    QTextStream in(&file);
    Question q;
    QString line;
    int state = 0;
    int qCount = 0;

    while (!in.atEnd()) {
        line = in.readLine().trimmed();
        if (line.isEmpty()) continue;

        if (line == "---Q---") {
            state = 1;
            if (qCount > 0) {
                q.dimension = (qCount - 1) % 4;
                questionList.append(q);
            }
            q = Question();
            qCount++;
        } else if (line == "---A---") {
            state = 2;
        } else if (line == "---B---") {
            state = 3;
        } else if (line == "---C---") {
            state = 4;
        } else {
            if (state == 1) q.text = line;
            else if (state == 2) q.optA = line;
            else if (state == 3) q.optB = line;
            else if (state == 4) {
                q.optC = line;
                state = 0;
            }
        }
    }

    if (qCount > 0) {
        q.dimension = (qCount - 1) % 4;
        questionList.append(q);
    }

    if (questionList.isEmpty()) {
        QMessageBox::critical(this, "错误", "题目列表为空，请检查 txt 格式");
    } else {
        updateQuestionDisplay();
    }
}

void QuizPage::updateQuestionDisplay()
{
    if (currentIndex >= questionList.size()) {
        calculateAndFinish();
        return;
    }

    const Question q = questionList[currentIndex];
    qLabel->setText(QString("%1 / %2\n\n%3")
                        .arg(currentIndex + 1)
                        .arg(questionList.size())
                        .arg(q.text));
    radioA->setText(q.optA);
    radioB->setText(q.optB);
    radioC->setText(q.optC);

    btnGroup->setExclusive(false);
    radioA->setChecked(false);
    radioB->setChecked(false);
    radioC->setChecked(false);

    if (currentIndex < userAnswers.size()) {
        int savedId = userAnswers[currentIndex];
        if (savedId == 0) radioA->setChecked(true);
        else if (savedId == 1) radioB->setChecked(true);
        else if (savedId == 2) radioC->setChecked(true);
    }
    btnGroup->setExclusive(true);

    tipLabel->hide();
    prevBtn->setEnabled(currentIndex > 0);
    nextBtn->setText(currentIndex == questionList.size() - 1 ? "查看结果" : "下一题");
}

void QuizPage::onOptionSelected(QAbstractButton *button)
{
    int id = btnGroup->id(button);
    while (userAnswers.size() <= currentIndex) {
        userAnswers.append(-1);
    }
    userAnswers[currentIndex] = id;
    tipLabel->hide();
}

void QuizPage::showNextQuestion()
{
    if (currentIndex < questionList.size()) {
        int id = btnGroup->checkedId();
        if (id == -1) {
            tipLabel->show();

            QPropertyAnimation *animation = new QPropertyAnimation(nextBtn, "pos");
            animation->setDuration(200);
            animation->setLoopCount(2);
            animation->setKeyValueAt(0, nextBtn->pos());
            animation->setKeyValueAt(0.25, nextBtn->pos() + QPoint(-5, 0));
            animation->setKeyValueAt(0.75, nextBtn->pos() + QPoint(5, 0));
            animation->setKeyValueAt(1, nextBtn->pos());
            animation->start(QPropertyAnimation::DeleteWhenStopped);
            return;
        }
    }

    currentIndex++;
    updateQuestionDisplay();
}

void QuizPage::showPrevQuestion()
{
    if (currentIndex <= 0) return;
    currentIndex--;
    updateQuestionDisplay();
}

void QuizPage::calculateAndFinish()
{
    int ei = 0;
    int sn = 0;
    int tf = 0;
    int jp = 0;

    for (int i = 0; i < questionList.size() && i < userAnswers.size(); ++i) {
        int id = userAnswers[i];
        int score = 0;

        if (id == 0) score = 2;
        else if (id == 1) score = -2;
        else if (id == 2) score = 0;
        else continue;

        switch (questionList[i].dimension) {
        case 0: ei += score; break;
        case 1: sn += score; break;
        case 2: tf += score; break;
        case 3: jp += score; break;
        }
    }

    emit testFinished(ei, sn, tf, jp);
}

void QuizPage::resetQuiz()
{
    currentIndex = 0;
    scoreEI = 0;
    scoreSN = 0;
    scoreTF = 0;
    scoreJP = 0;
    userAnswers.clear();

    nextBtn->setText("下一题");
    prevBtn->setEnabled(false);

    if (!questionList.isEmpty()) {
        updateQuestionDisplay();
    }
}
