#include "mainwindow.h"
#include <QHBoxLayout>
#include <QWidget>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setupUi();
}

void MainWindow::setupUi() {
    central = new QWidget(this);
    mainLayout = new QVBoxLayout(central);

    QHBoxLayout* menuLayout = new QHBoxLayout();
    QPushButton* homeButton = new QPushButton("Menu", this);
    menuLayout->addWidget(homeButton);

    mainLayout->addLayout(menuLayout);

    stackedWidget = new QStackedWidget(this);

    homeTab = new HomeTab(this);
    stackedWidget->addWidget(homeTab);

    mainLayout->addWidget(stackedWidget);

    setCentralWidget(central);

    stackedWidget->setCurrentWidget(homeTab);
    connect(homeButton, &QPushButton::clicked, this, &MainWindow::showHomeTab);
}

void MainWindow::setupTabs() {

}

void MainWindow::setupMenuButton() {


}

void MainWindow::showHomeTab() {
    stackedWidget->setCurrentWidget(homeTab);
}
void MainWindow::showShopTab() {

}
void MainWindow::showCartTab() {

}
void MainWindow::showSettingsTab() {

}
void MainWindow::showHistoryTab() {

}
