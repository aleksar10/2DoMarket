#ifndef PRIORITYITERATOR_H
#define PRIORITYITERATOR_H

#include <QVector>
#include "ITaskIterator.h"

class PriorityIterator : public ITaskIterator {
private:
    QVector<Task*> tasks;
    int currentIndex = 0;

public:
    PriorityIterator(QVector<Task*> tasks);

    bool hasNext() override;
    Task* next() override;
};

#endif
