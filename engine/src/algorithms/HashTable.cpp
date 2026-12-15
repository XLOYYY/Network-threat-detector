
#include "HashTable.h"

#include <algorithm>
#include <stdexcept>

HashTable::HashTable(std::size_t initialCapacity)
    : table(std::max<std::size_t>(initialCapacity, 8)) {
}

// FNV-1a hash function
std::size_t HashTable::hashFunction(const std::string& key) {
    std::size_t hash = 2166136261u;

    for (unsigned char c : key) {
        hash ^= c;
        hash *= 16777619u;
    }

    return hash;
}

void HashTable::ensureCapacity() {
    const double loadFactor =
        static_cast<double>(elementCount + deletedCount + 1)
        / table.size();

    if (loadFactor >= 0.7) {
        resize(table.size() * 2);
    }
}

void HashTable::resize(std::size_t newCapacity) {
    std::vector<Entry> oldTable = std::move(table);

    table.clear();
    table.resize(newCapacity);

    elementCount = 0;
    deletedCount = 0;

    for (const auto& entry : oldTable) {
        if (entry.state == State::Occupied) {
            insertRecord(entry.record);
        }
    }
}

std::size_t HashTable::findIndex(const std::string& ip) const {
    const std::size_t start = hashFunction(ip) % table.size();

    for (std::size_t i = 0; i < table.size(); ++i) {
        const std::size_t index = (start + i) % table.size();

        if (table[index].state == State::Empty) {
            return table.size();
        }

        if (table[index].state == State::Occupied &&
            table[index].record.ip == ip) {
            return index;
        }
    }

    return table.size();
}

void HashTable::insertRecord(const IPRecord& record) {
    const std::size_t start =
        hashFunction(record.ip) % table.size();

    std::size_t firstDeleted = table.size();

    for (std::size_t i = 0; i < table.size(); ++i) {
        const std::size_t index = (start + i) % table.size();

        if (table[index].state == State::Occupied) {
            if (table[index].record.ip == record.ip) {
                table[index].record = record;
                return;
            }
            continue;
        }

        if (table[index].state == State::Deleted) {
            if (firstDeleted == table.size()) {
                firstDeleted = index;
            }
            continue;
        }

        // Empty slot
        const std::size_t target =
            firstDeleted != table.size() ? firstDeleted : index;

        if (table[target].state == State::Deleted) {
            --deletedCount;
        }

        table[target].record = record;
        table[target].state = State::Occupied;
        ++elementCount;
        return;
    }

    // Reuse a tombstone if no empty slot exists.
    if (firstDeleted != table.size()) {
        table[firstDeleted].record = record;
        table[firstDeleted].state = State::Occupied;
        --deletedCount;
        ++elementCount;
        return;
    }

    resize(table.size() * 2);
    insertRecord(record);
}

void HashTable::insertOrUpdateThreat(const std::string& ip) {
    if (ip.empty()) {
        return;
    }

    IPRecord* existing = find(ip);

    if (existing != nullptr) {
        ++existing->threatCount;
        existing->reputation =
            std::max(0, existing->reputation - 10);
        return;
    }

    ensureCapacity();

    IPRecord record;
    record.ip = ip;
    record.threatCount = 1;
    record.reputation = 90;

    insertRecord(record);
}

IPRecord* HashTable::find(const std::string& ip) {
    const std::size_t index = findIndex(ip);

    if (index == table.size()) {
        return nullptr;
    }

    return &table[index].record;
}

const IPRecord* HashTable::find(const std::string& ip) const {
    const std::size_t index = findIndex(ip);

    if (index == table.size()) {
        return nullptr;
    }

    return &table[index].record;
}

bool HashTable::contains(const std::string& ip) const {
    return find(ip) != nullptr;
}

bool HashTable::remove(const std::string& ip) {
    const std::size_t index = findIndex(ip);

    if (index == table.size()) {
        return false;
    }

    table[index].state = State::Deleted;
    --elementCount;
    ++deletedCount;

    return true;
}

std::size_t HashTable::size() const {
    return elementCount;
}

std::size_t HashTable::capacity() const {
    return table.size();
}
