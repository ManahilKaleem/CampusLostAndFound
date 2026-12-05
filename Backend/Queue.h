
#ifndef QUEUE_H
#define QUEUE_H

#include <vector>
#include <cstddef>

#include "Claim.h"
#include "Config.h"

using std::vector;
using std::size_t;

class Queue
{
private:
    vector<Claim> claims;

    size_t frontIndex;
    size_t rearIndex;
    size_t currentSize;
    size_t capacity;

public:
    // Constructor
    explicit Queue(
        size_t maxCapacity = AppConfig::CLAIM_QUEUE_CAPACITY
    );

    // Prevent accidental shallow copying
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    // Basic queue operations
    bool Enqueue(const Claim& claim);
    bool Dequeue(Claim& removedClaim);
    bool peek(Claim& nextClaim) const;

    // Queue information
    bool isEmpty() const;
    bool isFull() const;
    size_t getSize() const;
    size_t getCapacity() const;

    // Claim searching
    bool containsClaim(int claimId) const;

    // Informational check only:
    // Multiple claims for the same item are allowed.
    bool containsItemClaim(int itemId) const;

    bool getClaimById(
        int claimId,
        Claim& result
    ) const;

    // Remove a reviewed claim while preserving
    // the FIFO order of all remaining claims.
    bool removeClaim(
        int claimId,
        Claim* removedClaim = nullptr
    );

    // Retrieve pending claims in FIFO order
    vector<Claim> getAllClaims() const;

    // Clear queue
    void clear();
};

#endif
