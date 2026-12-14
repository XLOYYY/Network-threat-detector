#pragma once
#include <string>
#include <utility>

class Threat {
public:
    Threat(std::string type, std::string description, std::string level)
        : type(std::move(type)),
          description(std::move(description)),
          level(std::move(level))
    {}

    const std::string& getType() const {
        return type;
    }

    const std::string& getDescription() const {
        return description;
    }

    const std::string& getLevel() const {
        return level;
    }

private:
    std::string type;
    std::string description;
    std::string level;
};