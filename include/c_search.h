#pragma once

#include <atomic>

namespace search_cli
{
    int run(int argc, char* argv[], int flagIndex, std::atomic<bool>& interrupted);
    int selectResult(int argc, char* argv[], int flagIndex);
}