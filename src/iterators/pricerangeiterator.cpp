#include "PriceRangeIterator.h"

PriceRangeIterator::PriceRangeIterator(QVector<Task*> tasks, double minPrice, double maxPrice) {
    this->tasks = tasks;
    currentIndex = 0;
    this->minPrice = minPrice;
    this->maxPrice = maxPrice;
}

bool PriceRangeIterator::hasNext() {
    while (currentIndex < tasks.size()) {
        Task* t = tasks[currentIndex];

        if (t->getPrice() >= minPrice && t->getPrice() <= maxPrice)
            return true;

        currentIndex++;
    }
    return false;
}

Task* PriceRangeIterator::next() {
    if (!hasNext())
        return nullptr;

    return tasks[currentIndex++];
}
