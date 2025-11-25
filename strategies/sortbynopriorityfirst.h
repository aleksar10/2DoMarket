#ifndef SORTBYNOPRIORITYFIRST_H
#define SORTBYNOPRIORITYFIRST_H

#include "ISortStrategy.h"
#include <algorithm>

class SortByNoPriorityFirst : public ISortStrategy {
private:
    static bool compare(Task* a, Task* b);

public:
    void sort(QVector<Task*>& tasks) override;
};

#endif // SORTBYNOPRIORITYFIRST_H
