
#pragma once

#include <iostream>
#include <optional>

class InMemorySource {
    public: 
        explicit InMemorySource(const std::string& content);

        std::optional<char> next();
        InMemorySource begin();
        bool done() const;

    private:
        std::string content_;
        size_t index_ = 0;
};