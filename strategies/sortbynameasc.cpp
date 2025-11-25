#include "SortByNameAsc.h"

bool SortByNameAsc::compare(Task* a, Task* b) {
    return a->getName() < b->getName();
}

void SortByNameAsc::sort(QVector<Task*>& tasks) {
    std::sort(tasks.begin(), tasks.end(), SortByNameAsc::compare);
}
