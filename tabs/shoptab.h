#ifndef SHOPTAB_H
#define SHOPTAB_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QScrollArea>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QSpinBox>
#include <QCheckBox>
#include <QComboBox>
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>

#include "task.h"
#include "shop.h"
#include "cart.h"
#include "isettingsobserver.h"
#include "ITaskIterator.h"
#include "ISortStrategy.h"

class ShopTab : public QWidget, public ISettingsObserver {
    Q_OBJECT
private:
    QVBoxLayout* mainLayout;
    QHBoxLayout* topLayout;
    QScrollArea* scrollArea;
    QWidget* scrollContent;
    QVBoxLayout* scrollLayout;

    QPushButton* addTaskButton;
    QPushButton* sortButton;
    QComboBox* filterCombo;

    Shop* shop;
    Cart* cart;
    ISortStrategy* sortStrategy = nullptr;
    QString currentTheme;

    QWidget* createTaskWidget(Task* task, int index);
    void setupUi();
    void refreshUi();
    void applyFilter(QString& type);

public:
    ShopTab(Shop* shop, Cart* cart, QWidget* parent = nullptr);
    bool saveToJson(QString& path);
    bool loadFromJson(QString& path);
    void themeChanged(QString& theme) override;

public slots:
    void addTask();
    void addToCart(int idx);
    void sortTasks();
    void setSortStrategy(ISortStrategy* strategy);

    ITaskIterator* createPriceRangeIterator(double min, double max);
    ITaskIterator* createPriorityIterator();
    ITaskIterator* createSubstringIterator(QString& substring);
};

#endif // SHOPTAB_H
