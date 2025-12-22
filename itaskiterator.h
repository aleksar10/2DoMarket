#ifndef ITASKITERATOR_H
#define ITASKITERATOR_H

#include "task.h"

class ITaskIterator {
public:
    ITaskIterator();
    virtual bool hasNext() = 0;
    virtual Task* next() = 0;
};

#endif // ITASKITERATOR_H
