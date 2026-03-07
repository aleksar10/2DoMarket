#include "SortByNoPriorityFirst.h"

bool SortByNoPriorityFirst::compare(Task* a, Task* b) {
    return !a->isPriority() && b->isPriority();
}

void SortByNoPriorityFirst::sort(QVector<Task*>& tasks) {
    std::sort(tasks.begin(), tasks.end(), SortByNoPriorityFirst::compare);
}
