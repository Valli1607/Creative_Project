#include "settingspage.h"
#include <QSettings>

SettingsPage::SettingsPage(QWidget* parent, Recommender * recommender, const QSettings& settings)
    : QWidget(parent), backend(recommender)
{
    setupUI();
    loadSettings(settings);
    setupConnections();
}

void SettingsPage::setupUI()
{
    auto* layout = new QVBoxLayout(this);

    // =====================
    // DARK MODE
    // =====================
    darkModeToggle = new QCheckBox("Тёмная тема", this);
    layout->addWidget(darkModeToggle);

    // =====================
    // WINDOW SIZE
    // =====================
    windowSizeBox = new QComboBox(this);
    windowSizeBox->addItem("800 x 600", QSize(800, 600));
    windowSizeBox->addItem("1280 x 720", QSize(1280, 720));
    windowSizeBox->addItem("1920 x 1080", QSize(1920, 1080));

    layout->addWidget(new QLabel("Разрешение"));
    layout->addWidget(windowSizeBox);

    // =====================
    // FONT SIZE
    // =====================
    fontSizeSlider = new QSlider(Qt::Horizontal, this);
    fontSizeSlider->setRange(8, 24);
    fontSizeSlider->setValue(12);

    layout->addWidget(new QLabel("Размер шрифта"));
    layout->addWidget(fontSizeSlider);

    // =====================
    // FULLSCREEN
    // =====================
    fullscreenToggle = new QCheckBox("Полноэкранный режим", this);
    layout->addWidget(fullscreenToggle);


    // =====================
    // TAGS
    // =====================

    layout->addWidget(new QLabel("Любимые теги"));

    tagInput = new QLineEdit(this);
    tagInput->setPlaceholderText("Ввод тега");

    addTagButton = new QPushButton("Добавить тег", this);
    removeTagButton = new QPushButton("Удалить выбранное", this);

    tagsList = new QListWidget(this);
    for (const auto& tag : backend->getUserTags())
    {
        tagsList->addItem(QString::fromStdString(tag));
    }

    layout->addWidget(tagInput);
    layout->addWidget(addTagButton);
    layout->addWidget(removeTagButton);
    layout->addWidget(tagsList);


    layout->addWidget(new QLabel("Любимые темы"));

    topicInput = new QLineEdit(this);
    topicInput->setPlaceholderText("Ввод темы");

    addTopicButton = new QPushButton("Добавить тему", this);
    removeTopicButton = new QPushButton("Удалить выбранную тему", this);

    topicsList = new QListWidget(this);

    for (const auto& topic : backend->getUserTopics())
    {
        topicsList->addItem(QString::fromStdString(topic));
    }

    layout->addWidget(topicInput);
    layout->addWidget(addTopicButton);
    layout->addWidget(removeTopicButton);
    layout->addWidget(topicsList);

    setLayout(layout);
}

void SettingsPage::loadSettings(const QSettings& settings)
{

    // Dark mode
    bool darkMode = settings.value("theme", false).toBool();
    darkModeToggle->setChecked(darkMode);

    // Window size
    QSize savedSize = settings.value("windowSize", QSize(1280, 720)).toSize();
    int index = windowSizeBox->findData(savedSize);
    if (index >= 0)
        windowSizeBox->setCurrentIndex(index);
    else
        windowSizeBox->setCurrentIndex(1); // fallback to 1280x720

    // Font size
    int fontSize = settings.value("fontSize", 12).toInt();
    fontSizeSlider->setValue(fontSize);

    // Fullscreen
    bool fullscreen = settings.value("fullscreen", false).toBool();
    fullscreenToggle->setChecked(fullscreen);
}

void SettingsPage::setupConnections()
{
    // Dark mode
    connect(darkModeToggle, &QCheckBox::toggled,
            this, &SettingsPage::themeChanged);

    // Window size
    connect(windowSizeBox, &QComboBox::currentIndexChanged,
            this, [this](int index)
            {
                QSize size = windowSizeBox->itemData(index).toSize();
                emit windowSizeChanged(size);
            });

    // Font size
    connect(fontSizeSlider, &QSlider::valueChanged,
            this, &SettingsPage::fontSizeChanged);

    // Fullscreen
    connect(fullscreenToggle, &QCheckBox::toggled,
            this, &SettingsPage::fullscreenToggled);

    //ADD TAG
    connect(addTagButton, &QPushButton::clicked,
            this,
            [this]()
            {
                QString tag = tagInput->text().trimmed().toLower();

                if (tag.isEmpty())
                    return;

                // prevent duplicates
                for (int i = 0; i < tagsList->count(); ++i)
                {
                    if (tagsList->item(i)->text() == tag)
                        return;
                }

                tagsList->addItem(tag);

                tagInput->clear();

                QStringList tags;

                for (int i = 0; i < tagsList->count(); ++i)
                {
                    tags << tagsList->item(i)->text();
                }

                emit preferredTagsChanged(tags);
            });

    connect(removeTagButton, &QPushButton::clicked,
            this,
            [this]()
            {
                delete tagsList->takeItem(tagsList->currentRow());

                QStringList tags;

                for (int i = 0; i < tagsList->count(); ++i)
                {
                    tags << tagsList->item(i)->text();
                }

                emit preferredTagsChanged(tags);
            });

    connect(addTopicButton, &QPushButton::clicked,
            this,
            [this]()
            {
                QString topic = topicInput->text().trimmed();

                if (topic.isEmpty())
                    return;

                for (int i = 0; i < topicsList->count(); ++i)
                {
                    if (topicsList->item(i)->text() == topic)
                        return;
                }

                topicsList->addItem(topic);

                topicInput->clear();

                QStringList topics;

                for (int i = 0; i < topicsList->count(); ++i)
                {
                    topics << topicsList->item(i)->text();
                }

                emit preferredTopicsChanged(topics);
            });

    connect(removeTopicButton, &QPushButton::clicked,
            this,
            [this]()
            {
                delete topicsList->takeItem(topicsList->currentRow());

                QStringList topics;

                for (int i = 0; i < topicsList->count(); ++i)
                {
                    topics << topicsList->item(i)->text();
                }

                emit preferredTopicsChanged(topics);
            });
}

