#include "SubstringIterator.h"

SubstringIterator::SubstringIterator(QVector<Task*> tasks, QString& substring) {
    this->tasks = tasks;
    this->substring = substring;
}

bool SubstringIterator::hasNext() {
    while (currentIndex < tasks.size()) {
        Task* t = tasks[currentIndex];

        if (t->getName().contains(substring, Qt::CaseInsensitive))
            return true;

        currentIndex++;
    }
    return false;
}

Task* SubstringIterator::next() {
    if (!hasNext())
        return nullptr;

    return tasks[currentIndex++];
}
