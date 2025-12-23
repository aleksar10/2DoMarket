#include "cart.h"

void Cart::add(Task* task) {
    purchased.append(task);
}

Task* Cart::remove(int index) {
    Task* task = purchased[index];
    purchased.removeAt(index);
    return task;
}

QVector<Task*> Cart::getPurchased() {
    return purchased;
}
