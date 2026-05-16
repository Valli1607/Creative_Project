#include "mainwindow.h"

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), settings("ITProject", "LitLib")
{
    backend = std::make_unique<Recommender>();
    setupUI();
    loadSettings();
    setupConnections();
}

void MainWindow::loadSettings() {
    bool dark = settings.value("theme", false).toBool();
    int fontSize = settings.value("fontSize", 10).toInt();
    QSize size = settings.value("windowSize", QSize(1280, 720)).toSize();
    bool fullscreen = settings.value("fullscreen", false).toBool();

    resize(size);
    QFont font = qApp->font();
    font.setPointSize(fontSize);
    qApp->setFont(font);

    setTheme(dark);

    if (fullscreen) showFullScreen();
}

void MainWindow::setupUI() {
    central = new QWidget(this);
    rootLayout = new QHBoxLayout(central);
    setCentralWidget(central);

    sidebar = new QWidget(this);
    sidebar->setFixedWidth(150);

    sidebarLayout = new QVBoxLayout(sidebar);

    homeButton = new QPushButton("Home");
    searchButton = new QPushButton("Search");
    userButton = new QPushButton("User");
    settingsButton = new QPushButton("Settings");

    sidebarLayout->addWidget(homeButton);
    sidebarLayout->addWidget(searchButton);
    sidebarLayout->addWidget(userButton);
    sidebarLayout->addWidget(settingsButton);

    stack = new QStackedWidget(this);

    homePage = new HomePage(this);
    searchPage = new SearchPage(this);
    userPage = new UserPage(this);
    settingsPage = new SettingsPage(this);
    bookPage = new BookPage(this);

    stack->addWidget(homePage);
    stack->addWidget(searchPage);
    stack->addWidget(userPage);
    stack->addWidget(settingsPage);
    stack->addWidget(bookPage);

    rootLayout->addWidget(sidebar);
    rootLayout->addWidget(stack);
    stack->setCurrentWidget(homePage);
}

void MainWindow::setTheme(bool darkMode) {
    if (darkMode) {
        qApp->setStyleSheet(R"(
            QWidget {
                background-color: #2b2b2b;
                color: white;
            }

            QPushButton {
                background-color: #3c3f41;
                border: 1px solid #555;
                padding: 6px;
                border-radius: 6px;
            }

            QPushButton:hover {
                background-color: #4b4f51;
            }

            QLineEdit {
                background-color: #3c3f41;
                border: 1px solid #555;
                padding: 5px;
                border-radius: 5px;
            }
)");
    }
    else {
        qApp->setStyleSheet(R"(            QWidget {
                background-color: white;
                color: black;
            }

            QPushButton {
                background-color: #e0e0e0;
                border: 1px solid #aaa;
                padding: 6px;
                border-radius: 6px;
            }

            QPushButton:hover {
                background-color: #d0d0d0;
            }

            QLineEdit {
                background-color: white;
                border: 1px solid #aaa;
                padding: 5px;
                border-radius: 5px;
            })");
    }
}

void MainWindow::setupConnections() {
    bookPage->isLikedFn = [this](std::string title) -> bool {
        return backend->isLiked(title);
    };

    connect(homeButton, &QPushButton::clicked,
            this, [this]()
            {
                stack->setCurrentWidget(homePage);
            });

    connect(searchButton, &QPushButton::clicked,
            this, [this]()
            {
                stack->setCurrentWidget(searchPage);
            });

    connect(userButton, &QPushButton::clicked,
            this, [this]()
            {
                stack->setCurrentWidget(userPage);
            });

    connect(settingsButton, &QPushButton::clicked,
            this, [this]()
            {
                stack->setCurrentWidget(settingsPage);
            });

    connect(homePage, &HomePage::searchRequested,
            this, [this](const QString& query)
            {
                searchPage->performSearch(query);

                stack->setCurrentWidget(searchPage);
            });

    connect(searchPage, &SearchPage::searchRequested,
            this, [this](const QString& query)
            {
                searchPage->performSearch(query);
            });

    connect(homePage, &HomePage::bookSelected,
            this, &MainWindow::openBook);

    connect(searchPage, &SearchPage::bookSelected,
            this, &MainWindow::openBook);

    connect(userPage, &UserPage::bookSelected,
            this, &MainWindow::openBook);

    connect(bookPage, &BookPage::backRequested,
            this, [this]()
            {
                if (previousPage)
                {
                    stack->setCurrentWidget(previousPage);
                    previousPage = nullptr;
                }
            });

    connect(bookPage, &BookPage::like, this, [this] (QString title) {
        Literature book = backend->FIND_TITLE_SOMEHOW(title.toStdString());
        backend->updatePreference(book);
    });

    connect(userPage, &UserPage::usernameChanged, this, [this] {
        //ADD LOGIC FOR CHANGING THE USERNAME
    });

    connect(settingsPage, &SettingsPage::themeChanged, this, [this] (bool darkMode) {
        settings.setValue("theme", darkMode);
        setTheme(darkMode);
    });
    connect(settingsPage, &SettingsPage::windowSizeChanged, this, [this] (QSize size) {
        resize(size);
        settings.setValue("windowSize", size);
    });
    connect(settingsPage, &SettingsPage::fontSizeChanged, this, [this] (int size) {
        QFont font = qApp->font();
        font.setPointSize(size);

        qApp->setFont(font);
        settings.setValue("fontSize", size);
    });
    connect(settingsPage, &SettingsPage::fullscreenToggled, this, [this] (bool enabled) {
        if (enabled) showFullScreen();
        else showNormal();
        settings.setValue("fullscreen", enabled);
    });
    connect(settingsPage, &SettingsPage::preferredTagsChanged, this, [this] () {
        //ADD LOGIC TO CHANGE PREFERENCED TAGS
    });
    connect(settingsPage, &SettingsPage::preferredTopicsChanged, this, [this] () {
        //ADD LOGIC TO CHANGE PREFERENCED TOPICS
    });
}

void MainWindow::openBook(const QString& title)
{
    previousPage = stack->currentWidget();

    auto book = backend->FIND_TITLE_SOMEHOW(title.toStdString()); // assumed backend

    bookPage->setBook(book);

    stack->setCurrentWidget(bookPage);

    backend->addToHistory(book);
}
