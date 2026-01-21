#include "task.h"

Task::Task() {
    name = "";
    price = 0;
    completed = false;
    priority = false;
}

Task::Task(QString newName, int newPrice) {
    name = newName;
    price = newPrice;
    completed = false;
    priority = false;
}

QString Task::getName() {
    return name;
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

void Task::setPrice(int newPrice) {
    price = newPrice;
}

void Task::setCompleted(bool newCompleted) {
    completed = newCompleted;
}

void Task::setPriority(bool newPriority) {
    priority = newPriority;
}
