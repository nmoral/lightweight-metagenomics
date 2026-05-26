#include "InMemorySource.h"
#include <iostream>


InMemorySource::InMemorySource(const std::string& content):
content_(content)
{}

InMemorySource::InMemorySource() {}

std::optional<char> InMemorySource::next()
{
    if (index_ >= content_.size()) {
        return std::nullopt;
    }

    char base = content_[index_];
    ++index_;
    
    return base;
}

InMemorySource InMemorySource::begin() {
    return InMemorySource(content_);
}
