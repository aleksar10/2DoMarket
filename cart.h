#ifndef CART_H
#define CART_H

#include <QVector>
#include "task.h"

class Cart : public QObject {
    Q_OBJECT
private:
    QVector<Task*> purchased;

public:
    void add(Task* task);
    Task* remove(int index);
    QVector<Task*> getPurchased();
    void clear();

signals:
    void cartUpdated();
};

#endif // CART_H
