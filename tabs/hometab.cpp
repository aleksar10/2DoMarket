#include "hometab.h"

HomeTab::HomeTab(QWidget* parent) : QWidget(parent) {
    layout = new QVBoxLayout(this);

    welcomeLabel = new QLabel("Welcome to 2DoMarket!", this);

    layout->addWidget(welcomeLabel);
    //layout->addWidget(motivationalQuoteLabel);

    setLayout(layout);
}

void HomeTab::setupUi() {

}

void HomeTab::refreshUi() {

}

void HomeTab::themeChanged() {

}
