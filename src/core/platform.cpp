#include "platform.h"

#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <system_error>
#include <fcntl.h>

#if defined(_WIN32)
    #ifndef NOMINMAX
        #define NOMINMAX
    #endif
    #include <windows.h>
    #include <shellapi.h>
    #include <shlobj.h>
    #include <shlwapi.h>

    #ifndef ASSOCF_IS_PROTOCOL
        #define ASSOCF_IS_PROTOCOL 0x00001000
    #endif
#elif defined(__linux__)
    #include <sys/types.h>
    #include <sys/wait.h>
    #include <unistd.h>
#endif

namespace platform
{
    static bool g_console = false;

    // ---------------- UTF-8 ----------------

#if defined(_WIN32)
    std::wstring toWide(const std::string& s)
    {
        if (s.empty()) return L"";
        int n = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, nullptr, 0);
        std::wstring w(n > 0 ? n - 1 : 0, L'\0');
        if (n > 1) MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, &w[0], n);
        return w;
    }

    std::string toUtf8(const std::wstring& w)
    {
        if (w.empty()) return "";
        int n = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), -1, nullptr, 0, nullptr, nullptr);
        std::string s(n > 0 ? n - 1 : 0, '\0');
        if (n > 1) WideCharToMultiByte(CP_UTF8, 0, w.c_str(), -1, &s[0], n, nullptr, nullptr);
        return s;
    }

    fs::path    pathFromUtf8(const std::string& s) { return fs::path(toWide(s)); }
    std::string pathToUtf8(const fs::path& p)      { return toUtf8(p.wstring()); }
#else
    // Conversion UTF-8 <-> std::wstring independante de la locale systeme
    std::wstring toWide(const std::string& s)
    {
        std::wstring out;
        out.reserve(s.size());
        size_t i = 0;
        while (i < s.size())
        {
            unsigned char c = static_cast<unsigned char>(s[i]);
            char32_t cp = 0;
            size_t len = 1;

            if (c < 0x80)
            {
                cp = c;
            }
            else if ((c & 0xE0) == 0xC0 && i + 1 < s.size())
            {
                cp = ((c & 0x1F) << 6) | (static_cast<unsigned char>(s[i + 1]) & 0x3F);
                len = 2;
            }
            else if ((c & 0xF0) == 0xE0 && i + 2 < s.size())
            {
                cp = ((c & 0x0F) << 12) |
                     ((static_cast<unsigned char>(s[i + 1]) & 0x3F) << 6) |
                     (static_cast<unsigned char>(s[i + 2]) & 0x3F);
                len = 3;
            }
            else if ((c & 0xF8) == 0xF0 && i + 3 < s.size())
            {
                cp = ((c & 0x07) << 18) |
                     ((static_cast<unsigned char>(s[i + 1]) & 0x3F) << 12) |
                     ((static_cast<unsigned char>(s[i + 2]) & 0x3F) << 6) |
                     (static_cast<unsigned char>(s[i + 3]) & 0x3F);
                len = 4;
            }
            else
            {
                cp = 0xFFFD;
            }

            if constexpr (sizeof(wchar_t) == 2)
            {
                if (cp <= 0xFFFF)
                {
                    out.push_back(static_cast<wchar_t>(cp));
                }
                else
                {
                    cp -= 0x10000;
                    out.push_back(static_cast<wchar_t>(0xD800 + ((cp >> 10) & 0x3FF)));
                    out.push_back(static_cast<wchar_t>(0xDC00 + (cp & 0x3FF)));
                }
            }
            else
            {
                out.push_back(static_cast<wchar_t>(cp));
            }
            i += len;
        }
        return out;
    }

    static void appendUtf8Codepoint(std::string& out, char32_t cp)
    {
        if (cp <= 0x7F)
        {
            out.push_back(static_cast<char>(cp));
        }
        else if (cp <= 0x7FF)
        {
            out.push_back(static_cast<char>(0xC0 | ((cp >> 6) & 0x1F)));
            out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
        }
        else if (cp <= 0xFFFF)
        {
            out.push_back(static_cast<char>(0xE0 | ((cp >> 12) & 0x0F)));
            out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
            out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
        }
        else if (cp <= 0x10FFFF)
        {
            out.push_back(static_cast<char>(0xF0 | ((cp >> 18) & 0x07)));
            out.push_back(static_cast<char>(0x80 | ((cp >> 12) & 0x3F)));
            out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
            out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
        }
    }

    std::string toUtf8(const std::wstring& w)
    {
        std::string out;
        out.reserve(w.size() * 2);
        size_t i = 0;
        while (i < w.size())
        {
            if constexpr (sizeof(wchar_t) == 2)
            {
                char16_t c1 = static_cast<char16_t>(w[i]);
                if (c1 >= 0xD800 && c1 <= 0xDBFF && i + 1 < w.size())
                {
                    char16_t c2 = static_cast<char16_t>(w[i + 1]);
                    if (c2 >= 0xDC00 && c2 <= 0xDFFF)
                    {
                        char32_t cp = 0x10000 + (((c1 - 0xD800) << 10) | (c2 - 0xDC00));
                        appendUtf8Codepoint(out, cp);
                        i += 2;
                        continue;
                    }
                }
                appendUtf8Codepoint(out, static_cast<char32_t>(c1));
                ++i;
            }
            else
            {
                appendUtf8Codepoint(out, static_cast<char32_t>(w[i]));
                ++i;
            }
        }
        return out;
    }

    fs::path    pathFromUtf8(const std::string& s) { return fs::path(s); }
    std::string pathToUtf8(const fs::path& p)      { return p.string(); }
