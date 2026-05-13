#include "settingspage.h"

SettingsPage::SettingsPage(QWidget* parent, Recommender * recommender)
    : QWidget(parent), backend(recommender)
{
    setupUI();
    setupConnections();
}

void SettingsPage::setupUI()
{
    auto* layout = new QVBoxLayout(this);

    // =====================
    // DARK MODE
    // =====================
    darkModeToggle = new QCheckBox("Dark Mode", this);
    layout->addWidget(darkModeToggle);

    // =====================
    // WINDOW SIZE
    // =====================
    windowSizeBox = new QComboBox(this);
    windowSizeBox->addItem("800 x 600", QSize(800, 600));
    windowSizeBox->addItem("1280 x 720", QSize(1280, 720));
    windowSizeBox->addItem("1920 x 1080", QSize(1920, 1080));

    layout->addWidget(new QLabel("Window Size"));
    layout->addWidget(windowSizeBox);

    // =====================
    // FONT SIZE
    // =====================
    fontSizeSlider = new QSlider(Qt::Horizontal, this);
    fontSizeSlider->setRange(8, 24);
    fontSizeSlider->setValue(12);

    layout->addWidget(new QLabel("Font Size"));
    layout->addWidget(fontSizeSlider);

    // =====================
    // FULLSCREEN
    // =====================
    fullscreenToggle = new QCheckBox("Fullscreen", this);
    layout->addWidget(fullscreenToggle);

    // =====================
    // TAGS
    // =====================

    layout->addWidget(new QLabel("Favourite Tags"));

    tagInput = new QLineEdit(this);
    tagInput->setPlaceholderText("Enter tag");

    addTagButton = new QPushButton("Add Tag", this);
    removeTagButton = new QPushButton("Remove Selected Tag", this);

    tagsList = new QListWidget(this);

    layout->addWidget(tagInput);
    layout->addWidget(addTagButton);
    layout->addWidget(removeTagButton);
    layout->addWidget(tagsList);

    // =====================
    // TOPICS
    // =====================

    layout->addWidget(new QLabel("Favourite Topics"));

    topicInput = new QLineEdit(this);
    topicInput->setPlaceholderText("Enter topic");

    addTopicButton = new QPushButton("Add Topic", this);
    removeTopicButton = new QPushButton("Remove Selected Topic", this);

    topicsList = new QListWidget(this);

    layout->addWidget(topicInput);
    layout->addWidget(addTopicButton);
    layout->addWidget(removeTopicButton);
    layout->addWidget(topicsList);

    setLayout(layout);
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

void SettingsPage::loadFromUser(const UserProfile& user) {
    // =========================
    // TAGS
    // =========================
    tagsList->clear();

    for (const auto& tag : user.getFavouriteTags())
    {
        tagsList->addItem(QString::fromStdString(tag));
    }

    // =========================
    // TOPICS
    // =========================
    topicsList->clear();

    for (const auto& topic : user.getFavouriteTopics())
    {
        topicsList->addItem(QString::fromStdString(topic));
    }
}
