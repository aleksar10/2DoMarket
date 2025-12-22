#ifndef SHOP_H
#define SHOP_H

#include <QVector>
#include <QString>
#include "task.h"

class Shop {
private:
    QVector<Task*> tasks;

public:
    Shop();
    void addTask(Task* task);
    void editTask(int index, Task* toEdit);
    void removeTask(int index);
    QVector<Task*> getTasks();

    void sortTasks();
};

#endif // SHOP_H
