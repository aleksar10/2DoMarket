#ifndef SETTINGS_H
#define SETTINGS_H

#include <QString>
#include <vector>
#include "ISettingsObserver.h"
using namespace std;

class Settings {

private:
    vector<ISettingsObserver*> observers;
public:
    QString theme;

    bool saveToJson(QString& path);
    bool loadFromJson(QString& path);

    void addObserver(ISettingsObserver* observer);
    void removeObserver(ISettingsObserver* observer);
    void notifyObservers();

    void setTheme(QString& newTheme);
};

#endif // SETTINGS_H
