#ifndef ISETTINGSOBSERVER_H
#define ISETTINGSOBSERVER_H

class ISettingsObserver {
public:
    virtual ~ISettingsObserver() = default;
    virtual void themeChanged() = 0;
};

#endif // ISETTINGSOBSERVER_H
