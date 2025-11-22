#include "ThemeManager.h"

ThemeManager& ThemeManager::instance()
{
    static ThemeManager instance;
    return instance;
}

QString ThemeManager::lightTheme() {
    return nullptr;
}

QString ThemeManager::darkTheme() {
    return nullptr;
}
