#include "PriorityIterator.h"

PriorityIterator::PriorityIterator(QVector<Task*> tasks) {
    this->tasks = tasks;
}

bool PriorityIterator::hasNext() {
    while (currentIndex < tasks.size()) {
        Task* t = tasks[currentIndex];

        if (t->isPriority())
            return true;

        currentIndex++;
    }
    return false;
}

Task* PriorityIterator::next() {
    if (!hasNext())
        return nullptr;

    return tasks[currentIndex++];
}
