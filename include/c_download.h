#pragma once

#include <atomic>
#include <filesystem>

namespace download_cli
{
    // Lance la preparation / confirmation / execution du telechargement (-dc [-o <destination>])
    // launchDir : dossier depuis lequel l'utilisateur a execute la commande
    int run(
        int argc,
        char* argv[],
        int flagIndex,
        const std::filesystem::path& launchDir,
        std::atomic<bool>& interrupted
    );
}