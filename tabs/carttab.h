#ifndef CARTTAB_H
#define CARTTAB_H

#include <QWidget>
#include <QVBoxLayout>
#include <QScrollArea>
#include <QPushButton>
#include "../cart.h"
#include "isettingsobserver.h"

class CartTab : public QWidget, public ISettingsObserver {
    Q_OBJECT

private:
    QVBoxLayout* layout;
    QScrollArea* scrollArea;
    QPushButton* checkoutButton;

    Cart* cart;

    void setupUi();
    void refreshUi();

public:
    bool saveToJson(QString& path);
    bool loadFromJson(QString& path);

    void themeChanged() override;

private slots:
    void checkout();
};

#endif // CARTTAB_H
