#ifndef SORTBYPRICEDESC_H
#define SORTBYPRICEDESC_H

#include "ISortStrategy.h"
#include <algorithm>

class SortByPriceDesc : public ISortStrategy {
private:
    static bool compare(Task* a, Task* b);

public:
    void sort(QVector<Task*>& tasks) override;
};

#endif // SORTBYPRICEDESC_H
