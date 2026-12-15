
#include <cassert>
#include <iostream>

#include "HashTable.h"

int main() {
    HashTable table(8);

    // Insert
    table.insertOrUpdateThreat("192.168.1.10");
    assert(table.contains("192.168.1.10"));

    // Update existing IP
    table.insertOrUpdateThreat("192.168.1.10");

    const IPRecord* record = table.find("192.168.1.10");

    assert(record != nullptr);
    assert(record->threatCount == 2);
    assert(record->reputation == 80);

    // Insert multiple IPs to test resizing
    for (int i = 1; i <= 100; ++i) {
        table.insertOrUpdateThreat(
            "192.168.1." + std::to_string(i)
        );
    }

    assert(table.size() == 100);
    assert(table.capacity() > 8);

    // Remove
    assert(table.remove("192.168.1.10"));
    assert(!table.contains("192.168.1.10"));

    // Insert after removal
    table.insertOrUpdateThreat("192.168.1.10");
    assert(table.contains("192.168.1.10"));

    std::cout << "All HashTable tests passed!\n";
}
