#include "resultpage.h"
#include <QFont>
#include <QPixmap>
#include <QSizePolicy>
#include <QDebug>

ResultPage::ResultPage(QWidget *parent) : QScrollArea(parent)
{
    this->setWidgetResizable(true);
    this->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    this->setStyleSheet("border: none; background-color: #F6F1FB;");

    QWidget *contentWidget = new QWidget();

    QVBoxLayout *mainLayout = new QVBoxLayout(contentWidget);
    mainLayout->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
    mainLayout->setContentsMargins(40, 40, 40, 40);
    mainLayout->setSpacing(25);

    titleLabel = new QLabel("人格名称");
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("color: #5E2B97; font-size: 46px; font-weight: 800; font-family: 'Microsoft YaHei';");
    titleLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);

    englishLabel = new QLabel("PERSONALITY");
    englishLabel->setAlignment(Qt::AlignCenter);
    englishLabel->setStyleSheet("color: #9B7AC6; font-size: 26px; font-weight: 600; letter-spacing: 4px; font-family: 'Arial';");

    imagePlaceholder = new QLabel();
    imagePlaceholder->setAlignment(Qt::AlignCenter);
    imagePlaceholder->setFixedSize(320, 320);
    imagePlaceholder->setStyleSheet(R"(
        background-color: #FFFFFF;
        border-radius: 20px;
        border: 2px dashed #D8C7EE;
        color: #7A5AA6;
        font-size: 16px;
    )");
    imagePlaceholder->setText("人格图片\n(待加载)");
    imagePlaceholder->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

    highlightLabel = new QLabel("「这里是粗体概括的评语。」");
    highlightLabel->setAlignment(Qt::AlignCenter);
    highlightLabel->setWordWrap(true);
    highlightLabel->setStyleSheet("color: #3A2E4D; font-size: 20px; font-weight: 800; font-family: 'Microsoft YaHei';");
    highlightLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);

    commentLabel = new QLabel("这里是详细的评语内容...");
    commentLabel->setAlignment(Qt::AlignCenter);
    commentLabel->setWordWrap(true);
    commentLabel->setStyleSheet("color: #5B4A72; font-size: 16px; font-family: 'Microsoft YaHei';");
    commentLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);

    restartButton = new QPushButton("再测一次");
    restartButton->setFixedSize(150, 45);
    restartButton->setStyleSheet(R"(
        QPushButton {
            background-color: #5E2B97;
            color: white;
            border-radius: 22px;
            font-size: 18px;
            font-weight: bold;
        }
        QPushButton:hover {
            background-color: #4B217A;
        }
    )");
    restartButton->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

    connect(restartButton, &QPushButton::clicked, this, &ResultPage::restartTest);

    mainLayout->addWidget(titleLabel);
    mainLayout->addWidget(englishLabel);
    mainLayout->addWidget(imagePlaceholder, 0, Qt::AlignHCenter);
    mainLayout->addWidget(highlightLabel);
    mainLayout->addWidget(commentLabel);
    mainLayout->addSpacing(30);
    mainLayout->addWidget(restartButton, 0, Qt::AlignHCenter);

    this->setWidget(contentWidget);
}

void ResultPage::setPersonality(const QString &name, const QString &englishName,
                                const QString &comment, const QString &highlight,
                                const QString &imagePath)
{
    titleLabel->setText(name);
    englishLabel->setText(englishName);
    commentLabel->setText(comment);
    highlightLabel->setText("「" + highlight + "」");

    imagePlaceholder->clear();
    imagePlaceholder->setPixmap(QPixmap());

    QPixmap pixmap(imagePath);
    if (!imagePath.isEmpty() && !pixmap.isNull()) {
        pixmap = pixmap.scaled(300, 300, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        imagePlaceholder->setPixmap(pixmap);
        imagePlaceholder->setStyleSheet(R"(
            background-color: #FFFFFF;
            border-radius: 20px;
            border: 2px solid #D8C7EE;
            padding: 5px;
        )");
        imagePlaceholder->setAlignment(Qt::AlignCenter);
        qDebug() << "成功加载人格图片：" << imagePath;
    } else {
        qDebug() << "警告：无法加载图片：" << imagePath;
        imagePlaceholder->setText("人格图片\n(加载失败)");
        imagePlaceholder->setStyleSheet(R"(
            background-color: #F8F3FD;
            border-radius: 20px;
            border: 2px dashed #CDB6EA;
            color: #7A5AA6;
            font-size: 16px;
        )");
    }
}