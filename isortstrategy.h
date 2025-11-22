#ifndef ISORTSTRATEGY_H
#define ISORTSTRATEGY_H

#include <QVector>
#include "task.h"

class ISortStrategy {
public:
    ISortStrategy();
    virtual ~ISortStrategy() = default;
    virtual void sort(QVector<Task*>& tasks) = 0;
};

#endif // ISORTSTRATEGY_H
