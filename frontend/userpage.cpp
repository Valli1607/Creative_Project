#include "userpage.h"

UserPage::UserPage(QWidget* parent)
    : QWidget(parent)
{
    mainLayout = new QVBoxLayout(this);

    // -------------------
    // Avatar + username
    // -------------------
    avatarLabel = new QLabel(this);
    avatarLabel->setFixedSize(100, 100);
    avatarLabel->setStyleSheet("background-color: gray; border-radius: 50px;");

    usernameLabel = new QLabel("Username", this);

    usernameEdit = new QLineEdit(this);
    usernameEdit->setPlaceholderText("New username");
    usernameEdit->hide();

    changeUsernameButton = new QPushButton("Change username", this);

    auto* headerLayout = new QHBoxLayout();
    headerLayout->addWidget(avatarLabel);
    headerLayout->addWidget(usernameLabel);
    headerLayout->addWidget(usernameEdit);
    headerLayout->addWidget(changeUsernameButton);

    // -------------------
    // Liked books area
    // -------------------
    likedBooksArea = new BookArea(this);
    auto* likedHeader = new QLabel("Liked books");

    mainLayout->addLayout(headerLayout);
    mainLayout->addWidget(likedHeader);
    mainLayout->addWidget(likedBooksArea);

    setLayout(mainLayout);

    connect(changeUsernameButton, &QPushButton::clicked,
            this, &UserPage::onChangeUsernameClicked);
}

void UserPage::setUser(const UserProfile& user)
{
    currentUser = user;

    usernameLabel->setText(QString::fromStdString(user.getUsername()));

    updateAvatar();

    likedBooksArea->setBooks(user.getLikedBooks());

    connect(likedBooksArea, &BookArea::bookSelected, this, &UserPage::bookSelected);
}

void UserPage::onChangeUsernameClicked()
{
    if (usernameEdit->isVisible())
    {
        QString newName = usernameEdit->text();

        if (!newName.isEmpty())
        {
            currentUser.setUsername(newName.toStdString());

            usernameLabel->setText(newName);

            updateAvatar();

            emit usernameChanged(newName);
        }

        usernameEdit->hide();
    }
    else
    {
        usernameEdit->show();
        usernameEdit->setFocus();
    }
}

void UserPage::updateAvatar()
{
    QString name = usernameLabel->text();

    // simple deterministic placeholder (replace later with generator)
    int hash = qHash(name) % 5;

    QString style = QString(
                        "background-color: rgb(%1, %2, %3); border-radius: 50px;"
                        ).arg(50 + hash * 40)
                        .arg(80 + hash * 30)
                        .arg(120 + hash * 20);

    avatarLabel->setStyleSheet(style);
}
