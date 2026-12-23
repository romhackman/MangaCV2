// Recherche d'un manga et choix des chapitres
#include "screens.h"

#include "gfx.h"
#include "layout.h"
#include "utils.h"

#include <algorithm>
#include <cmath>

#include "gui_config.h"

namespace screens
{
    // ======================================================
    // RECHERCHE
    // ======================================================
    void renderSearch(App& app, int mx, int my, Uint32 ticks)
    {
        using namespace layout;

        header(".");

        // Deux sources exclusives
        gfx::radio(MODE_DIRECT,  "Anime-Sama (direct)",   app.useDirectSearch);
        gfx::radio(MODE_SITEMAP, "Sitemap (base locale)", !app.useDirectSearch);

        gfx::fillRect(SEARCH_BOX, color::INPUT);
        const bool focus = app.activeInput == &app.searchText;
        if (app.searchText.empty() && !focus)
            gfx::text("Entrez le nom d'un manga...", SEARCH_BOX.x + 15, SEARCH_BOX.y + 14, color::MUTED);
        else
            gfx::text(gfx::fitTail(app.searchText, SEARCH_BOX.w - 30) + ((focus && (ticks / 500) % 2) ? "|" : ""),
                      SEARCH_BOX.x + 15, SEARCH_BOX.y + 14, color::TEXT);

        gfx::button(SEARCH_BTN, "Rechercher", mx, my);

        if (app.searchBusy)
        {
            gfx::text("Recherche en cours sur Anime-Sama...", 40, 205, color::SEARCHING);
            gfx::progress(BAR_A, -1.0, color::SEARCHING, ticks);
        }
        else if (!app.searchError.empty())
        {
            gfx::text(gfx::fitHead(app.searchError, 920), 40, 205, color::SEARCHING);
        }
        else if (app.results.empty())
        {
            if (app.searched)
                gfx::text(app.useDirectSearch && app.showingScans
                              ? "Aucun scan trouvé pour cet anime. Essaie l'autre source."
                              : "Aucun résultat. Vérifie la source ou essaie l'autre méthode.",
                          40, 205, color::MUTED);
        }
        else
        {
            gfx::text(app.showingScans ? "Scans disponibles pour : " + app.selName
                                       : std::to_string(app.results.size()) + " résultat(s)",
                      40, 205, color::MUTED);

            const int contentH = int(app.results.size()) * SEARCH_ROW_H;
            app.searchScroll = gfx::clampScroll(app.searchScroll, contentH, SEARCH_LST.h);

            gfx::clip(&SEARCH_LST);
            for (size_t i = 0; i < app.results.size(); ++i)
            {
                SDL_Rect row = { SEARCH_LST.x, SEARCH_LST.y + int(i) * SEARCH_ROW_H - app.searchScroll,
                                 SEARCH_LST.w - 14, 55 };
                if (row.y + row.h < SEARCH_LST.y || row.y > SEARCH_LST.y + SEARCH_LST.h) continue;

                const bool hover = gfx::inRect(mx, my, row) && gfx::inRect(mx, my, SEARCH_LST);
                gfx::fillRect(row, hover ? color::HOVER : color::PANEL);
                gfx::text(gfx::fitHead(app.results[i].identifier, row.w - 30), row.x + 15, row.y + 6, color::TEXT);
                gfx::text(gfx::fitHead(app.results[i].url, row.w - 30), row.x + 15, row.y + 30, color::MUTED);
            }
            gfx::clip(nullptr);
            gfx::scrollbar(SEARCH_LST, contentH, app.searchScroll);
        }

        // ---- Bouton Accueil ----

        const bool homeHover = gfx::inRect(mx, my, HOME_BTN);

        // Animation progressive
        static float homeScale = 1.0f;
        static Uint32 previousTicks = SDL_GetTicks();

        const Uint32 currentTicks = SDL_GetTicks();

        float deltaTime = (currentTicks - previousTicks) / 1000.0f;
        previousTicks = currentTicks;

        deltaTime = std::min(deltaTime, 0.05f);

        const float targetScale = homeHover ? 1.20f : 1.0f;
        const float speed = 12.0f;

        homeScale +=
            (targetScale - homeScale) *
            (1.0f - std::exp(-speed * deltaTime));

        // Rotation légère au survol
        const float time = currentTicks / 1000.0f;

        const double angle = homeHover
            ? 12.0 * std::sin(time * 5.0f)
            : 0.0;

        // Taille de l'icône
        const int iconSize = static_cast<int>(44 * homeScale);

        SDL_Rect homeIcon = {
            HOME_BTN.x + (HOME_BTN.w - iconSize) / 2,
            HOME_BTN.y + (HOME_BTN.h - iconSize) / 2,
            iconSize,
            iconSize
        };

        // Icône SVG agrandie et centrée
        gfx::drawSvgRotated(
            "resources/ui/home.svg",
            homeIcon,
            angle
        );
    }

