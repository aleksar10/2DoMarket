#include "SortByPriceDesc.h"

bool SortByPriceDesc::compare(Task* a, Task* b) {
    return a->getPrice() > b->getPrice();
}

void SortByPriceDesc::sort(QVector<Task*>& tasks) {
    std::sort(tasks.begin(), tasks.end(), SortByPriceDesc::compare);
}
