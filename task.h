#ifndef TASK_H
#define TASK_H

#include <QString>
#include <QJsonObject>

class Task {
private:
    QString name;
    QString description;
    int price;
    bool completed;
    bool priority;

public:
    Task();
    Task(QString name, QString description, int price);

    QString getName();
    QString getDescription();
    int getPrice();
    bool isCompleted();
    bool isPriority();

    void setName(QString& newName);
    void setDescription(QString& newDescription);
    void setPrice(int newPrice);
    void setCompleted(bool completed);
    void setPriority(bool priority);
};

#endif // TASK_H
