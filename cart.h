#ifndef CART_H
#define CART_H

#include <QVector>
#include "task.h"

class Cart {
private:

    QVector<Task*> purchased;
public:

    Cart();
    void add(Task* task);
    void remove(Task* task);
    void clear();
    QVector<Task*>* getPurchased();
};

#endif // CART_H
