// Accueil (bibliotheque + acces a la recherche) et Parametres
#include "screens.h"

#include "gfx.h"
#include "layout.h"
#include "platform.h"
#include "utils.h"

#include <algorithm>
#include <cmath>

#include "gui_config.h"

namespace screens
{
    namespace
    {
        // Ligne de liste sous la souris, ou -1
        int rowAt(const SDL_Rect& list, int scroll, int rowH, int count, int x, int y)
        {
            if (!gfx::inRect(x, y, list)) return -1;
            int idx = (y - list.y + scroll) / rowH;
            int within = (y - list.y + scroll) % rowH;
            if (idx < 0 || idx >= count || within >= rowH - 4) return -1;
            return idx;
        }

        SDL_Rect rowRect(const SDL_Rect& list, int scroll, int rowH, int idx)
        {
            return { list.x, list.y + idx * rowH - scroll, list.w - 14, rowH - 4 };
        }
    }

    // ======================================================
    // ACCUEIL
    // ======================================================
    void renderHome(App& app, int mx, int my, Uint32)
    {
        using namespace layout;

        header("");

        gfx::text(
            "Dossier : " + gfx::fitTail(app.settings.destination, 640),
            40, 68, color::MUTED
        );


        // ---- Bouton Paramètres ----

        const bool settingsHover =
            gfx::inRect(mx, my, SETTINGS_BTN);

        // Animation progressive
        static float settingsScale = 1.0f;
        static Uint32 previousTicks = SDL_GetTicks();

        const Uint32 currentTicks = SDL_GetTicks();

        float deltaTime = (currentTicks - previousTicks) / 1000.0f;
        previousTicks = currentTicks;

        deltaTime = std::min(deltaTime, 0.05f);

        const float targetScale = settingsHover ? 1.20f : 1.0f;

        // Interpolation fluide
        const float speed = 12.0f;

        settingsScale +=
            (targetScale - settingsScale) *
            (1.0f - std::exp(-speed * deltaTime));

        // Rotation légère et dynamique
        const float time = currentTicks / 1000.0f;

        const double angle = settingsHover
            ? 12.0 * std::sin(time * 5.0f)
            : 0.0;

        // Taille animée
        const int iconSize = static_cast<int>(28 * settingsScale);

        SDL_Rect settingsIcon = {
            SETTINGS_BTN.x + (SETTINGS_BTN.w - iconSize) / 2,
            SETTINGS_BTN.y + (SETTINGS_BTN.h - iconSize) / 2,
            iconSize,
            iconSize
        };

        // Fond au survol
        if (settingsHover)
        {
            gfx::fillRect(SETTINGS_BTN, color::INPUT);
        }

        // SVG haute résolution avec rotation
        gfx::drawSvgRotated(
            "resources/ui/settings.svg",
            settingsIcon,
            angle
        );


        // ---- Colonne gauche : dossiers ----
        gfx::text(
            "Dossiers (" + std::to_string(app.folders.size()) + ")",
            FOLDER_LST.x, 100, color::TEXT
        );

        gfx::fillRect(FOLDER_LST, color::PANEL);

        const int folderH = int(app.folders.size()) * LIB_ROW_H;

        app.folderScroll = gfx::clampScroll(
            app.folderScroll, folderH, FOLDER_LST.h
        );

        if (app.folders.empty())
        {
            gfx::text(
                "Aucun dossier pour l'instant.",
                FOLDER_LST.x + 15,
                FOLDER_LST.y + 15,
                color::MUTED
            );
        }
        else
        {
            gfx::clip(&FOLDER_LST);

            for (size_t i = 0; i < app.folders.size(); ++i)
            {
                SDL_Rect row = rowRect(
                    FOLDER_LST,
                    app.folderScroll,
                    LIB_ROW_H,
                    int(i)
                );

                if (row.y + row.h < FOLDER_LST.y ||
                    row.y > FOLDER_LST.y + FOLDER_LST.h)
                    continue;

                const FolderEntry& f = app.folders[i];

                const bool selected = f.name == app.selectedFolder;

                const bool hover =
                    gfx::inRect(mx, my, row) &&
                    gfx::inRect(mx, my, FOLDER_LST);

                gfx::fillRect(
                    row,
                    selected ? color::BUTTON :
                    (hover ? color::INPUT : color::PANEL)
                );

                const std::string count =
                    std::to_string(f.pdfCount) + " PDF";

                const int cw = gfx::textWidth(count);

                gfx::text(
                    gfx::fitHead(f.name, row.w - cw - 40),
                    row.x + 12,
                    row.y + 8,
                    color::TEXT
                );

                gfx::text(
                    count,
                    row.x + row.w - cw - 12,
                    row.y + 8,
                    selected ? color::TEXT : color::MUTED
                );
            }

            gfx::clip(nullptr);

            gfx::scrollbar(
                FOLDER_LST,
                folderH,
                app.folderScroll
            );
        }

        // ---- Colonne centrale : PDF ----
        gfx::text(
            app.selectedFolder.empty()
                ? std::string("PDF")
                : gfx::fitHead(
                    "PDF - " + app.selectedFolder,
                    PDF_LST.w
                ),
            PDF_LST.x,
            100,
            color::TEXT
        );

        gfx::fillRect(PDF_LST, color::PANEL);

        const int pdfH = int(app.pdfs.size()) * LIB_ROW_H;

        app.pdfScroll = gfx::clampScroll(
            app.pdfScroll, pdfH, PDF_LST.h
        );

        if (app.selectedFolder.empty())
        {
            gfx::text(
                "Choisis un dossier à gauche.",
                PDF_LST.x + 15,
                PDF_LST.y + 15,
                color::MUTED
            );
        }
        else if (app.pdfs.empty())
        {
            gfx::text(
                "Aucun PDF dans ce dossier.",
                PDF_LST.x + 15,
                PDF_LST.y + 15,
                color::MUTED
            );
        }
        else
        {
            gfx::clip(&PDF_LST);

            for (size_t i = 0; i < app.pdfs.size(); ++i)
            {
                SDL_Rect row = rowRect(
                    PDF_LST,
                    app.pdfScroll,
                    LIB_ROW_H,
                    int(i)
                );

                if (row.y + row.h < PDF_LST.y ||
                    row.y > PDF_LST.y + PDF_LST.h)
                    continue;

                const PdfEntry& p = app.pdfs[i];

                const bool hover =
                    gfx::inRect(mx, my, row) &&
                    gfx::inRect(mx, my, PDF_LST);

                gfx::fillRect(
                    row,
                    hover ? color::HOVER : color::PANEL
                );

                const std::string size = utils::formatBytes(p.size);
                const int sw = gfx::textWidth(size);

                gfx::text(
                    gfx::fitHead(p.name, row.w - sw - 40),
                    row.x + 12,
                    row.y + 8,
                    color::TEXT
                );

                gfx::text(
                    size,
                    row.x + row.w - sw - 12,
                    row.y + 8,
                    color::MUTED
                );
            }

            gfx::clip(nullptr);

            gfx::scrollbar(
                PDF_LST,
                pdfH,
                app.pdfScroll
            );
        }

        // ---- Accès à la recherche ----
        gfx::button(
            START_BTN,
            "Rechercher un manga",
            mx,
            my,
            !utils::trim(app.settings.destination).empty()
        );

        if (!app.info.empty())
        {
            gfx::text(
                gfx::fitHead(app.info, 780),
                40,
                648,
                color::FINISHED
            );
        }
    }


