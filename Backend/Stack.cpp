#include "Stack.h"

Stack::Stack(size_t maxCapacity)
{
    capacity = maxCapacity;
    actions.reserve(capacity);
}

bool Stack::push(const UndoAction& action)
{
    if (isFull())
    {
        return false;
    }

    actions.push_back(action);
    return true;
}

bool Stack::pop(UndoAction& removedAction)
{
    if (isEmpty())
    {
        return false;
    }

    removedAction = actions.back();
    actions.pop_back();

    return true;
}

bool Stack::peek(UndoAction& latestAction) const
{
    if (isEmpty())
    {
        return false;
    }

    latestAction = actions.back();
    return true;
}

bool Stack::isEmpty() const
{
    return actions.empty();
}

bool Stack::isFull() const
{
    return actions.size() >= capacity;
}

size_t Stack::getSize() const
{
    return actions.size();
}

size_t Stack::getCapacity() const
{
    return capacity;
}

vector<UndoAction> Stack::getAllActions() const
{
    return actions;
}

void Stack::clear()
{
    actions.clear();
}