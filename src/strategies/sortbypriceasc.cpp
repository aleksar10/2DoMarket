#include "SortByPriceAsc.h"

bool SortByPriceAsc::compare(Task* a, Task* b) {
    return a->getPrice() < b->getPrice();
}

void SortByPriceAsc::sort(QVector<Task*>& tasks) {
    std::sort(tasks.begin(), tasks.end(), SortByPriceAsc::compare);
}
