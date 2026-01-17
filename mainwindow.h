#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QStackedWidget>
#include <QVBoxLayout>
#include <QMenu>
#include <QAction>

#include "tabs/hometab.h"
#include "tabs/shoptab.h"
#include "tabs/carttab.h"
#include "tabs/settingstab.h"
#include "tabs/historytab.h"
#include "isettingsobserver.h"

class MainWindow : public QMainWindow, public ISettingsObserver {
    Q_OBJECT

private slots:
    void showHomeTab();
    void showShopTab();
    void showCartTab();
    void showSettingsTab();
    void showHistoryTab();

public:
    MainWindow(QWidget *parent = nullptr);

    QWidget* central;
    QVBoxLayout* mainLayout;
    QStackedWidget* stackedWidget;

    QPushButton* menuButton;

    HomeTab* homeTab;
    ShopTab* shopTab;
    CartTab* cartTab;
    SettingsTab* settingsTab;
    HistoryTab* historyTab;

    void setupUi();
    void setupMenuButton();
    void setupTabs();
    void themeChanged(QString& theme) override;
};
#endif // MAINWINDOW_H
