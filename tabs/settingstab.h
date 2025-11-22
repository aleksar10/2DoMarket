#ifndef SETTINGSTAB_H
#define SETTINGSTAB_H

#include <QWidget>
#include <QVBoxLayout>
#include <QComboBox>
#include <QPushButton>
#include "isettingsobserver.h"

class SettingsTab : public QWidget, public ISettingsObserver {
    Q_OBJECT

public:
    void themeChanged() override;

private:
    QVBoxLayout* layout;
    QComboBox* themeSelector;
    QPushButton* saveButton;

    void setupUi();
    void refreshUi();
    bool saveToJson(QString& path);
    bool loadFromJson(QString& path);
};

#endif // SETTINGSTAB_H
