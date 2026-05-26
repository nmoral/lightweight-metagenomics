
#pragma once
#include <memory>
#include "KmerExtractor.h"
#include "encoding/Sequence.h"

std::unique_ptr<KmerExtractor<Sequence>> createExtractor(Sequence& seq);
