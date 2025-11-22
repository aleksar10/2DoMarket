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

private slots:
    void checkout();

public:
    bool saveToJson(QString& path);
    bool loadFromJson(QString& path);

    void themeChanged() override;
};

#endif // CARTTAB_H
