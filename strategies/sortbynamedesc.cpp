#include "SortByNameDesc.h"

bool SortByNameDesc::compare(Task* a, Task* b) {
    return a->getName() > b->getName();
}

void SortByNameDesc::sort(QVector<Task*>& tasks) {
    std::sort(tasks.begin(), tasks.end(), SortByNameDesc::compare);
}
