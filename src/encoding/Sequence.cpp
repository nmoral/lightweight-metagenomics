
#include <iostream>
#include <optional>
#include "Sequence.h"
#include "Kmer.h"
#include "exception/exceptions.h"
#include "input/InMemorySource.h"
#include "normalizer/HpcNormalizer.h"



Sequence::Sequence(const InMemorySource& source):
    source_(source)
{
}

Sequence::cursor_type Sequence::begin()
{
    return cursor_type(source_.begin());
}