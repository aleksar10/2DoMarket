#ifndef CARTTAB_H
#define CARTTAB_H

#include <QWidget>
#include <QVBoxLayout>
#include <QScrollArea>
#include <QPushButton>
#include "../cart.h"
#include "shop.h"
#include "history.h"
#include "isettingsobserver.h"

class CartTab : public QWidget, public ISettingsObserver {
    Q_OBJECT

private:
    QVBoxLayout* layout;
    QScrollArea* scrollArea;
    QWidget* scrollContent;
    QVBoxLayout* scrollLayout;
    QPushButton* checkoutButton;

    Cart* cart;
    Shop* shop;
    History* history;

    QWidget* createCartTaskWidget(Task* task, int index);
    void setupUi();
    void refreshUi();

private slots:
    void checkout();

public:
    CartTab(Cart* cart, Shop* shop, History* history, QWidget* parent = nullptr);
    void addTask(Task* task);

    bool saveToJson(QString& path);
    bool loadFromJson(QString& path);

    void themeChanged() override;
};

#endif // CARTTAB_H
