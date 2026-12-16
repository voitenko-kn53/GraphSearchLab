#pragma once
#include <cstddef>

struct SearchStats
{
	size_t maxQueueSize = 0;
	size_t maxRecursionDepth = 0;
	size_t visitedCount = 0;
};