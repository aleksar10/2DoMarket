#include "hometab.h"

HomeTab::HomeTab(QWidget* parent) : QWidget(parent) {
    setupUi();
}

void HomeTab::setupUi() {
    layout = new QVBoxLayout(this);

    welcomeLabel = new QLabel("Welcome to 2DoMarket!", this);

    QFont font("Segoe Script", 60);
    font.setBold(true);
    welcomeLabel->setFont(font);

    welcomeLabel->setAlignment(Qt::AlignCenter);
    welcomeLabel->setStyleSheet("color: white;");

    layout->addStretch();
    layout->addWidget(welcomeLabel);
    layout->addStretch();
    setLayout(layout);
}

void HomeTab::themeChanged() {

}
