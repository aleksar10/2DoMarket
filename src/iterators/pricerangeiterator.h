#ifndef PRICERANGEITERATOR_H
#define PRICERANGEITERATOR_H

#include "ITaskIterator.h"
#include <QVector>

class PriceRangeIterator : public ITaskIterator {
private:
    QVector<Task*> tasks;
    int currentIndex;
    double minPrice;
    double maxPrice;

public:
    PriceRangeIterator(QVector<Task*> tasks, double min, double max);

    bool hasNext() override;
    Task* next() override;
};

#endif
