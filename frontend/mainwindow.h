#ifndef MAINWINDOW_H
#define MAINWINDOW_H
class Recommender {};
#include <QMainWindow>

#pragma once

#include <QMainWindow>
#include <QStackedWidget>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QWidget>
#include <QApplication>

#include <QSettings>

#include "homepage.h"
#include "searchpage.h"
#include "userpage.h"
#include "settingspage.h"
#include "bookpage.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private:
    void setupUI();
    void setupConnections();

    void openBook(const QString& title);

    void loadSettings();
    void setTheme(bool darkMode);

private:
    QSettings settings;

    QWidget* central;
    QHBoxLayout* rootLayout;

    // sidebar
    QWidget* sidebar;
    QVBoxLayout* sidebarLayout;

    QPushButton* homeButton;
    QPushButton* searchButton;
    QPushButton* userButton;
    QPushButton* settingsButton;

    // pages
    QStackedWidget* stack;

    HomePage* homePage;
    SearchPage* searchPage;
    UserPage* userPage;
    SettingsPage* settingsPage;
    BookPage* bookPage;

    // navigation history
    QWidget* previousPage = nullptr;

    std::unique_ptr<Recommender> backend;
};

#endif // MAINWINDOW_H
