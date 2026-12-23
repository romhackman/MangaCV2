#include "c_update.h"

#include <iostream>
#include <string>
#include <string_view>

#include "config.h"
#include "update.h"

namespace
{
    std::string_view normalizeVersion(std::string_view version)
    {
        if (!version.empty() && (version.front() == 'v' || version.front() == 'V'))
        {
            version.remove_prefix(1);
        }
        return version;
    }

    // Extracts the version from an asset name such as "mangacv2-cli_win_v0.1.0.7z" -> "0.1.0"
    std::string extractCliVersion(const std::string& assetName)
    {
        constexpr std::string_view prefix = "mangacv2-cli_win_v";
        if (assetName.rfind(prefix, 0) != 0)
        {
            return {};
        }

        std::string version = assetName.substr(prefix.size());

        // Strip archive extension (.7z or .zip)
        if (version.size() > 3 && version.substr(version.size() - 3) == ".7z")
        {
            version.resize(version.size() - 3);
        }
        else if (version.size() > 4 && version.substr(version.size() - 4) == ".zip")
        {
            version.resize(version.size() - 4);
        }

        return version;
    }
}

namespace update_cli
{
    int run()
    {
        std::cout << "Checking for updates...\n";

        ReleaseInfo release;
        if (!Update::GetLatestRelease(release))
        {
            std::cerr << "[Error] Unable to check for updates on GitHub.\n";
            return 1;
        }

        const ReleaseAsset* cliAsset = nullptr;
        std::string remoteVersion;

        for (const auto& asset : release.assets)
        {
            std::string extracted = extractCliVersion(asset.name);
            if (!extracted.empty())
            {
                cliAsset = &asset;
                remoteVersion = std::move(extracted);
                break;
            }
        }

        if (!cliAsset)
        {
            std::cerr << "[Error] No mangacv2-cli_win_v* file found in release "
                      << release.tag << ".\n";
            std::cerr << "Release URL: " << release.releaseUrl << '\n';
            return 1;
        }

        const std::string_view localVersion = normalizeVersion(cfg::CLI_VERSION);
        const std::string_view normalizedRemote = normalizeVersion(remoteVersion);

        if (localVersion == normalizedRemote)
        {
            std::cout << "Your CLI is up to date (version " << cfg::CLI_VERSION << ").\n";
            std::cout << "Release URL: " << release.releaseUrl << '\n';
        }
        else
        {
            std::cout << "Update available!\n";
            std::cout << "  Current version : " << cfg::CLI_VERSION << '\n';
            std::cout << "  Latest version  : " << remoteVersion << '\n';
            std::cout << "  File            : " << cliAsset->name << '\n';
            std::cout << "  Release URL     : " << release.releaseUrl << '\n';
            std::cout << "  Download URL    : " << cliAsset->downloadUrl << '\n';
            std::cout << "\nTo download the release archive (GitHub CLI):\n"
                      << "  gh release download " << release.tag
                      << " --pattern \"" << cliAsset->name << "\"\n";
            std::cout << "\nOr download directly via curl:\n"
                      << "  curl -L -o \"" << cliAsset->name << "\" \""
                      << cliAsset->downloadUrl << "\"\n";
        }

        return 0;
    }
}