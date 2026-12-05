#ifndef STACK_H
#define STACK_H

#include <vector>
#include <cstddef>

#include "UndoAction.h"
#include "Config.h"

using std::vector;
using std::size_t;

class Stack
{
private:
    vector<UndoAction> actions;

    size_t capacity;

public:
    explicit Stack(
        size_t maxCapacity = AppConfig::UNDO_STACK_CAPACITY
    );

    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    bool push(const UndoAction& action);
    bool pop(UndoAction& removedAction);
    bool peek(UndoAction& latestAction) const;

    bool isEmpty() const;
    bool isFull() const;

    size_t getSize() const;
    size_t getCapacity() const;

    vector<UndoAction> getAllActions() const;

    void clear();
};

#endif