    // ======================================================
    // GESTION DES CLICS - RECHERCHE
    // ======================================================
    void clickSearch(App& app, int x, int y)
    {
        using namespace layout;

        if (gfx::inRect(x, y, SEARCH_BOX))
            app.activeInput = &app.searchText;

        auto resetResults = [&]()
        {
            app.cancelSearch();
            app.results.clear();
            app.searched = false;
            app.showingScans = false;
            app.searchError.clear();
            app.searchScroll = 0;
        };

        // Source Anime-Sama direct
        if (gfx::inRect(x, y, MODE_DIRECT))
        {
            resetResults();
            app.useDirectSearch = true;
        }

        // Source Sitemap
        if (gfx::inRect(x, y, MODE_SITEMAP))
        {
            resetResults();
            app.useDirectSearch = false;
            app.refreshIndex();

            if (!app.indexOk)
            {
                app.startPrepare(true);
                return;
            }
        }

        // Bouton rechercher
        if (gfx::inRect(x, y, SEARCH_BTN))
            app.doSearch();

        // Bouton accueil
        if (gfx::inRect(x, y, HOME_BTN))
        {
            app.goHome();
            return;
        }

        // Sélection d'un résultat
        if (gfx::inRect(x, y, SEARCH_LST))
        {
            for (size_t i = 0; i < app.results.size(); ++i)
            {
                SDL_Rect row = {
                    SEARCH_LST.x,
                    SEARCH_LST.y + int(i) * SEARCH_ROW_H - app.searchScroll,
                    SEARCH_LST.w - 14,
                    55
                };

                if (gfx::inRect(x, y, row))
                {
                    app.chooseResult(app.results[i]);
                    break;
                }
            }
        }
    }

