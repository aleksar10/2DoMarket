#ifndef THEMEMANAGER_H
#define THEMEMANAGER_H

#include <QString>

class ThemeManager {
public:
    static ThemeManager& instance();

    QString lightTheme();
    QString darkTheme();
};

#endif // THEMEMANAGER_H
