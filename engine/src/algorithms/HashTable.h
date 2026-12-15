
#pragma once

#include <cstddef>
#include <string>
#include <vector>

struct IPRecord {
    std::string ip;
    std::size_t threatCount = 0;
    int reputation = 100;
};

class HashTable {
public:
    explicit HashTable(std::size_t initialCapacity = 8);

    // Add a new IP or update an existing record.
    void insertOrUpdateThreat(const std::string& ip);

    // Find an IP record.
    IPRecord* find(const std::string& ip);
    const IPRecord* find(const std::string& ip) const;

    bool contains(const std::string& ip) const;
    bool remove(const std::string& ip);

    std::size_t size() const;
    std::size_t capacity() const;

private:
    enum class State {
        Empty,
        Occupied,
        Deleted
    };

    struct Entry {
        IPRecord record;
        State state = State::Empty;
    };

    std::vector<Entry> table;
    std::size_t elementCount = 0;
    std::size_t deletedCount = 0;

    static std::size_t hashFunction(const std::string& key);

    void insertRecord(const IPRecord& record);
    void resize(std::size_t newCapacity);
    void ensureCapacity();

    std::size_t findIndex(const std::string& ip) const;
};