    // ======================================================
    // CHAPITRES
    // ======================================================
    void renderChapters(App& app, int mx, int my, Uint32)
    {
        using namespace layout;

        header("");
        gfx::text(gfx::fitHead(app.scrape.title, 600), 360, 36, color::TEXT);

        gfx::button(SEL_ALL,  "Tout sélectionner",   mx, my);
        gfx::button(SEL_NONE, "Tout désélectionner", mx, my);
        gfx::text(std::to_string(app.selectedCount()) + " / " + std::to_string(app.scrape.chapters.size()) +
                  " sélectionné(s)", 560, 108, color::MUTED);

        const int contentH = int(app.scrape.chapters.size()) * CHAP_ROW_H;
        app.chapterScroll = gfx::clampScroll(app.chapterScroll, contentH, CHAP_LST.h);

        gfx::clip(&CHAP_LST);
        for (size_t i = 0; i < app.scrape.chapters.size(); ++i)
        {
            SDL_Rect row = { CHAP_LST.x, CHAP_LST.y + int(i) * CHAP_ROW_H - app.chapterScroll,
                             CHAP_LST.w - 14, CHAP_ROW_H - 6 };
            if (row.y + row.h < CHAP_LST.y || row.y > CHAP_LST.y + CHAP_LST.h) continue;

            const Chapter& c = app.scrape.chapters[i];
            const bool hover = gfx::inRect(mx, my, row) && gfx::inRect(mx, my, CHAP_LST);
            gfx::fillRect(row, hover ? color::INPUT : color::PANEL);

            SDL_Rect box = { row.x + 12, row.y + 8, 24, 24 };
            gfx::checkbox(box, c.selected);

            gfx::text("Chapitre " + c.name, row.x + 52, row.y + 8, color::TEXT);
            const std::string imgs = std::to_string(c.images) + " image(s)";
            gfx::text(imgs, row.x + row.w - gfx::textWidth(imgs) - 15, row.y + 8, color::MUTED);
        }
        gfx::clip(nullptr);
        gfx::scrollbar(CHAP_LST, contentH, app.chapterScroll);

        // ---- Bouton Retour ----

        const bool backHover = gfx::inRect(mx, my, BACK);

        // Animation progressive
        static float backScale = 1.0f;
        static Uint32 backPreviousTicks = SDL_GetTicks();

        const Uint32 backCurrentTicks = SDL_GetTicks();

        float backDeltaTime = (backCurrentTicks - backPreviousTicks) / 1000.0f;
        backPreviousTicks = backCurrentTicks;

        backDeltaTime = std::min(backDeltaTime, 0.05f);

        const float backTargetScale = backHover ? 1.20f : 1.0f;
        const float backSpeed = 12.0f;

        backScale +=
            (backTargetScale - backScale) *
            (1.0f - std::exp(-backSpeed * backDeltaTime));

        // Rotation légère au survol
        const float backTime = backCurrentTicks / 1000.0f;

        const double backAngle = backHover
            ? 12.0 * std::sin(backTime * 5.0f)
            : 0.0;

        // Taille de l'icône
        const int backIconSize = static_cast<int>(44 * backScale);

        SDL_Rect backIcon = {
            CHAP_LST.x + (44 - backIconSize) / 2,
            BACK.y + (BACK.h - backIconSize) / 2,
            backIconSize,
            backIconSize
        };

        // Icône SVG agrandie et centrée
        gfx::drawSvgRotated(
            "resources/ui/back.svg",
            backIcon,
            backAngle
        );

        // ---- Bouton Télécharger (SVG, grossissement seul) ----

        const bool canDownload = app.selectedCount() > 0;
        const bool dlHover = canDownload && gfx::inRect(mx, my, PRIMARY);

        static float dlScale = 1.0f;
        static Uint32 dlPreviousTicks = SDL_GetTicks();

        const Uint32 dlCurrentTicks = SDL_GetTicks();
        float dlDeltaTime = (dlCurrentTicks - dlPreviousTicks) / 1000.0f;
        dlPreviousTicks = dlCurrentTicks;
        dlDeltaTime = std::min(dlDeltaTime, 0.05f);

        const float dlTargetScale = dlHover ? 1.06f : 1.0f;
        const float dlSpeed = 12.0f;

        dlScale +=
            (dlTargetScale - dlScale) *
            (1.0f - std::exp(-dlSpeed * dlDeltaTime));

        const int dlW = static_cast<int>(PRIMARY.w * dlScale);
        const int dlH = static_cast<int>(PRIMARY.h * dlScale);

        SDL_Rect dlRect = {
            PRIMARY.x + (PRIMARY.w - dlW) / 2,
            PRIMARY.y + (PRIMARY.h - dlH) / 2,
            dlW,
            dlH
        };

        gfx::drawSvgRotated(
            "resources/ui/download.svg",
            dlRect,
            0.0
        );

        const std::string dlLabel = "Télécharger";
        const int textX = dlRect.x + static_cast<int>(22 * dlScale);
        const int textY = dlRect.y + static_cast<int>(10 * dlScale);
        gfx::text(dlLabel, textX, textY, canDownload ? color::TEXT : color::MUTED);

        if (!canDownload)
        {
            gfx::fillRect(dlRect, SDL_Color{ 18, 20, 28, 130 });
        }
    }

    void clickChapters(App& app, int x, int y)
    {
        using namespace layout;

        if (gfx::inRect(x, y, BACK))
        {
            app.screen = Screen::Search;
            app.activeInput = &app.searchText;
            return;
        }
        if (gfx::inRect(x, y, SEL_ALL))  for (auto& c : app.scrape.chapters) c.selected = true;
        if (gfx::inRect(x, y, SEL_NONE)) for (auto& c : app.scrape.chapters) c.selected = false;

        if (gfx::inRect(x, y, PRIMARY) && app.selectedCount() > 0) { app.startDownload(); return; }

        if (gfx::inRect(x, y, CHAP_LST))
        {
            for (size_t i = 0; i < app.scrape.chapters.size(); ++i)
            {
                SDL_Rect row = { CHAP_LST.x, CHAP_LST.y + int(i) * CHAP_ROW_H - app.chapterScroll,
                                 CHAP_LST.w - 14, CHAP_ROW_H - 6 };
                if (gfx::inRect(x, y, row)) { app.scrape.chapters[i].selected ^= true; break; }
            }
        }
    }
}