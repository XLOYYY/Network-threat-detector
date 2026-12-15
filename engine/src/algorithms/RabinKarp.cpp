#include "RabinKarp.h"

#include <cctype>
#include <cstdint>

namespace {
   
    inline unsigned char toLowerAscii(char ch) {
        return static_cast<unsigned char>(
            std::tolower(static_cast<unsigned char>(ch))
        );
    }

    
    bool equalsIgnoreCase(std::string_view a, std::string_view b) {
        if (a.size() != b.size()) {
            return false;
        }
        for (size_t i = 0; i < a.size(); ++i) {
            if (toLowerAscii(a[i]) != toLowerAscii(b[i])) {
                return false;
            }
        }
        return true;
    }
}

bool RabinKarp::search(std::string_view text,
                       std::string_view pattern) const {

    constexpr uint64_t BASE = 256;
    constexpr uint64_t MOD = 1'000'000'007;

    const size_t m = pattern.size();
    const size_t n = text.size();

    if (m == 0 || m > n) {
        return false;
    }

    
    uint64_t patternHash = 0;
    for (size_t i = 0; i < m; ++i) {
        patternHash = (patternHash * BASE + toLowerAscii(pattern[i])) % MOD;
    }

   
    uint64_t windowHash = 0;
    uint64_t highestPower = 1;

    for (size_t i = 0; i < m; ++i) {
        windowHash = (windowHash * BASE + toLowerAscii(text[i])) % MOD;
    }

    for (size_t i = 1; i < m; ++i) {
        highestPower = (highestPower * BASE) % MOD;
    }

    
    for (size_t i = 0; i <= n - m; ++i) {
        if (windowHash == patternHash &&
            equalsIgnoreCase(text.substr(i, m), pattern)) {
            return true;
        }

        if (i < n - m) {
            uint64_t outgoing = toLowerAscii(text[i]);
            uint64_t incoming = toLowerAscii(text[i + m]);

            windowHash = (windowHash + MOD - (outgoing * highestPower) % MOD) % MOD;
            windowHash = (windowHash * BASE + incoming) % MOD;
        }
    }

    return false;
}
