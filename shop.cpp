#include "shop.h"

void Shop::addTask(Task* task) {
    tasks.append(task);
    emit shopUpdated();
}

Task* Shop::transferToCart(int index) {
    Task* task = tasks[index];
    tasks.removeAt(index);
    return task;
}

void Shop::returnFromCart(Task* task) {
    tasks.append(task);
    emit shopUpdated();
}

void Shop::editTask(int index, Task* toEdit) {
    tasks[index] = toEdit;
}

void Shop::removeTask(int index) {
    tasks.removeAt(index);
}

QVector<Task*> Shop::getTasks() {
    return tasks;
}
