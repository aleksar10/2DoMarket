#ifndef SORTBYPRICEASC_H
#define SORTBYPRICEASC_H

#include "ISortStrategy.h"
#include <algorithm>

class SortByPriceAsc : public ISortStrategy {
private:
    static bool compare(Task* a, Task* b);

public:
    void sort(QVector<Task*>& tasks) override;
};

#endif // SORTBYPRICEASC_H
