#include "task.h"

Task::Task() {
    name = "";
    description = "";
    price = 0;
    completed = false;
    priority = false;
}

Task::Task(QString newName, QString newDescription, int newPrice) {
    name = newName;
    description = newDescription;
    price = newPrice;
    completed = false;
    priority = false;
}

QString Task::getName() {
    return name;
}

QString Task::getDescription() {
    return description;
}

int Task::getPrice() {
    return price;
}

bool Task::isCompleted() {
    return completed;
}

bool Task::isPriority() {
    return priority;
}

void Task::setName(QString& newName) {
    name = newName;
}

void Task::setDescription(QString& newDescription) {
    description = newDescription;
}

void Task::setPrice(int newPrice) {
    price = newPrice;
}

void Task::setCompleted(bool newCompleted) {
    completed = newCompleted;
}

void Task::setPriority(bool newPriority) {
    priority = newPriority;
}
