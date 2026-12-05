#include "Queue.h"

Queue::Queue(size_t maxCapacity)
{
    capacity = maxCapacity;

    frontIndex = 0;
    rearIndex = 0;
    currentSize = 0;

    claims.resize(capacity);
}

bool Queue::Enqueue(const Claim& claim)
{
    if (isFull() || claim.claimId <= 0)
    {
        return false;
    }

    if (containsClaim(claim.claimId))
    {
        return false;
    }

    claims[rearIndex] = claim;

    rearIndex = (rearIndex + 1) % capacity;
    currentSize++;

    return true;
}

bool Queue::Dequeue(Claim& removedClaim)
{
    if (isEmpty())
    {
        return false;
    }

    removedClaim = claims[frontIndex];

    frontIndex = (frontIndex + 1) % capacity;
    currentSize--;

    if (currentSize == 0)
    {
        frontIndex = 0;
        rearIndex = 0;
    }

    return true;
}

bool Queue::peek(Claim& nextClaim) const
{
    if (isEmpty())
    {
        return false;
    }

    nextClaim = claims[frontIndex];
    return true;
}

bool Queue::isEmpty() const
{
    return currentSize == 0;
}

bool Queue::isFull() const
{
    return currentSize >= capacity;
}

size_t Queue::getSize() const
{
    return currentSize;
}

size_t Queue::getCapacity() const
{
    return capacity;
}

bool Queue::containsClaim(int claimId) const
{
    for (size_t i = 0; i < currentSize; i++)
    {
        size_t index = (frontIndex + i) % capacity;

        if (claims[index].claimId == claimId)
        {
            return true;
        }
    }

    return false;
}

bool Queue::containsItemClaim(int itemId) const
{
    for (size_t i = 0; i < currentSize; i++)
    {
        size_t index = (frontIndex + i) % capacity;

        if (claims[index].itemId == itemId)
        {
            return true;
        }
    }

    return false;
}

bool Queue::getClaimById(
    int claimId,
    Claim& result
) const
{
    for (size_t i = 0; i < currentSize; i++)
    {
        size_t index = (frontIndex + i) % capacity;

        if (claims[index].claimId == claimId)
        {
            result = claims[index];
            return true;
        }
    }

    return false;
}

bool Queue::removeClaim(
    int claimId,
    Claim* removedClaim
)
{
    if (isEmpty())
    {
        return false;
    }

    vector<Claim> remainingClaims;
    remainingClaims.reserve(capacity);

    bool found = false;

    for (size_t i = 0; i < currentSize; i++)
    {
        size_t index = (frontIndex + i) % capacity;

        if (claims[index].claimId == claimId)
        {
            if (removedClaim != nullptr)
            {
                *removedClaim = claims[index];
            }

            found = true;
        }
        else
        {
            remainingClaims.push_back(claims[index]);
        }
    }

    if (!found)
    {
        return false;
    }

    for (size_t i = 0; i < capacity; i++)
    {
        claims[i] = Claim();
    }

    for (size_t i = 0; i < remainingClaims.size(); i++)
    {
        claims[i] = remainingClaims[i];
    }

    frontIndex = 0;
    currentSize = remainingClaims.size();
    rearIndex = currentSize % capacity;

    return true;
}

vector<Claim> Queue::getAllClaims() const
{
    vector<Claim> result;
    result.reserve(currentSize);

    for (size_t i = 0; i < currentSize; i++)
    {
        size_t index = (frontIndex + i) % capacity;
        result.push_back(claims[index]);
    }

    return result;
}

void Queue::clear()
{
    for (size_t i = 0; i < capacity; i++)
    {
        claims[i] = Claim();
    }

    frontIndex = 0;
    rearIndex = 0;
    currentSize = 0;
}