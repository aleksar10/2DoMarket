#ifndef ISETTINGSOBSERVER_H
#define ISETTINGSOBSERVER_H

class ISettingsObserver {
public:
    ISettingsObserver();
    virtual void themeChanged() = 0;
};

#endif // ISETTINGSOBSERVER_H
