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
    QButtonGroup* themeGroup;
    QPushButton* saveButton;

    Settings* settings;

    QString currentTheme;

    void setupUi();
    void refreshUi();

    bool saveToJson(QString& path);
    bool loadFromJson(QString& path);

public:
    SettingsTab(Settings* settings, QWidget* parent = nullptr);
    void themeChanged(QString& theme) override;
};

#endif // SETTINGSTAB_H
