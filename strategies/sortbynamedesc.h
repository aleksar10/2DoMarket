#ifndef SORTBYNAMEDESC_H
#define SORTBYNAMEDESC_H

#include "ISortStrategy.h"
#include <algorithm>

class SortByNameDesc : public ISortStrategy {
private:
    static bool compare(Task* a, Task* b);

public:
    void sort(QVector<Task*>& tasks) override;
};

#endif // SORTBYNAMEDESC_H
