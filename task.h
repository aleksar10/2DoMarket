#ifndef TASK_H
#define TASK_H

#include <QString>
#include <QJsonObject>

class Task {
public:
    QString name;
    QString description;
    bool completed;
    bool Priority;

    //konstruktor domyslny z boolami na false;

    Task(const QString& name, const QString& description);// tu trzeba tez ustawic boole
};

#endif // TASK_H
