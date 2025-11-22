#ifndef TASK_H
#define TASK_H

#include <QString>
#include <QJsonObject>

class Task {
private:
    QString name;
    QString description;
    bool completed;
    bool priority;

public:
    Task();
    Task(QString& name, QString& description);

    QString getName();
    QString getDescription();
    bool isCompleted();
    bool isPriority();

    void setName(QString& newName);
    void setDescription(QString& newDescription);
    void setCompleted(bool completed);
    void setPriority(bool completed);
};

#endif // TASK_H
