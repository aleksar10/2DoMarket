#include "shoptab.h"
#include "thememanager.h"
#include "iterators/pricerangeiterator.h"
#include "iterators/priorityiterator.h"
#include "iterators/substringiterator.h"
#include "strategies/sortbynameasc.h"
#include "strategies/sortbynamedesc.h"
#include "strategies/sortbynopriorityfirst.h"
#include "strategies/sortbypriceasc.h"
#include "strategies/sortbypricedesc.h"
#include "strategies/sortbypriorityfirst.h"
#include <QLabel>
#include <QIntValidator>
#include <QMenu>
#include <QInputDialog>

ShopTab::ShopTab(Shop* shop, Cart* cart, QWidget* parent)
    : QWidget(parent), shop(shop), cart(cart) {
    currentTheme = "dark";
    setupUi();

    QString path = "tasks.json";
    loadFromJson(path);

    refreshUi();
}

void ShopTab::addTask() {
    static int counter = 1;
    QString name = QString("Task %1").arg(counter);
    QString desc = QString("Description %1").arg(counter);
    double price = 5.0 * counter;
    Task* task = new Task(name, price);
    shop->addTask(task);
    counter++;
    refreshUi();
}

void ShopTab::addToCart(int index) {
    Task* task = shop->transferToCart(index);
    if (task) {
        cart->add(task);
        refreshUi();
    }
}

void ShopTab::sortTasks() {
    if (sortStrategy)
        sortStrategy->sort(shop->getTasks());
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
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) return false;

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isArray()) return false;

    QJsonArray tasksArray = doc.array();
    shop->getTasks().clear();

    for (const QJsonValue& val : tasksArray) {
        if (val.isObject()) {
            QJsonObject obj = val.toObject();
            Task* task = new Task(obj["name"].toString(), obj["price"].toInt());
            task->setPriority(obj["priority"].toBool());
            task->setCompleted(obj["completed"].toBool());
            shop->addTask(task);
        }
    }

    refreshUi();
    return true;
}


bool ShopTab::saveToJson(QString& path) {
    QJsonArray tasksArray;

    for (Task* task : shop->getTasks()) {
        QJsonObject obj;
        obj["name"] = task->getName();
        obj["price"] = task->getPrice();
        obj["priority"] = task->isPriority();
        obj["completed"] = task->isCompleted();
        tasksArray.append(obj);
    }

    QJsonDocument doc(tasksArray);
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly))
        return false;
    file.write(doc.toJson());
    file.close();
    return true;
}









void ShopTab::themeChanged(QString& theme) {
    currentTheme = theme;
    refreshUi();
}

void ShopTab::setupUi() {
    setAutoFillBackground(true);
    mainLayout = new QVBoxLayout(this);

    topLayout = new QHBoxLayout();
    addTaskButton = new QPushButton("Add task to shop", this);
    topLayout->addWidget(addTaskButton, 0, Qt::AlignLeft);

    sortButton = new QPushButton("Sort", this);
    QMenu* sortMenu = new QMenu(this);
    sortMenu->addAction("Name Ascending", [this]() { setSortStrategy(new SortByNameAsc()); sortTasks(); });
    sortMenu->addAction("Name Descending", [this]() { setSortStrategy(new SortByNameDesc()); sortTasks(); });
    sortMenu->addAction("Price Ascending", [this]() { setSortStrategy(new SortByPriceAsc()); sortTasks(); });
    sortMenu->addAction("Price Descending", [this]() { setSortStrategy(new SortByPriceDesc()); sortTasks(); });
    sortMenu->addAction("Priority First", [this]() { setSortStrategy(new SortByPriorityFirst()); sortTasks(); });
    sortMenu->addAction("No Priority First", [this]() { setSortStrategy(new SortByNoPriorityFirst()); sortTasks(); });
    sortButton->setMenu(sortMenu);
    topLayout->addWidget(sortButton, 0, Qt::AlignRight);

    filterCombo = new QComboBox(this);
    filterCombo->addItem("All Tasks");
    filterCombo->addItem("Price Range...");
    filterCombo->addItem("Priority Tasks");
    filterCombo->addItem("Name contains...");
    topLayout->addWidget(filterCombo, 0, Qt::AlignRight);

    mainLayout->addLayout(topLayout);

    scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    scrollContent = new QWidget(this);
    scrollLayout = new QVBoxLayout(scrollContent);
    scrollLayout->setAlignment(Qt::AlignTop);
    scrollArea->setWidget(scrollContent);
    mainLayout->addWidget(scrollArea);

    connect(addTaskButton, &QPushButton::clicked, this, &ShopTab::addTask);
    connect(shop, &Shop::shopUpdated, this, [this]() {
        refreshUi();
        QString path = "tasks.json";
        saveToJson(path);
    });

    connect(filterCombo, QOverload<int>::of(&QComboBox::activated), this, [this](int index) {
        QString text = filterCombo->itemText(index);
        applyFilter(text);
    });
}

