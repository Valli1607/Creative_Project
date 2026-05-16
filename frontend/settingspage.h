#ifndef SETTINGSPAGE_H
#define SETTINGSPAGE_H

#pragma once

#include <QWidget>
#include <QCheckBox>
#include <QComboBox>
#include <QSlider>
#include <QLabel>
#include <QVBoxLayout>
#include <QLineEdit>
#include <QListWidget>
#include <QStringList>
#include <QPushButton>
#include <QSettings>

#include "Lit.h"

class SettingsPage : public QWidget
{
    Q_OBJECT

public:
    explicit SettingsPage(QWidget* parent = nullptr, Recommender * recommender = nullptr, const QSettings& settings = QSettings());

signals:
    void themeChanged(bool darkMode);
    void windowSizeChanged(QSize size);
    void fontSizeChanged(int size);
    void fullscreenToggled(bool enabled);
    void preferredTagsChanged(QStringList tags);
    void preferredTopicsChanged(QStringList topics);

private:

    Recommender* backend;

    QCheckBox* darkModeToggle;
    QComboBox* windowSizeBox;
    QSlider* fontSizeSlider;
    QCheckBox* fullscreenToggle;

    // TAGS
    QLineEdit* tagInput;
    QPushButton* addTagButton;
    QPushButton* removeTagButton;
    QListWidget* tagsList;

    // TOPICS
    QLineEdit* topicInput;
    QPushButton* addTopicButton;
    QPushButton* removeTopicButton;
    QListWidget* topicsList;

    void setupUI();
    void setupConnections();

    void loadSettings(const QSettings& settings);
};

#endif // SETTINGSPAGE_H
