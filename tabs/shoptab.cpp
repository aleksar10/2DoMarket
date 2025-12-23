#include "shoptab.h"
#include "iterators/pricerangeiterator.h"
#include "iterators/priorityiterator.h"
#include "iterators/substringiterator.h"
#include <QLabel>

ShopTab::ShopTab(Shop* shop, Cart* cart, QWidget* parent)
    : QWidget(parent), shop(shop), cart(cart) {
    setupUi();
}

void ShopTab::addTask() {
    //only for testing purposes
    QString name = "new", desc = "desc";
    Task* task = new Task(name, desc, 10);
    shop->addTask(task);
    refreshUi();
}

void ShopTab::addToCart(int index) {
    Task* task = shop->transferToCart(index);
    if (task) {
        cart->add(task);
        refreshUi();
    }
}

void ShopTab::editTask(Task* task) {

}

void ShopTab::removeTask(Task* task) {

}

void ShopTab::sortTasks() {
    //if (sortStrategy)
        //sortStrategy->sort(shop->getTasks());
    refreshUi();
}

void ShopTab::setSortStrategy(ISortStrategy* strategy) {
    sortStrategy = strategy;
}

ITaskIterator* ShopTab::createPriceRangeIterator(double min, double max) {
    return new PriceRangeIterator(shop->getTasks(), min, max);
}

ITaskIterator* ShopTab::createPriorityIterator() {
    return new PriorityIterator(shop->getTasks());
}

ITaskIterator* ShopTab::createSubstringIterator(QString& substring) {
    return new SubstringIterator(shop->getTasks(), substring);
}


bool ShopTab::loadFromJson(QString& path) {
    return true;
}

bool ShopTab::saveToJson(QString& path) {
    return true;
}

void ShopTab::themeChanged() {

}

void ShopTab::setupUi() {
    mainLayout = new QVBoxLayout(this);

    addTaskButton = new QPushButton("➕ Add task to shop", this);
    mainLayout->addWidget(addTaskButton);

    connect(addTaskButton, &QPushButton::clicked,
            this, &ShopTab::addTask);

    scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);

    scrollContent = new QWidget(this);
    scrollLayout = new QVBoxLayout(scrollContent);
    scrollLayout->setAlignment(Qt::AlignTop);

    scrollArea->setWidget(scrollContent);
    mainLayout->addWidget(scrollArea);
}

void ShopTab::refreshUi() {
    QLayoutItem* item;
    while((item = scrollLayout->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }

    auto tasks = shop->getTasks();

    for(int i = 0; i < tasks.size(); ++i) {
        QWidget* row = new QWidget(this);
        QHBoxLayout* rowLayout = new QHBoxLayout(row);

        QLabel* label = new QLabel(tasks[i]->getName(), row);
        QPushButton* addToCartBtn = new QPushButton("🛒 Add to cart", row);

        connect(addToCartBtn, &QPushButton::clicked,
                this, [this, i]() { addToCart(i); });

        rowLayout->addWidget(label);
        rowLayout->addStretch();
        rowLayout->addWidget(addToCartBtn);

        scrollLayout->addWidget(row);
    }

    scrollLayout->addStretch();
}