void ShopTab::applyFilter(QString& text) {
    ITaskIterator* iterator = nullptr;

    if (text == "All Tasks") {
        refreshUi();
        return;
    } else if (text == "Price Range...") {
        bool ok1, ok2;
        int min = QInputDialog::getInt(this, "Price Range", "Min Price:", 0, 0, 100000, 1, &ok1);
        int max = QInputDialog::getInt(this, "Price Range", "Max Price:", 100, 0, 100000, 1, &ok2);
        if (!ok1 || !ok2)
            return;
        iterator = createPriceRangeIterator(min, max);
    } else if (text == "Priority Tasks") {
        iterator = createPriorityIterator();
    } else if (text == "Name contains...") {
        bool ok;
        QString substring = QInputDialog::getText(this, "Filter by Name", "Contains substring:", QLineEdit::Normal, "", &ok);
        if (!ok || substring.isEmpty())
            return;
        iterator = createSubstringIterator(substring);
    }

    if (iterator) {
        QLayoutItem* item;
        while ((item = scrollLayout->takeAt(0)) != nullptr) {
            delete item->widget();
            delete item;
        }

        int index = 0;
        while (iterator->hasNext()) {
            Task* task = iterator->next();
            scrollLayout->addWidget(createTaskWidget(task, index++));
        }
        scrollLayout->addStretch();
    }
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
    QPushButton* deleteBtn = new QPushButton("🗑", taskWidget);
    deleteBtn->setVisible(false);

    ThemeManager& tm = ThemeManager::instance();
    tm.applyTheme(taskWidget,    "Root",          currentTheme);
    tm.applyTheme(nameLabel,     "Label",         currentTheme);
    tm.applyTheme(priceLabel,    "Label",         currentTheme);
    tm.applyTheme(priorityLabel, "Label",         currentTheme);
    tm.applyTheme(nameEdit,      "LineEdit",      currentTheme);
    tm.applyTheme(priceEdit,     "LineEdit",      currentTheme);
    tm.applyTheme(priorityCheck, "CheckBox",      currentTheme);
    tm.applyTheme(editBtn,       "Button",        currentTheme);
    tm.applyTheme(addToCartBtn,  "Button",        currentTheme);
    tm.applyTheme(deleteBtn,     "DangerButton",  currentTheme);

    connect(editBtn, &QPushButton::clicked, this, [=]() {
        bool editing = nameEdit->isVisible();
        nameEdit->setVisible(!editing);
        priceEdit->setVisible(!editing);
        priorityCheck->setVisible(!editing);
        deleteBtn->setVisible(!editing);
        nameLabel->setVisible(editing);
        priceLabel->setVisible(editing);
        priorityLabel->setVisible(editing);
        editBtn->setText(editing ? "Edit" : "Save");

        if (editing) {
            QString txt = nameEdit->text();
            task->setName(txt);
            task->setPrice(priceEdit->text().toInt());
            task->setPriority(priorityCheck->isChecked());

            nameLabel->setText(task->getName());
            priceLabel->setText(QString::number(task->getPrice()));
            priorityLabel->setText(task->isPriority() ? "!" : "");

            QString path = "tasks.json";
            saveToJson(path);
        }
    });

    connect(deleteBtn, &QPushButton::clicked, this, [=]() {
        shop->removeTask(index);
        refreshUi();
        QString path = "tasks.json";
        saveToJson(path);
    });

    connect(addToCartBtn, &QPushButton::clicked, this, [=]() {
        addToCart(index);
        QString path = "tasks.json";
        saveToJson(path);
    });

    layout->addWidget(priorityLabel);
    layout->addWidget(priorityCheck);
    layout->addWidget(nameLabel);
    layout->addWidget(nameEdit);
    layout->addWidget(priceLabel);
    layout->addWidget(priceEdit);
    layout->addStretch();
    layout->addWidget(editBtn);
    layout->addWidget(deleteBtn);
    layout->addWidget(addToCartBtn);

    tm.applyTheme(taskWidget, "TaskWidget", currentTheme);
    return taskWidget;
}

void ShopTab::refreshUi() {
    QLayoutItem* item;
    while ((item = scrollLayout->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }

    const QVector<Task*>& tasks = shop->getTasks();
    for (int i = 0; i < tasks.size(); ++i)
        scrollLayout->addWidget(createTaskWidget(tasks[i], i));
    scrollLayout->addStretch();

    ThemeManager& tm = ThemeManager::instance();
    tm.applyTheme(this,          "Root",     currentTheme);
    tm.applyTheme(addTaskButton, "Button",   currentTheme);
    tm.applyTheme(sortButton,    "Button",   currentTheme);
    tm.applyTheme(filterCombo,   "ComboBox", currentTheme);
}
