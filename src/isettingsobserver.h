#ifndef ISETTINGSOBSERVER_H
#define ISETTINGSOBSERVER_H

#include <QString>

class ISettingsObserver {
public:
    virtual void themeChanged(QString& theme) = 0;
};

#endif // ISETTINGSOBSERVER_H
