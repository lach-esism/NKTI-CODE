#include "mainwindow.h"
#include <QStackedWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QGraphicsDropShadowEffect>
#include <QDebug>

namespace {

struct PersonalityData {
    QString name;
    QString enName;
    QString highlight;
    QString comment;
    QString imageFile;
};

PersonalityData buildPersonalityData(const QString &code, int tf)
{
    PersonalityData data;
    data.name = "津南迷路新生";
    data.enName = "LOST-FRESHMAN";
    data.highlight = "请问……二主楼怎么走？我已经绕了三圈了。";
    data.comment = "你还在探索这个庞大的校园，一切都显得那么新鲜又陌生。别急，慢慢走，总有一天你会成为这里的传说。";
    data.imageFile = "UNKNOWN.jpg";

    if (code == "INTJ") {
        data.name = "新开湖水怪";
        data.enName = "LAKE-MONSTER";
        data.highlight = "别惹我，我在水底潜伏了几十年了。";
        data.comment = "你就像传说中湖底的神秘生物，平时深居简出，总是冷冷地观察着岸上的人类。你拥有深邃的智慧和极强的独立性，虽然看起来有点阴郁，但其实只是喜欢独处，享受那份不被打扰的宁静。";
        data.imageFile = "INTJ.jpg";
    }
    else if (code == "INTP") {
        data.name = "省身楼游魂";
        data.enName = "MATH-GHOST";
        data.highlight = "肉体已枯竭，灵魂在算微积分。";
        data.comment = "你常年游荡在数学楼的走廊里，面色苍白，眼神空洞。你脑子里装满了奇思妙想和未解之谜，对现实世界漠不关心。大家都怕碰到你，因为你一开口就是听不懂的高深理论。";
        data.imageFile = "INTP.jpg";
    }
    else if (code == "ENTJ") {
        data.name = "老校长本苓";
        data.enName = "FOUNDER-NK";
        data.highlight = "你是南开人吗？你的中国呢？";
        data.comment = "你天生就是当校长的料，气场两米八。你有宏大的愿景，极强的执行力，为了集体的利益可以鞠躬尽瘁。在你面前，没人敢偷懒，因为你的眼神能看穿一切懈怠。";
        data.imageFile = "ENTJ.jpg";
    }
    else if (code == "ENTP") {
        data.name = "二主楼辩论队";
        data.enName = "DEBATER-ZHU";
        data.highlight = "你说的不对，我有三个反驳点和五个逻辑漏洞。";
        data.comment = "你思维敏捷，嘴巴比脑子转得还快。你喜欢挑战权威，喜欢在逻辑的边缘疯狂试探。对你来说，吃饭睡觉都是为了抬杠，真理越辩越明。";
        data.imageFile = "ENTP.jpg";
    }
    else if (code == "INFJ") {
        if (tf <= -6) {
            data.name = "联大碑的倒影";
            data.enName = "SLM-GHOST";
            data.highlight = "允公允能？我只是静静地站在这里而已。";
            data.comment = "你像那座见证了历史的石碑倒影，深沉、厚重且充满哲学气息。你不需要说话，往那一站，周围浮躁的空气就会瞬间凝固。大家在你面前都不敢大声喧哗，生怕惊扰了历史的尘埃。你承载着南开的过去，是沉默的守护者。";
            data.imageFile = "INFJ1.jpg";
        } else {
            data.name = "木斋馆守夜人";
            data.enName = "LIB-WATCHER";
            data.highlight = "书页翻动的声音，是历史的心跳。";
            data.comment = "你像老图书馆里的守望者，内心丰富而深沉。你有着超越年龄的成熟和洞察力，总是默默守护着心中的理想主义。你不需要太多朋友，懂你的人自然懂。你在知识的迷宫里独行，享受着无人打扰的清冷。";
            data.imageFile = "INFJ2.jpg";
        }
    }
    else if (code == "INFP") {
        data.name = "海棠花下客";
        data.enName = "FLOWER-DREAM";
        data.highlight = "春天很短，还好有你在看花。";
        data.comment = "你温柔、敏感，像四月的海棠花一样美好。你活在自己的小世界里，对美有着天然的感知力。虽然看起来柔弱，但你内心有着坚定的信念和对美好的执着。";
        data.imageFile = "INFP.jpg";
    }
    else if (code == "ENFJ") {
        data.name = "总理雕像";
        data.enName = "ZEL-SC";
        data.highlight = "为中华之崛起而读书……还有，天冷了记得穿秋裤。";
        data.comment = "你像屹立在主楼前的雕像，永远西装笔挺，永远目光如炬。你的存在本身就是一种巨大的压力，让每一个路过想偷懒的灵魂感到瑟瑟发抖。你不是在监视谁，但每个人都觉得你在看着自己。";
        data.imageFile = "ENFJ.jpg";
    }
    else if (code == "ENFP") {
        data.name = "津南妖风（和雷阵雨）";
        data.enName = "WIND-RAIN-JINNAN";
        data.highlight = "只要我跑得够快，发型就追不上我！";
        data.comment = "你就像津南校区那著名的妖风和雷阵雨，来无影去无踪，让人捉摸不透。你充满活力，脑洞大开，总是带来意想不到的惊喜。你讨厌束缚，追求绝对的自由。";
        data.imageFile = "ENFP.jpg";
    }
    else if (code == "ISTJ") {
        data.name = "教务处铁面判官";
        data.enName = "ADMIN-JUDGE";
        data.highlight = "系统显示不行，那就是不行，我也没办法。";
        data.comment = "你严谨、务实，是学校运转的基石。你尊重规则，讲究流程，虽然有时候显得有点不近人情，像个没有感情的盖章机器，但你知道这是维持秩序的必要手段。靠谱是你最大的标签。";
        data.imageFile = "ISTJ.jpg";
    }
    else if (code == "ISFJ") {
        data.name = "宿舍楼管大爷";
        data.enName = "DORM-UNCLE";
        data.highlight = "这么晚才回来？下次注意啊，快上去吧。";
        data.comment = "你温和、负责，总是默默地守护着大家的安全。你记得住每一个住户的习惯，虽然嘴上会唠叨几句，但心里其实很关心每一个人。你是大家最信赖的后盾。";
        data.imageFile = "ISFJ.jpg";
    }
    else if (code == "ESTJ") {
        data.name = "理科食堂手抖阿姨";
        data.enName = "SHAKY-HAND";
        data.highlight = "肉？什么肉？我这勺子里全是土豆！";
        data.comment = "你雷厉风行，效率至上。在高峰期，你就是战场上的指挥官。虽然你的手偶尔会不受控制地剧烈抖动，但这并不影响你喂饱几千名学子的伟业。实用主义者的典范。";
        data.imageFile = "ESTJ.jpg";
    }
    else if (code == "ESFJ") {
        data.name = "西南村烧烤摊主";
        data.enName = "BBQ-BOSS";
        data.highlight = "老弟/老妹儿，再来两串大腰子？";
        data.comment = "你热情好客，充满了市井烟火气。你记得住熟客的口味，喜欢和大家打成一片。只要有你在，场子就不会冷。你是那个能治愈深夜饥饿灵魂的温暖存在。";
        data.imageFile = "ESFJ.jpg";
    }
    else if (code == "ISTP") {
        data.name = "实验室爆炸狂魔";
        data.enName = "LAB-BOMBER";
        data.highlight = "别问，问就是在做实验，刚才冒烟是正常的。";
        data.comment = "你话不多，但动手能力极强。面对复杂的仪器，你总能找到问题的症结，或者直接把它弄坏。你喜欢独来独往，享受解决问题的瞬间快感，是典型的实干派技术流。";
        data.imageFile = "ISTP.jpg";
    }
    else if (code == "ISFP") {
        data.name = "马蹄湖野鸭（和它的鸭屎）";
        data.enName = "DUCK-POOP";
        data.highlight = "嘎嘎嘎！（翻译：莫挨老子，小心我拉你身上）";
        data.comment = "你优雅、随性，喜欢在湖边散步。你不在乎别人的眼光，只想按照自己的节奏生活。虽然看起来呆萌，但如果有人侵犯了你的领地，你会毫不犹豫地用生化武器攻击对方。";
        data.imageFile = "ISFP.jpg";
    }
    else if (code == "ESTP") {
        data.name = "西门外卖骑手";
        data.enName = "DELIVERY-KING";
        data.highlight = "这单要超时了！借过借过！命给你！";
        data.comment = "你行动力爆表，总是在路上奔波。你懂得享受生活，也敢于冒险。你反应灵敏，擅长应对各种突发状况，是校园里最充满活力的风景线。";
        data.imageFile = "ESTP.jpg";
    }
    else if (code == "ESFP") {
        data.name = "八里台招新狂人";
        data.enName = "CLUB-WAR";
        data.highlight = "同学！了解一下！我们有免费周边哦！填个表送气球！";
        data.comment = "你是人群中的焦点，热情洋溢，哪里有热闹哪里就有你。你讨厌枯燥的理论，喜欢通过实践和互动来感受世界。只要有你在，大学生活绝对不会无聊。";
        data.imageFile = "ESFP.jpg";
    }

    return data;
}

} // namespace

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    qDebug() << ">>> MainWindow 初始化开始...";

    QStackedWidget *stackedWidget = new QStackedWidget(this);
    this->setCentralWidget(stackedWidget);

    startPage = new QWidget();
    startPage->setStyleSheet("background-color: #F6F1FB;");

    QVBoxLayout *startLayout = new QVBoxLayout(startPage);
    startLayout->setAlignment(Qt::AlignCenter);
    startLayout->setContentsMargins(50, 50, 50, 50);

    QWidget *card = new QWidget();
    card->setFixedSize(540, 320);
    card->setStyleSheet("background-color: #FFFFFF; border-radius: 20px;");

    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(card);
    shadow->setBlurRadius(24);
    shadow->setOffset(0, 8);
    shadow->setColor(QColor(94, 43, 151, 40));
    card->setGraphicsEffect(shadow);

    startLayout->addWidget(card);

    QVBoxLayout *cardLayout = new QVBoxLayout(card);
    cardLayout->setAlignment(Qt::AlignCenter);
    cardLayout->setSpacing(24);
    cardLayout->setContentsMargins(40, 40, 40, 40);

    QLabel *titleLabel = new QLabel("SBTI 已经过时，NKTI 来了。");
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setWordWrap(true);
    titleLabel->setStyleSheet("font-size: 28px; font-weight: bold; color: #3A2E4D;");

    QPushButton *startBtn = new QPushButton("开始测试");
    startBtn->setFixedSize(140, 46);
    startBtn->setStyleSheet(R"(
        QPushButton {
            background-color: #5E2B97;
            color: white;
            border-radius: 12px;
            font-size: 16px;
            font-weight: bold;
        }
        QPushButton:hover {
            background-color: #4B217A;
        }
    )");

    cardLayout->addWidget(titleLabel);
    cardLayout->addSpacing(16);
    cardLayout->addWidget(startBtn, 0, Qt::AlignCenter);

    quizPage = new QuizPage();
    resultPage = new ResultPage();

    stackedWidget->addWidget(startPage);
    stackedWidget->addWidget(quizPage);
    stackedWidget->addWidget(resultPage);

    connect(startBtn, &QPushButton::clicked, [=]() {
        qDebug() << "开始按钮被点击，切换到测试页";
        stackedWidget->setCurrentIndex(1);
    });

    connect(quizPage, &QuizPage::testFinished, this, &MainWindow::handleTestFinished);
    connect(resultPage, &ResultPage::restartTest, this, &MainWindow::handleRestartTest);

    qDebug() << ">>> MainWindow 初始化完成！";
}

