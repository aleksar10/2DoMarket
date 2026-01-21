#ifndef SUBSTRINGITERATOR_H
#define SUBSTRINGITERATOR_H

#include "ITaskIterator.h"
#include <QString>
#include <QVector>

class SubstringIterator : public ITaskIterator {
private:
    QVector<Task*> tasks;
    int currentIndex = 0;
    QString substring;

public:
    SubstringIterator(QVector<Task*> tasks, QString& substring);

    bool hasNext() override;
    Task* next() override;
};

#endif
