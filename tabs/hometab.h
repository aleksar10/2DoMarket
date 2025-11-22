#ifndef HOMETAB_H
#define HOMETAB_H

#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>
#include "isettingsobserver.h"

class HomeTab : public QWidget, public ISettingsObserver {
    Q_OBJECT

public:
    HomeTab(QWidget* parent = nullptr);
    void themeChanged() override;

private:
    QVBoxLayout* layout;
    QLabel* welcomeLabel;
    QLabel* motivationalQuoteLabel;

    void setupUi();
    void refreshUi();
};

#endif // HOMETAB_H
