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

class ShopTab : public QWidget, public ISettingsObserver {
    Q_OBJECT

private:
    QVBoxLayout* layout;
    QScrollArea* scrollArea;
    QPushButton* addTaskButton;
    Shop* shop;

    void setupUi();
    void connectSignals();

public:
    ShopTab(QWidget* parent = nullptr);
    bool saveToJson(const QString& path);
    bool loadFromJson(const QString& path);
    void themeChanged() override;

public slots:
    void addTask();
    void editTask(Task* task);
};

#endif // SHOPTAB_H
