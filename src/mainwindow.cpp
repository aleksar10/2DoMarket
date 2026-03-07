#include "mainwindow.h"
#include "thememanager.h"
#include <QHBoxLayout>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    Shop* newShop = new Shop();
    Cart* newCart = new Cart();
    History* newHistory = new History();
    Settings* settings = new Settings();

    homeTab = new HomeTab(this);
    shopTab = new ShopTab(newShop, newCart, this);
    cartTab = new CartTab(newCart, newShop, newHistory, this);
    historyTab = new HistoryTab(newHistory, this);
    settingsTab = new SettingsTab(settings, this);

    settings->addObserver(homeTab);
    settings->addObserver(shopTab);
    settings->addObserver(cartTab);
    settings->addObserver(historyTab);
    settings->addObserver(settingsTab);
    settings->addObserver(this);

    setupUi();

    QString settTheme = settings->getTheme();
    settings->notifyObservers(settTheme);
}

void MainWindow::setupUi() {
    central = new QWidget(this);
    central->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    central->setAutoFillBackground(true);
    mainLayout = new QVBoxLayout(central);

    QHBoxLayout* menuLayout = new QHBoxLayout();
    menuButton = new QPushButton("Menu", this);
    menuLayout->addWidget(menuButton);
    mainLayout->addLayout(menuLayout);

    stackedWidget = new QStackedWidget(this);
    setupTabs();
    mainLayout->addWidget(stackedWidget);

    setCentralWidget(central);

    setupMenuButton();
    resize(1000, 1000);
    stackedWidget->setCurrentWidget(homeTab);

}

void MainWindow::themeChanged(QString& theme) {
    ThemeManager::instance().applyTheme(central, "Root", theme);
    ThemeManager::instance().applyTheme(menuButton, "Button", theme);
    ThemeManager::instance().applyTheme(menuButton->menu(), "Menu", theme);
}

void MainWindow::setupTabs() {
    stackedWidget->addWidget(homeTab);
    homeTab->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    stackedWidget->addWidget(shopTab);
    stackedWidget->addWidget(cartTab);
    stackedWidget->addWidget(settingsTab);
    stackedWidget->addWidget(historyTab);
}

void MainWindow::setupMenuButton() {
    QMenu* menu = new QMenu(this);

    QAction* homeAction = new QAction("Home", this);
    QAction* shopAction = new QAction("Shop", this);
    QAction* cartAction = new QAction("Cart", this);
    QAction* settingsAction = new QAction("Settings", this);
    QAction* historyAction = new QAction("History", this);

    menu->addAction(homeAction);
    menu->addAction(shopAction);
    menu->addAction(cartAction);
    menu->addAction(settingsAction);
    menu->addAction(historyAction);

    menuButton->setMenu(menu);

    connect(homeAction, &QAction::triggered, this, &MainWindow::showHomeTab);
    connect(shopAction, &QAction::triggered, this, &MainWindow::showShopTab);
    connect(cartAction, &QAction::triggered, this, &MainWindow::showCartTab);
    connect(settingsAction, &QAction::triggered, this, &MainWindow::showSettingsTab);
    connect(historyAction, &QAction::triggered, this, &MainWindow::showHistoryTab);
}

void MainWindow::showHomeTab() {
    stackedWidget->setCurrentWidget(homeTab);
}
void MainWindow::showShopTab() {
    stackedWidget->setCurrentWidget(shopTab);
}
void MainWindow::showCartTab() {
    stackedWidget->setCurrentWidget(cartTab);
}
void MainWindow::showSettingsTab() {
    stackedWidget->setCurrentWidget(settingsTab);
}
void MainWindow::showHistoryTab() {
   stackedWidget->setCurrentWidget(historyTab);
}
