#pragma once

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>

#include "bookarea.h"
#include "User.h"

class UserPage : public QWidget
{
    Q_OBJECT

public:
    explicit UserPage(QWidget* parent = nullptr);

    void setUser(const UserProfile& user);

signals:
    void usernameChanged(QString newName);
    void bookSelected(QString title);

private slots:
    void onChangeUsernameClicked();

private:
    void updateAvatar();

private:
    UserProfile currentUser;

    QLabel* avatarLabel;
    QLabel* usernameLabel;

    QLineEdit* usernameEdit;
    QPushButton* changeUsernameButton;

    BookArea* likedBooksArea;

    QVBoxLayout* mainLayout;
};
