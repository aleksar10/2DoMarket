#include "cart.h"

void Cart::add(Task* task) {
    purchased.append(task);
    emit cartUpdated();
}

Task* Cart::remove(int index) {
    Task* task = purchased[index];
    purchased.removeAt(index);
    emit cartUpdated();
    return task;
}

QVector<Task*> Cart::getPurchased() {
    return purchased;
}

void Cart::clear() {
    purchased.clear();
}
