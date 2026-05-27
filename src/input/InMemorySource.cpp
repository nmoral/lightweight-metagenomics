#include "InMemorySource.h"
#include <iostream>


InMemorySource::InMemorySource(const std::string& content):
content_(content)
{}

std::optional<char> InMemorySource::next()
{
    if (done()) {
        return std::nullopt;
    }

    char base = content_[index_];
    ++index_;
    
    return base;
}

InMemorySource InMemorySource::begin() {
    return InMemorySource(content_);
}


bool InMemorySource::done() const
{
    return index_ >= content_.size();
}