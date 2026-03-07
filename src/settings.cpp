#include "settings.h"

Settings::Settings() {
    theme = "dark";
}

void Settings::addObserver(ISettingsObserver* observer) {
    if (!observers.contains(observer))
        observers.append(observer);
}

void Settings::removeObserver(ISettingsObserver* observer) {
    observers.removeAll(observer);
}

void Settings::notifyObservers(QString& theme) {
    for (ISettingsObserver* observer : observers)
        observer->themeChanged(theme);
}

void Settings::setTheme(const QString& newTheme) {
    if (theme != newTheme) {
        theme = newTheme;
        notifyObservers(theme);
    }
}

QString Settings::getTheme() {
    return theme;
}
