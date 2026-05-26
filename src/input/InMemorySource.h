
#pragma once

#include <iostream>
#include <optional>

class InMemorySource {
    public: 
        explicit InMemorySource(const std::string& content);
        explicit InMemorySource();

        std::optional<char> next();
        InMemorySource begin();

    private:
        std::string content_;
        size_t index_ = 0;
};