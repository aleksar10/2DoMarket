#ifndef HOMETAB_H
#define HOMETAB_H

#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>
#include "isettingsobserver.h"

class HomeTab : public QWidget, public ISettingsObserver {
    Q_OBJECT

private:
    QVBoxLayout* layout;
    QLabel* welcomeLabel;
    QString currentTheme;

    void setupUi();
    void refreshUi();
public:
    HomeTab(QWidget* parent = nullptr);
    void themeChanged(QString& theme) override;
};

#endif // HOMETAB_H
