#include "hometab.h"
#include "thememanager.h"

HomeTab::HomeTab(QWidget* parent) : QWidget(parent) {
    currentTheme = "dark";
    setupUi();
    refreshUi();
}

void HomeTab::setupUi() {
    setAutoFillBackground(true);
    layout = new QVBoxLayout(this);

    welcomeLabel = new QLabel("Welcome to 2DoMarket!", this);
    welcomeLabel->setAlignment(Qt::AlignCenter);
    welcomeLabel->setAttribute(Qt::WA_TranslucentBackground);

    layout->addStretch();
    layout->addWidget(welcomeLabel);
    layout->addStretch();

    setLayout(layout);
}

void HomeTab::refreshUi() {
    ThemeManager& tm = ThemeManager::instance();

    tm.applyTheme(this, "Root", currentTheme);
    tm.applyTheme(welcomeLabel, "HeaderLabel", currentTheme);

}

void HomeTab::themeChanged(QString& theme) {
    currentTheme = theme;
    refreshUi();
}
