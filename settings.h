#ifndef SETTINGS_H
#define SETTINGS_H

#include <QString>
#include <QVector>
#include "ISettingsObserver.h"
using namespace std;

class Settings {

private:
    QVector<ISettingsObserver*> observers;
    QString theme;

public:
    Settings();

    void addObserver(ISettingsObserver* observer);
    void removeObserver(ISettingsObserver* observer);
    void notifyObservers();

    void setTheme(QString& newTheme);
};

#endif // SETTINGS_H
