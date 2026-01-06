#ifndef SETTINGSTAB_H
#define SETTINGSTAB_H

#include <QWidget>
#include <QVBoxLayout>
#include <QComboBox>
#include <QPushButton>
#include "isettingsobserver.h"
#include "settings.h"

class SettingsTab : public QWidget, public ISettingsObserver {
    Q_OBJECT

private:
    QVBoxLayout* layout;
    QComboBox* themeSelector;
    QPushButton* saveButton;

    Settings* settings;

    void setupUi();
    void refreshUi();

    bool saveToJson(QString& path);
    bool loadFromJson(QString& path);

public:
    void themeChanged() override;
};

#endif // SETTINGSTAB_H
