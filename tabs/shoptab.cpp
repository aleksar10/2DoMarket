#include "shoptab.h"
#include "iterators/pricerangeiterator.h"
#include "iterators/priorityiterator.h"
#include "iterators/substringiterator.h"
#include <QLabel>
#include <QIntValidator>

ShopTab::ShopTab(Shop* shop, Cart* cart, QWidget* parent) : QWidget(parent), shop(shop), cart(cart) {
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

QWidget* ShopTab::createTaskWidget(Task* task, int index) {
    QWidget* taskWidget = new QWidget(this);

    QHBoxLayout* layout = new QHBoxLayout(taskWidget);

    QLabel* nameLabel = new QLabel(task->getName(), taskWidget);
    QLabel* priceLabel = new QLabel(QString::number(task->getPrice()), taskWidget);
    QLabel* priorityLabel = new QLabel(task->isPriority() ? "!" : "", taskWidget);

    QLineEdit* nameEdit = new QLineEdit(task->getName(), taskWidget);
    nameEdit->setVisible(false);

    QLineEdit* priceEdit = new QLineEdit(QString::number(task->getPrice()), taskWidget);
    priceEdit->setValidator(new QIntValidator(0, 100000, priceEdit));
    priceEdit->setVisible(false);

    QCheckBox* priorityCheck = new QCheckBox("Priority", taskWidget);
    priorityCheck->setChecked(task->isPriority());
    priorityCheck->setVisible(false);

    QPushButton* editBtn = new QPushButton("Edit", taskWidget);
    QPushButton* addToCartBtn = new QPushButton("🛒", taskWidget);
    QPushButton* deleteBtn   = new QPushButton("🗑", taskWidget);

    connect(editBtn, &QPushButton::clicked, this,
            [=]() {
                bool editing = nameEdit->isVisible();

                nameEdit->setVisible(!editing);
                priceEdit->setVisible(!editing);
                priorityCheck->setVisible(!editing);

                nameLabel->setVisible(editing);
                priceLabel->setVisible(editing);
                priorityLabel->setVisible(editing);

                editBtn->setText(editing ? "Edit" : "Save");

                if (editing) {
                    QString newName = nameEdit->text();
                    task->setName(newName);
                    task->setPrice(priceEdit->text().toInt());
                    task->setPriority(priorityCheck->isChecked());

                    nameLabel->setText(task->getName());
                    priceLabel->setText(QString::number(task->getPrice()));
                    priorityLabel->setText(task->isPriority() ? "!" : "");
                }
            }
            );

    connect(addToCartBtn, &QPushButton::clicked, this,
            [this, index]() { addToCart(index); });

    connect(deleteBtn, &QPushButton::clicked, this,
            [this, index]() { shop->removeTask(index); refreshUi(); });


    layout->addWidget(priorityLabel);
    layout->addWidget(priorityCheck);
    layout->addWidget(nameLabel);
    layout->addWidget(nameEdit);
    layout->addWidget(priceLabel);
    layout->addWidget(priceEdit);
    layout->addStretch();
    layout->addWidget(editBtn);
    layout->addWidget(addToCartBtn);
    layout->addWidget(deleteBtn);

    return taskWidget;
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

    connect(shop, &Shop::shopUpdated, this, &ShopTab::refreshUi);
}

void ShopTab::refreshUi() {
    QLayoutItem* item;
    while ((item = scrollLayout->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }

    const QVector<Task*>& tasks = shop->getTasks();

    for (int i = 0; i < tasks.size(); ++i) {
        QWidget* taskWidget = createTaskWidget(tasks[i], i);
        scrollLayout->addWidget(taskWidget);
    }

    scrollLayout->addStretch();
}

