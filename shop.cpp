#include "shop.h"

Shop::Shop() {}
void Shop::addTask(Task* task) {

}
void Shop::editTask(int index, Task* updated) {

}
void Shop::removeTask(int index) {

}


void Shop::setSortStrategy(ISortStrategy* strategy) {

}
void Shop::sortTasks() {

}

ITaskIterator* Shop::createPriceRangeIterator(double min, double max) {
    return nullptr;
}
ITaskIterator* Shop::createPriorityIterator(bool onlyPriority) {
    return nullptr;
}
ITaskIterator* Shop::createSubstringIterator(QString& substring) {
    return nullptr;
}
