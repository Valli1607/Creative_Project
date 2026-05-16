#pragma once

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>

#include "bookarea.h"
#include "Lit.h"

class UserPage : public QWidget
{
    Q_OBJECT

public:
    explicit UserPage(QWidget* parent = nullptr, Recommender* recommender = nullptr);
    void updLikesRuntime();

signals:
    void usernameChanged(QString newName);
    void bookSelected(QString title);

private slots:
    void onChangeUsernameClicked();

private:
    void updateAvatar();

private:
    QLabel* avatarLabel;
    QLabel* usernameLabel;

    QLineEdit* usernameEdit;
    QPushButton* changeUsernameButton;

    BookArea* likedBooksArea;

    QVBoxLayout* mainLayout;

    Recommender* backend;
};
