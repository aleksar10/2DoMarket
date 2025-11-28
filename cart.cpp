#include "cart.h"

void Cart::add(Task* task) {
    purchased.append(task);
}

void Cart::remove(Task* task) {
    purchased.removeOne(task);
}

void Cart::clear() {
    purchased.clear();
}

QVector<Task*> Cart::getPurchased() {
    return purchased;
}
