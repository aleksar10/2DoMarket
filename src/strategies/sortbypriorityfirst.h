#ifndef SORTBYPRIORITYFIRST_H
#define SORTBYPRIORITYFIRST_H

#include "ISortStrategy.h"
#include <algorithm>

class SortByPriorityFirst : public ISortStrategy {
private:
    static bool compare(Task* a, Task* b);

public:
    void sort(QVector<Task*>& tasks) override;
};

#endif // SORTBYPRIORITYFIRST_H