    void clickHome(App& app, int x, int y)
    {
        using namespace layout;

        if (gfx::inRect(x, y, SETTINGS_BTN)) { app.goSettings(); return; }

        if (gfx::inRect(x, y, START_BTN) && !utils::trim(app.settings.destination).empty())
        {
            app.startSearchFlow();
            return;
        }

        int f = rowAt(FOLDER_LST, app.folderScroll, LIB_ROW_H, int(app.folders.size()), x, y);
        if (f >= 0) { app.selectFolder(app.folders[size_t(f)].name); return; }

        int p = rowAt(PDF_LST, app.pdfScroll, LIB_ROW_H, int(app.pdfs.size()), x, y);
        if (p >= 0) platform::openInBrowser(app.pdfs[size_t(p)].path);     // navigateur par defaut
    }

    // ======================================================
    // PARAMETRES
    // ======================================================
    void renderSettings(App& app, int mx, int my, Uint32 ticks)
    {
        using namespace layout;

        header("Paramètres");

        // ---- destination ----
        gfx::text("Dossier de destination", 40, 115, color::TEXT);
        gfx::fillRect(DEST_BOX, color::INPUT);
        const bool focus = app.activeInput == &app.settings.destination;
        gfx::text(gfx::fitTail(app.settings.destination, DEST_BOX.w - 30) + ((focus && (ticks / 500) % 2) ? "|" : ""),
                  DEST_BOX.x + 15, DEST_BOX.y + 14, color::TEXT);

        // ---- Bouton Dossier (folder.svg) ----
        const bool destHover = gfx::inRect(mx, my, DEST_BTN);

        static float destScale = 1.0f;
        static Uint32 destPrevTicks = SDL_GetTicks();

        const Uint32 nowTicks = SDL_GetTicks();
        float destDelta = (nowTicks - destPrevTicks) / 1000.0f;
        destPrevTicks = nowTicks;
        destDelta = std::min(destDelta, 0.05f);

        const float destTargetScale = destHover ? 1.20f : 1.0f;
        const float animSpeed = 12.0f;

        destScale +=
            (destTargetScale - destScale) *
            (1.0f - std::exp(-animSpeed * destDelta));

        const float animTime = nowTicks / 1000.0f;
        const double destAngle = destHover
            ? 12.0 * std::sin(animTime * 5.0f)
            : 0.0;

        const int destIconSize = static_cast<int>(36 * destScale);

        SDL_Rect destIcon = {
            DEST_BTN.x + (DEST_BTN.w - destIconSize) / 2,
            DEST_BTN.y + (DEST_BTN.h - destIconSize) / 2,
            destIconSize,
            destIconSize
        };

        if (destHover)
        {
            gfx::fillRect(DEST_BTN, color::INPUT);
        }

        gfx::drawSvgRotated(
            "resources/ui/folder.svg",
            destIcon,
            destAngle
        );

        gfx::checkbox(OPEN_CHECK, app.settings.openWhenDone);
        gfx::text("Ouvrir le dossier à la fin du téléchargement", 85, 228, color::TEXT);

        // ---- base de recherche ----
        gfx::text("Base de recherche", 40, 295, color::TEXT);
        if (app.indexOk)
            gfx::text("Prête  (" + std::to_string(app.indexCount) + " mangas)", 40, 335, color::FINISHED);
        else
            gfx::text("Non générée (créée à la première recherche locale)", 40, 335, color::SEARCHING);

        // ---- Bouton Mettre à jour la base (reload.svg) ----
        const bool baseHover = gfx::inRect(mx, my, BASE_BTN);

        static float baseScale = 1.0f;
        static Uint32 basePrevTicks = SDL_GetTicks();

        const Uint32 baseNowTicks = SDL_GetTicks();
        float baseDelta = (baseNowTicks - basePrevTicks) / 1000.0f;
        basePrevTicks = baseNowTicks;
        baseDelta = std::min(baseDelta, 0.05f);

        const float baseTargetScale = baseHover ? 1.20f : 1.0f;

        baseScale +=
            (baseTargetScale - baseScale) *
            (1.0f - std::exp(-animSpeed * baseDelta));

        const float baseTime = baseNowTicks / 1000.0f;
        const double baseAngle = baseHover
            ? 12.0 * std::sin(baseTime * 5.0f)
            : 0.0;

        const int baseIconSize = static_cast<int>(36 * baseScale);

        SDL_Rect baseIcon = {
            BASE_BTN.x + (BASE_BTN.w - baseIconSize) / 2,
            BASE_BTN.y + (BASE_BTN.h - baseIconSize) / 2,
            baseIconSize,
            baseIconSize
        };

        if (baseHover)
        {
            gfx::fillRect(BASE_BTN, color::INPUT);
        }

        gfx::drawSvgRotated(
            "resources/ui/reload.svg",
            baseIcon,
            baseAngle
        );

        // ---- cache ----
        gfx::text("Cache", 40, 405, color::TEXT);
        gfx::text(utils::formatBytes(app.cacheBytes), 40, 445, color::MUTED);

        // ---- Bouton Vider le cache (trash.svg) ----
        const bool cacheHover = gfx::inRect(mx, my, CACHE_BTN);

        static float cacheScale = 1.0f;
        static Uint32 cachePrevTicks = SDL_GetTicks();

        const Uint32 cacheNowTicks = SDL_GetTicks();
        float cacheDelta = (cacheNowTicks - cachePrevTicks) / 1000.0f;
        cachePrevTicks = cacheNowTicks;
        cacheDelta = std::min(cacheDelta, 0.05f);

        const float cacheTargetScale = cacheHover ? 1.20f : 1.0f;

        cacheScale +=
            (cacheTargetScale - cacheScale) *
            (1.0f - std::exp(-animSpeed * cacheDelta));

        const float cacheTime = cacheNowTicks / 1000.0f;
        const double cacheAngle = cacheHover
            ? 12.0 * std::sin(cacheTime * 5.0f)
            : 0.0;

        const int cacheIconSize = static_cast<int>(36 * cacheScale);

        SDL_Rect cacheIcon = {
            CACHE_BTN.x + (CACHE_BTN.w - cacheIconSize) / 2,
            CACHE_BTN.y + (CACHE_BTN.h - cacheIconSize) / 2,
            cacheIconSize,
            cacheIconSize
        };

        if (cacheHover)
        {
            gfx::fillRect(CACHE_BTN, color::INPUT);
        }

        gfx::drawSvgRotated(
            "resources/ui/trash.svg",
            cacheIcon,
            cacheAngle
        );

        if (!app.info.empty()) gfx::text(app.info, 40, 520, color::FINISHED);

        // ---- Bouton Accueil ----
        const bool homeHover = gfx::inRect(mx, my, HOME_BTN);

        // Animation progressive
        static float homeScale = 1.0f;
        static Uint32 homePrevTicks = SDL_GetTicks();

        const Uint32 homeNowTicks = SDL_GetTicks();

        float homeDelta = (homeNowTicks - homePrevTicks) / 1000.0f;
        homePrevTicks = homeNowTicks;

        homeDelta = std::min(homeDelta, 0.05f);

        const float homeTargetScale = homeHover ? 1.20f : 1.0f;

        homeScale +=
            (homeTargetScale - homeScale) *
            (1.0f - std::exp(-animSpeed * homeDelta));

        // Rotation légère au survol
        const float homeTime = homeNowTicks / 1000.0f;

        const double homeAngle = homeHover
            ? 12.0 * std::sin(homeTime * 5.0f)
            : 0.0;

        // Taille de l'icône
        const int homeIconSize = static_cast<int>(44 * homeScale);

        SDL_Rect homeIcon = {
            HOME_BTN.x + (HOME_BTN.w - homeIconSize) / 2,
            HOME_BTN.y + (HOME_BTN.h - homeIconSize) / 2,
            homeIconSize,
            homeIconSize
        };

        // Fond au survol
        if (homeHover)
        {
            gfx::fillRect(HOME_BTN, color::INPUT);
        }

        // Icône SVG agrandie et centrée
        gfx::drawSvgRotated(
            "resources/ui/home.svg",
            homeIcon,
            homeAngle
        );
    }

    void clickSettings(App& app, int x, int y)
    {
        using namespace layout;

        app.activeInput = gfx::inRect(x, y, DEST_BOX) ? &app.settings.destination : nullptr;

        if (gfx::inRect(x, y, DEST_BTN))
        {
            std::string p = platform::browseForFolder();
            if (!p.empty()) { app.settings.destination = p; saveSettings(app.settings); }
        }

        if (gfx::inRect(x, y, OPEN_CHECK))
        {
            app.settings.openWhenDone = !app.settings.openWhenDone;
            saveSettings(app.settings);
        }

        if (gfx::inRect(x, y, BASE_BTN)) { app.updateIndex(); return; }
        if (gfx::inRect(x, y, CACHE_BTN)) app.clearCacheOrConfirm();
        if (gfx::inRect(x, y, HOME_BTN))
        {
            app.leaveSettings();
            return;
        }
    }
}