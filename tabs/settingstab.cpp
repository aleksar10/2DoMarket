#include "settingstab.h"
#include "thememanager.h"
#include <QVBoxLayout>
#include <QRadioButton>
#include <QButtonGroup>
#include <QPushButton>
#include <QJsonDocument>
#include <QJsonObject>
#include <QFile>
#include <QDebug>

SettingsTab::SettingsTab(Settings* settings, QWidget* parent)
    : QWidget(parent), settings(settings) {
    //settings->addObserver(this);
    currentTheme = "dark";
    setupUi();
    refreshUi();
}

void SettingsTab::setupUi() {
    setAutoFillBackground(true);
    layout = new QVBoxLayout(this);

    themeGroup = new QButtonGroup(this);

    QRadioButton* lightBtn = new QRadioButton("light", this);
    QRadioButton* darkBtn  = new QRadioButton("dark", this);

    themeGroup->addButton(lightBtn, 0);
    themeGroup->addButton(darkBtn, 1);

    layout->addWidget(lightBtn);
    layout->addWidget(darkBtn);

    if (currentTheme == "dark")
        darkBtn->setChecked(true);
    else
        lightBtn->setChecked(true);

    connect(themeGroup, &QButtonGroup::idClicked, this, [this](int id){
        QString selected = (id == 0) ? "light" : "dark";
        if (settings)
            settings->setTheme(selected);
    });

    saveButton = new QPushButton("Save", this);
    layout->addWidget(saveButton);

    connect(saveButton, &QPushButton::clicked, [this]() {
        QString path = "settings.json";
        saveToJson(path);
    });
}

void SettingsTab::refreshUi() {
    ThemeManager& tm = ThemeManager::instance();
    tm.applyTheme(this, "Root", currentTheme);
    tm.applyTheme(saveButton, "Button", currentTheme);

    for (auto* btn : themeGroup->buttons())
        tm.applyTheme(btn, "Label", currentTheme);
}

void SettingsTab::themeChanged(QString& theme) {
    currentTheme = theme;
    refreshUi();
}

bool SettingsTab::saveToJson(QString& path) {
    if (!settings) return false;

    QJsonObject obj;
    obj["theme"] = settings->getTheme();

    QJsonDocument doc(obj);
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly))
        return false;

    file.write(doc.toJson());
    file.close();
    return true;
}

bool SettingsTab::loadFromJson(QString& path) {
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        qWarning() << "Nie można otworzyć pliku:" << path;
        return false;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isObject()) return false;

    QJsonObject obj = doc.object();
    if (obj.contains("theme")) {
        QString loadedTheme = obj["theme"].toString();
        if (settings) settings->setTheme(loadedTheme);
    }

    return true;
}
