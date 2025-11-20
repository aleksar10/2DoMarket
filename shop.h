#ifndef SHOP_H
#define SHOP_H

#include <QVector>
#include <QString>
#include "task.h"
#include "ISortStrategy.h"
#include "ITaskIterator.h"

class Shop{
private:
    ISortStrategy* sortStrategy = nullptr;
    QVector<Task*> tasks;

public:
    void addTask(Task* task);
    void editTask(int index, Task* updated);
    void removeTask(int index);

    bool saveToJson(QString& path);
    bool loadFromJson(QString& path);

    void setSortStrategy(ISortStrategy* strategy);
    void sortTasks();

    ITaskIterator* createPriceRangeIterator(double min, double max);
    ITaskIterator* createPriorityIterator(bool onlyPriority);
    ITaskIterator* createSubstringIterator(QString& substring);
};

#endif // SHOP_H
