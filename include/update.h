#pragma once

#include <string>
#include <vector>

struct ReleaseAsset {
    std::string name;
    long long size;
    std::string downloadUrl;
};

struct ReleaseInfo {
    std::string tag;
    std::string name;
    std::string publishedAt;
    std::string releaseUrl;
    std::vector<ReleaseAsset> assets;
};

namespace Update {
    bool GetLatestRelease(ReleaseInfo& release);
}