#ifndef SHOPTAB_H
#define SHOPTAB_H

#include <QWidget>
#include <QVBoxLayout>
#include <QScrollArea>
#include <QPushButton>
#include <QVector>
#include "../task.h"
#include "../shop.h"
#include "isettingsobserver.h"
#include "ITaskIterator.h"
#include "ISortStrategy.h"

class ShopTab : public QWidget, public ISettingsObserver {
    Q_OBJECT

private:
    QVBoxLayout* layout;
    QScrollArea* scrollArea;
    QPushButton* addTaskButton;
    Shop* shop;
    ISortStrategy* sortStrategy = nullptr;

    void setupUi();
    void refreshUi();

public:
    bool saveToJson(QString& path);
    bool loadFromJson(QString& path);
    void themeChanged() override;

public slots:
    void addTask();
    void editTask(Task* task);
    void removeTask(Task* task);
    void sortTasks();
    void setSortStrategy(ISortStrategy* strategy);

    ITaskIterator* createPriceRangeIterator(double min, double max);
    ITaskIterator* createPriorityIterator(bool onlyPriority);
    ITaskIterator* createSubstringIterator(QString& substring);
};

#endif // SHOPTAB_H
