#ifndef CART_H
#define CART_H

#include <QVector>
#include "task.h"

class Cart {
private:
    QVector<Task*> purchased;

public:
    void add(Task* task);
    Task* remove(int index);
    QVector<Task*> getPurchased();
};

#endif // CART_H
