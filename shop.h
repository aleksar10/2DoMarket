#ifndef SHOP_H
#define SHOP_H

#include <QVector>
#include <QString>
#include "task.h"

class Shop : public QObject {
    Q_OBJECT
private:
    QVector<Task*> tasks;

public:
    void addTask(Task* task);
    Task* transferToCart(int idx);
    void returnFromCart(Task* task);

    void editTask(int index, Task* toEdit);
    void removeTask(int index);
    QVector<Task*> getTasks();

signals:
    void shopUpdated();
};

#endif // SHOP_H