MainWindow::~MainWindow()
{
}

void MainWindow::handleTestFinished(int ei, int sn, int tf, int jp)
{
    qDebug() << "收到 testFinished 信号，分数 -> EI:" << ei << "SN:" << sn << "TF:" << tf << "JP:" << jp;

    QString code;
    code += (ei >= 0) ? "E" : "I";
    code += (sn >= 0) ? "S" : "N";
    code += (tf >= 0) ? "T" : "F";
    code += (jp >= 0) ? "J" : "P";

    const PersonalityData data = buildPersonalityData(code, tf);
    const QString imagePath = ":/personality_images/" + data.imageFile;

    qDebug() << "人格类型代码:" << code;
    qDebug() << "加载图片路径:" << imagePath;

    resultPage->setPersonality(data.name, data.enName, data.comment, data.highlight, imagePath);

    QStackedWidget *stack = qobject_cast<QStackedWidget*>(this->centralWidget());
    if (stack) {
        stack->setCurrentIndex(2);
        qDebug() << "成功切换到结果页：" << data.name;
    }
}

void MainWindow::handleRestartTest()
{
    qDebug() << "收到 restartTest 信号，准备重置并切换到测试页";
    quizPage->resetQuiz();

    QStackedWidget *stack = qobject_cast<QStackedWidget*>(this->centralWidget());
    if (stack) {
        stack->setCurrentIndex(1);
        qDebug() << "成功切换到测试页";
    }
}
