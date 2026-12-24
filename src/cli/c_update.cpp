#include "c_update.h"

#include <iostream>
#include <string>
#include <string_view>
#include <utility>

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

    // Supporte les noms d'archives Windows et Linux (ex. "mangacv2-cli_win_v0.1.0.7z" ou "mangacv2-cli_linux_v0.1.0.tar.gz")
    std::string extractCliVersion(const std::string& assetName)
    {
#if defined(_WIN32)
        constexpr std::string_view prefix = "mangacv2-cli_win_v";
#elif defined(__linux__)
        constexpr std::string_view prefix = "mangacv2-cli_linux_v";
#else
        constexpr std::string_view prefix = "mangacv2-cli_";
#endif
        if (assetName.rfind(prefix, 0) != 0)
        {
            return {};
        }

        std::string version = assetName.substr(prefix.size());

        const std::string_view suffixes[] = {
            ".tar.gz", ".tar.xz", ".tar.zst", ".tgz", ".7z", ".zip"
        };
        for (std::string_view ext : suffixes)
        {
            if (version.size() > ext.size() &&
                version.substr(version.size() - ext.size()) == ext)
            {
                version.resize(version.size() - ext.size());
                break;
            }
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
            std::cerr << "[Error] No CLI archive found for this platform in release "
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