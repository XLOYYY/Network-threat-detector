#pragma once 

#include <string_view>

class RabinKarp {
public:

    bool search(std::string_view text, std::string_view pattern) const;

};
