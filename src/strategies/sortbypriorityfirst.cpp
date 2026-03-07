#include "SortByPriorityFirst.h"

bool SortByPriorityFirst::compare(Task* a, Task* b) {
    return a->isPriority() && !b->isPriority();
}

void SortByPriorityFirst::sort(QVector<Task*>& tasks) {
    std::sort(tasks.begin(), tasks.end(), SortByPriorityFirst::compare);
}
