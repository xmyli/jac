#ifndef UNIQUE_HPP
#define UNIQUE_HPP

#include <map>
#include <string>

class UniqueNumberGenerator {
private:
    std::map<std::string, int> next;

public:
    static auto getInstance() -> UniqueNumberGenerator & {
        static UniqueNumberGenerator instance;
        return instance;
    }
    auto getUniqueNumber(const std::string &prefix) -> int {
        auto uniqueNumber = next[prefix];
        next[prefix] += 1;
        return uniqueNumber;
    }
};

#endif
