
#include "update.h"

#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

#include <windows.h>
#include <curl/curl.h>
#include <nlohmann/json.hpp>

using json = nlohmann::json;
namespace fs = std::filesystem;

namespace
{
    size_t WriteCallback(
        void* contents,
        size_t size,
        size_t nmemb,
        void* userp)
    {
        const size_t total = size * nmemb;

        std::string* response = static_cast<std::string*>(userp);
        response->append(static_cast<char*>(contents), total);

        return total;
    }

    std::string findCaBundlePath()
    {
        // Check the CURL_CA_BUNDLE environment variable first
        if (const char* envBundle = std::getenv("CURL_CA_BUNDLE");
            envBundle && *envBundle)
        {
            std::error_code ec;

            if (fs::exists(envBundle, ec) && !ec)
                return fs::absolute(envBundle).string();
        }

        // Get the executable directory
        char exePath[MAX_PATH];

        DWORD length = GetModuleFileNameA(
            nullptr,
            exePath,
            MAX_PATH
        );

        if (length == 0 || length >= MAX_PATH)
            return {};

        fs::path exeDir = fs::path(exePath).parent_path();

        // Search for CA certificates next to the executable
        const std::vector<fs::path> candidates = {
            exeDir / "cacert.pem",
            exeDir / "curl-ca-bundle.crt"
        };

        for (const auto& candidate : candidates)
        {
            std::error_code ec;

            if (fs::exists(candidate, ec) && !ec)
                return candidate.string();
        }

        return {};
    }
}

namespace Update
{
    bool GetLatestRelease(ReleaseInfo& release)
    {
        CURL* curl = curl_easy_init();

        if (!curl)
        {
            std::cerr << "[CURL] Failed to initialize CURL.\n";
            return false;
        }

        std::string response;
        const std::string caPath = findCaBundlePath();

        // GitHub API configuration
        curl_easy_setopt(
            curl,
            CURLOPT_URL,
            "https://api.github.com/repos/romhackman/MangaCV2/releases/latest"
        );

        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
        curl_easy_setopt(curl, CURLOPT_USERAGENT, "MangaCV2-Updater");
        curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 15L);

        // Configure CA certificates
        if (!caPath.empty())
        {
            std::cout << "[Update] CA certificate: "
                      << caPath << '\n';

            CURLcode caResult = curl_easy_setopt(
                curl,
                CURLOPT_CAINFO,
                caPath.c_str()
            );

            if (caResult != CURLE_OK)
            {
                std::cerr << "[CURL] Failed to configure CA certificate: "
                          << curl_easy_strerror(caResult) << '\n';

                curl_easy_cleanup(curl);
                return false;
            }
        }
        else
        {
            std::cerr << "[Update] No CA certificate bundle found.\n";
        }

        // Perform HTTP request
        CURLcode result = curl_easy_perform(curl);

        long httpCode = 0;

        curl_easy_getinfo(
            curl,
            CURLINFO_RESPONSE_CODE,
            &httpCode
        );

        if (result != CURLE_OK)
        {
            std::cerr << "[CURL] Error ("
                      << static_cast<int>(result) << "): "
                      << curl_easy_strerror(result) << '\n';

            curl_easy_cleanup(curl);
            return false;
        }

        curl_easy_cleanup(curl);

        // Check HTTP response
        if (httpCode != 200)
        {
            std::cerr << "[HTTP] Unexpected response code: "
                      << httpCode << '\n';

            return false;
        }

        // Parse JSON response
        try
        {
            json data = json::parse(response);

            release.tag = data.value("tag_name", "");
            release.name = data.value("name", "");
            release.publishedAt = data.value("published_at", "");
            release.releaseUrl = data.value("html_url", "");

            release.assets.clear();

            if (data.contains("assets") && data["assets"].is_array())
            {
                for (const auto& asset : data["assets"])
                {
                    if (!asset.is_object())
                        continue;

                    ReleaseAsset item;

                    item.name = asset.value("name", "");
                    item.size = asset.value("size", 0LL);
                    item.downloadUrl = asset.value(
                        "browser_download_url",
                        ""
                    );

                    release.assets.push_back(item);
                }
            }

            return true;
        }
        catch (const std::exception& e)
        {
            std::cerr << "[JSON] Failed to parse GitHub response: "
                      << e.what() << '\n';

            return false;
        }
    }
}
