#ifndef SORTBYNAMEASC_H
#define SORTBYNAMEASC_H

#include "ISortStrategy.h"
#include <algorithm>

class SortByNameAsc : public ISortStrategy {
private:
    static bool compare(Task* a, Task* b);

public:
    void sort(QVector<Task*>& tasks) override;
};

#endif // SORTBYNAMEASC_H