#endif

    // ---------------- demarrage ----------------

    fs::path exeDir()
    {
#if defined(_WIN32)
        wchar_t buf[MAX_PATH * 4] = {};
        DWORD n = GetModuleFileNameW(nullptr, buf, static_cast<DWORD>(sizeof(buf) / sizeof(buf[0])));
        if (n == 0) return fs::current_path();
        return fs::path(std::wstring(buf, n)).parent_path();
#elif defined(__linux__)
        char buf[4096] = {};
        ssize_t len = ::readlink("/proc/self/exe", buf, sizeof(buf) - 1);
        if (len > 0)
        {
            buf[len] = '\0';
            return fs::path(buf).parent_path();
        }
        std::error_code ec;
        fs::path cur = fs::current_path(ec);
        return ec ? fs::path(".") : cur;
#else
        std::error_code ec;
        fs::path cur = fs::current_path(ec);
        return ec ? fs::path(".") : cur;
#endif
    }

    void enterExeDir()
    {
#if defined(_WIN32)
        SetCurrentDirectoryW(exeDir().c_str());
#else
        std::error_code ec;
        fs::current_path(exeDir(), ec);
#endif
    }

    void attachParentConsole()
    {
#if defined(_WIN32)
        HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
        if (out != nullptr && out != INVALID_HANDLE_VALUE)
        {
            g_console = true;
            return;
        }

        if (AttachConsole(ATTACH_PARENT_PROCESS))
        {
            std::freopen("CONOUT$", "w", stdout);
            std::freopen("CONOUT$", "w", stderr);
            SetConsoleOutputCP(CP_UTF8);
            g_console = true;
        }
#else
        g_console = true;
#endif
    }

    bool consoleActive() { return g_console; }

    void consoleWrite(const std::string& line)
    {
        if (!g_console) return;
        std::fputs(line.c_str(), stdout);
        std::fputc('\n', stdout);
        std::fflush(stdout);
    }

    // ---------------- dossiers / fichiers ----------------

