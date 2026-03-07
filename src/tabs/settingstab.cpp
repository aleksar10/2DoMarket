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
    currentTheme = "dark";
    setupUi();

    QString path = "settings.json";
    loadFromJson(path);

    refreshUi();
}

void SettingsTab::setupUi() {
    setAutoFillBackground(true);
    layout = new QVBoxLayout(this);
    layout->setContentsMargins(80, 80, 80, 80);
    layout->setSpacing(40);
    layout->setAlignment(Qt::AlignCenter);

    themeGroup = new QButtonGroup(this);

    QRadioButton* lightBtn = new QRadioButton("Light theme", this);
    QRadioButton* darkBtn  = new QRadioButton("Dark theme", this);

    QFont font;
    font.setPointSize(60);
    font.setBold(true);
    lightBtn->setFont(font);
    darkBtn->setFont(font);

    lightBtn->setMinimumHeight(70);
    darkBtn->setMinimumHeight(70);

    themeGroup->addButton(lightBtn, 0);
    themeGroup->addButton(darkBtn, 1);

    QVBoxLayout* buttonsLayout  = new QVBoxLayout;
    buttonsLayout->setAlignment(Qt::AlignCenter);
    buttonsLayout->setSpacing(30);

    buttonsLayout->addWidget(lightBtn);
    buttonsLayout->addWidget(darkBtn);

    layout->addLayout(buttonsLayout);

    if (currentTheme == "dark")
        darkBtn->setChecked(true);
    else
        lightBtn->setChecked(true);

    connect(themeGroup, &QButtonGroup::idClicked, this, [this](int id){
        QString selected = (id == 0) ? "light" : "dark";
        if (settings)
            settings->setTheme(selected);

        currentTheme = selected;
        refreshUi();
        QString path = "settings.json";
        saveToJson(path);
    });
}

void SettingsTab::refreshUi() {
    ThemeManager& tm = ThemeManager::instance();
    tm.applyTheme(this, "Root", currentTheme);

    for (auto* btn : themeGroup->buttons())
        tm.applyTheme(btn, "SettingsButton", currentTheme);
}


void SettingsTab::themeChanged(QString& theme) {
    currentTheme = theme;
    refreshUi();
}

bool SettingsTab::saveToJson(QString& path) {
    if (!settings)
        return false;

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
        qWarning() << "Unable to open file: " << path;
        return false;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isObject())
        return false;

    QJsonObject obj = doc.object();
    if (obj.contains("theme")) {
        QString loadedTheme = obj["theme"].toString();
        if (settings)
            settings->setTheme(loadedTheme);

        currentTheme = loadedTheme;
        refreshUi();

        if (loadedTheme == "dark")
            themeGroup->button(1)->setChecked(true);
        else
            themeGroup->button(0)->setChecked(true);
    }

    return true;
}
