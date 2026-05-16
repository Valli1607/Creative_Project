#include "userpage.h"
#include <QPainter>
#include <QPainterPath>
#include <QGradient>
#include <QImage>

UserPage::UserPage(QWidget* parent, Recommender* recommender)
    : QWidget(parent), backend(recommender)
{
    mainLayout = new QVBoxLayout(this);

    usernameLabel = new QLabel();


    // -------------------
    // Avatar + username
    // -------------------
    usernameLabel->setText(QString::fromStdString(backend->getUserName()));

    usernameEdit = new QLineEdit(this);
    usernameEdit->setPlaceholderText("Новое имя...");
    usernameEdit->hide();

    changeUsernameButton = new QPushButton("Изменить имя", this);

    avatarLabel = new QLabel(this);
    avatarLabel->setFixedSize(100, 100);
    auto* headerLayout = new QHBoxLayout();
    headerLayout->addWidget(avatarLabel);
    headerLayout->addWidget(usernameLabel);
    headerLayout->addWidget(usernameEdit);
    headerLayout->addWidget(changeUsernameButton);

    // -------------------
    // Liked books area
    // -------------------
    likedBooksArea = new BookArea(this);
    likedBooksArea->setBooks(backend->getUserLiked());

    connect(likedBooksArea, &BookArea::bookSelected, this, &UserPage::bookSelected);


    auto* likedHeader = new QLabel("Любимые книги");

    mainLayout->addLayout(headerLayout);
    mainLayout->addWidget(likedHeader);
    mainLayout->addWidget(likedBooksArea);

    setLayout(mainLayout);

    connect(changeUsernameButton, &QPushButton::clicked,
            this, &UserPage::onChangeUsernameClicked);

    updateAvatar();
}

void UserPage::onChangeUsernameClicked()
{
    if (usernameEdit->isVisible())
    {
        QString newName = usernameEdit->text();

        if (!newName.isEmpty())
        {
            emit usernameChanged(newName);
            usernameLabel->setText(newName);
            updateAvatar();
        }

        usernameEdit->hide();
    }
    else
    {
        usernameEdit->show();
        usernameEdit->setFocus();
    }
}

void UserPage::updLikesRuntime() {
    likedBooksArea->setBooks(backend->getUserLiked());
}

void UserPage::updateAvatar()
{
    QString name = usernameLabel->text();

    quint32 h = static_cast<quint32>(qHash(name));

    // -------------------------
    // Base colors (stable)
    // -------------------------
    QColor c1(
        (50 + (h % 200)) % 256,
        (80 + ((h / 3) % 200)) % 256,
        (120 + ((h / 7) % 200)) % 256
        );

    QColor c2 = c1.lighter(140);

    // -------------------------
    // Letter
    // -------------------------
    QString letter =
        name.isEmpty()
            ? "?"
            : QString(name[0]).toUpper();

    QFont font("Segoe UI", 40);

    switch (h % 4)
    {
    case 0:
        font.setBold(true);
        break;
    case 1:
        font.setItalic(true);
        break;
    case 2:
        font.setWeight(QFont::DemiBold);
        font.setLetterSpacing(QFont::AbsoluteSpacing, 2);
        break;
    case 3:
        font.setCapitalization(QFont::AllUppercase);
        break;
    }

    avatarLabel->setFont(font);

    // -------------------------
    // Gradient stylesheet
    // -------------------------
    QString style = QString(
                        "border-radius: 50px;"
                        "color: white;"
                        "font-size: 45px;"
                        "font-weight: bold;"
                        "background: qlineargradient("
                        "x1:0, y1:0, x2:1, y2:1,"
                        "stop:0 rgb(%1,%2,%3),"
                        "stop:1 rgb(%4,%5,%6)"
                        ");"
                        )
                        .arg(c1.red()).arg(c1.green()).arg(c1.blue())
                        .arg(c2.red()).arg(c2.green()).arg(c2.blue());

    // -------------------------
    // Apply
    // -------------------------
    avatarLabel->setFixedSize(100, 100);
    avatarLabel->setAlignment(Qt::AlignCenter);
    avatarLabel->setText(letter);
    avatarLabel->setStyleSheet(style);
}