#if !defined(_WIN32)
    static std::string trimNewlines(std::string s)
    {
        while (!s.empty() && (s.back() == '\n' || s.back() == '\r'))
            s.pop_back();
        return s;
    }

    static std::string runCommandCapture(const char* const argv[])
    {
#if defined(__linux__)
        int pipefd[2] = {-1, -1};
        if (::pipe(pipefd) != 0) return "";

        pid_t pid = ::fork();
        if (pid < 0)
        {
            ::close(pipefd[0]);
            ::close(pipefd[1]);
            return "";
        }

        if (pid == 0)
        {
            ::close(pipefd[0]);
            ::dup2(pipefd[1], STDOUT_FILENO);
            ::close(pipefd[1]);
            int devnull = ::open("/dev/null", O_WRONLY);
            if (devnull >= 0)
            {
                ::dup2(devnull, STDERR_FILENO);
                if (devnull > STDERR_FILENO) ::close(devnull);
            }
            ::execvp(argv[0], const_cast<char* const*>(argv));
            ::_exit(127);
        }

        ::close(pipefd[1]);
        std::string output;
        char buf[512];
        ssize_t n = 0;
        while ((n = ::read(pipefd[0], buf, sizeof(buf))) > 0)
            output.append(buf, static_cast<size_t>(n));
        ::close(pipefd[0]);

        int status = 0;
        ::waitpid(pid, &status, 0);
        if (!WIFEXITED(status) || WEXITSTATUS(status) != 0)
            return "";
        return trimNewlines(output);
#else
        (void)argv;
        return "";
#endif
    }

    static void spawnDetached(const char* const argv[])
    {
#if defined(__linux__)
        pid_t pid = ::fork();
        if (pid < 0) return;

        if (pid == 0)
        {
            ::setsid();
            pid_t grand = ::fork();
            if (grand > 0) ::_exit(0);
            if (grand < 0) ::_exit(1);

            int devnull = ::open("/dev/null", O_RDWR);
            if (devnull >= 0)
            {
                ::dup2(devnull, STDIN_FILENO);
                ::dup2(devnull, STDOUT_FILENO);
                ::dup2(devnull, STDERR_FILENO);
                if (devnull > STDERR_FILENO) ::close(devnull);
            }
            ::execvp(argv[0], const_cast<char* const*>(argv));
            ::_exit(127);
        }

        int status = 0;
        ::waitpid(pid, &status, 0);
#else
        (void)argv;
#endif
    }
