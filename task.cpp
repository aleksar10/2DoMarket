#include "task.h"


Task::Task() {
    name = "";
    description = "";
    completed = false;
    priority = false;
}

Task::Task(QString& name, QString& description) {

    this->name = name;
    this->description = description;
    this->completed = false;
    this->priority = false;
}

//getters/setters
