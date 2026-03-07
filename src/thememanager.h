#ifndef THEMEMANAGER_H
#define THEMEMANAGER_H

#include <QString>
#include <QMap>
#include <QWidget>

class ThemeManager {
private:
    QMap<QString, QString> darkStyles;
    QMap<QString, QString> lightStyles;

    ThemeManager();
public:
    static ThemeManager& instance();
    QString getStyle(const QString& widgetType, const QString& theme);
    void applyTheme(QWidget* widget, const QString& styleKey, const QString& theme);
};

#endif // THEMEMANAGER_H