#endif

    std::string defaultDestination()
    {
#if defined(_WIN32)
        wchar_t buf[MAX_PATH] = {};
        if (SUCCEEDED(SHGetFolderPathW(nullptr, CSIDL_MYDOCUMENTS, nullptr, 0, buf)))
            return toUtf8((fs::path(buf) / L"Manga").wstring());
        return "Manga";
#else
        const char* xdgDocs = std::getenv("XDG_DOCUMENTS_DIR");
        if (xdgDocs && xdgDocs[0] != '\0')
            return pathToUtf8(fs::path(xdgDocs) / "Manga");

        const char* home = std::getenv("HOME");
        if (home && home[0] != '\0')
        {
            fs::path docs = fs::path(home) / "Documents";
            std::error_code ec;
            if (fs::exists(docs, ec))
                return pathToUtf8(docs / "Manga");
            return pathToUtf8(fs::path(home) / "Manga");
        }
        return "Manga";
#endif
    }

    std::string browseForFolder()
    {
#if defined(_WIN32)
        wchar_t display[MAX_PATH] = {};
        BROWSEINFOW bi{};
        bi.pszDisplayName = display;
        bi.lpszTitle = L"Choisir le dossier de destination";
        bi.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE;

        PIDLIST_ABSOLUTE pidl = SHBrowseForFolderW(&bi);
        if (!pidl) return "";

        wchar_t path[MAX_PATH] = {};
        std::string result;
        if (SHGetPathFromIDListW(pidl, path)) result = toUtf8(path);
        CoTaskMemFree(pidl);
        return result;
#else
        const char* zenityArgs[] = {
            "zenity", "--file-selection", "--directory",
            "--title=Choisir le dossier de destination", nullptr
        };
        std::string picked = runCommandCapture(zenityArgs);
        if (!picked.empty()) return picked;

        const char* kdialogArgs[] = {
            "kdialog", "--getexistingdirectory", defaultDestination().c_str(), nullptr
        };
        return runCommandCapture(kdialogArgs);
#endif
    }

    void openFolder(const fs::path& p)
    {
#if defined(_WIN32)
        ShellExecuteW(nullptr, L"open", p.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
#else
        std::string target = pathToUtf8(p);
        const char* args[] = {"xdg-open", target.c_str(), nullptr};
        spawnDetached(args);
#endif
    }

#if defined(_WIN32)
    static std::wstring fileUrl(const fs::path& file)
    {
        std::string p = toUtf8(fs::absolute(file).generic_wstring());
        std::string enc;
        char buf[4];
        for (unsigned char c : p)
        {
            if (std::isalnum(c) || c == '/' || c == ':' || c == '-' || c == '_' || c == '.' || c == '~')
                enc += static_cast<char>(c);
            else
            {
                std::snprintf(buf, sizeof(buf), "%%%02X", c);
                enc += buf;
            }
        }
        if (enc.rfind("//", 0) == 0) return L"file:" + toWide(enc);
        return L"file:///" + toWide(enc);
    }

    static bool defaultBrowserExe(std::wstring& exe)
    {
        wchar_t buf[MAX_PATH * 2] = {};
        DWORD size = static_cast<DWORD>(sizeof(buf) / sizeof(buf[0]));

        if (SUCCEEDED(AssocQueryStringW(ASSOCF_IS_PROTOCOL, ASSOCSTR_EXECUTABLE,
                                        L"http", L"open", buf, &size)) && buf[0])
        {
            exe = buf;
            return true;
        }

        size = static_cast<DWORD>(sizeof(buf) / sizeof(buf[0]));
        if (SUCCEEDED(AssocQueryStringW(0, ASSOCSTR_EXECUTABLE,
                                        L".html", L"open", buf, &size)) && buf[0])
        {
            exe = buf;
            return true;
        }
        return false;
    }
#else
    static std::string fileUrlLinux(const fs::path& file)
    {
        std::error_code ec;
        fs::path abs = fs::weakly_canonical(file, ec);
        if (ec) abs = fs::absolute(file, ec);
        std::string p = abs.generic_string();
        std::string enc;
        char buf[4];
        for (unsigned char c : p)
        {
            if (std::isalnum(c) || c == '/' || c == ':' || c == '-' || c == '_' || c == '.' || c == '~')
                enc += static_cast<char>(c);
            else
            {
                std::snprintf(buf, sizeof(buf), "%%%02X", c);
                enc += buf;
            }
        }
        if (!enc.empty() && enc.front() != '/')
            return "file:///" + enc;
        return "file://" + enc;
    }
#endif

    void openInBrowser(const fs::path& file)
    {
#if defined(_WIN32)
        std::wstring browser;
        if (defaultBrowserExe(browser))
        {
            std::wstring args = L"\"" + fileUrl(file) + L"\"";
            HINSTANCE r = ShellExecuteW(nullptr, L"open", browser.c_str(), args.c_str(),
                                        nullptr, SW_SHOWNORMAL);
            if (reinterpret_cast<INT_PTR>(r) > 32) return;
        }
        ShellExecuteW(nullptr, L"open", file.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
#else
        std::string url = fileUrlLinux(file);
        const char* args[] = {"xdg-open", url.c_str(), nullptr};
        spawnDetached(args);
#endif
    }

    void showError(const std::string& title, const std::string& message)
    {
#if defined(_WIN32)
        MessageBoxW(nullptr, toWide(message).c_str(), toWide(title).c_str(), MB_ICONERROR | MB_OK);
#else
        std::cerr << "[" << title << "] " << message << '\n';
        std::cerr.flush();

        const char* zenityArgs[] = {
            "zenity", "--error", "--title", title.c_str(), "--text", message.c_str(), nullptr
        };
        spawnDetached(zenityArgs);
#endif
    }
}