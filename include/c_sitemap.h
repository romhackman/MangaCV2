
#pragma once

#include <atomic>

namespace sitemap_cli
{
    int run(std::atomic<bool>& interrupted);
}
