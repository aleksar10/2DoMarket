#ifndef TASK_H
#define TASK_H

#include <QString>
#include <QObject>

class Task {
private:
    QString name;
    int price;
    bool completed;
    bool priority;

public:
    Task();
    Task(QString name, int price);

    QString getName();
    int getPrice();
    bool isCompleted();
    bool isPriority();

    void setName(QString& newName);
    void setPrice(int newPrice);
    void setCompleted(bool completed);
    void setPriority(bool priority);
};

#endif // TASK_H
