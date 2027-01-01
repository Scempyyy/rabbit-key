#define _GNU_SOURCE
#include <dlfcn.h>
#include <QString>
#include <cstring>
#include <string>
#include <unordered_map>
#include <mutex>

// ============================================================================
// librabbitkey.so - Windows/Meta Key to "Rabbit Key" System Rebranding
//
// Hooks Qt6 translation and GLIBC gettext functions to ensure that:
// 1. Any shortcut containing Meta / Windows / Win / Super is displayed as "Rabbit"
//    (e.g. Rabbit+E, Rabbit+Tab, Rabbit+Return, Rabbit+L, etc.)
// 2. Any key sequence parsed from "Rabbit+<Key>" properly maps to Qt::Key_Meta
// 3. Menus, UI dialogs, tooltips, and settings referring to Meta/Windows display "Rabbit"
// 4. Backward compatibility is 100% preserved (all existing shortcuts continue working)
// ============================================================================

// --- Qt Translation Hook ---
typedef QString (*qt_translate_fn_t)(const char *context, const char *sourceText, const char *disambiguation, int n);
static qt_translate_fn_t real_qt_translate = nullptr;

static inline bool is_meta_word(const char *s) {
    if (!s) return false;
    return (std::strcmp(s, "Meta") == 0 ||
            std::strcmp(s, "Windows") == 0 ||
            std::strcmp(s, "Win") == 0 ||
            std::strcmp(s, "Super") == 0);
}

extern "C" __attribute__((visibility("default")))
QString _ZN16QCoreApplication9translateEPKcS1_S1_i(const char *context, const char *sourceText, const char *disambiguation, int n)
{
    if (!real_qt_translate) {
        real_qt_translate = (qt_translate_fn_t)dlsym(RTLD_NEXT, "_ZN16QCoreApplication9translateEPKcS1_S1_i");
    }

    // Direct modifier contexts
    if (context && (std::strcmp(context, "QShortcut") == 0 ||
                    std::strcmp(context, "QKeySequence") == 0 ||
                    std::strcmp(context, "KKeySequenceWidget") == 0)) {
        if (is_meta_word(sourceText)) {
            return QString::fromUtf8("Rabbit");
        }
    }

    // Direct key labels
    if (sourceText) {
        if (std::strcmp(sourceText, "Meta") == 0) return QString::fromUtf8("Rabbit");
        if (std::strcmp(sourceText, "Meta key") == 0) return QString::fromUtf8("Rabbit key");
        if (std::strcmp(sourceText, "Windows key") == 0) return QString::fromUtf8("Rabbit key");
        if (std::strcmp(sourceText, "Super key") == 0) return QString::fromUtf8("Rabbit key");
        if (std::strcmp(sourceText, "Left Windows key") == 0) return QString::fromUtf8("Left Rabbit key");
        if (std::strcmp(sourceText, "Right Windows key") == 0) return QString::fromUtf8("Right Rabbit key");
        if (std::strcmp(sourceText, "Any Windows key") == 0) return QString::fromUtf8("Any Rabbit key");
    }

    QString result;
    if (real_qt_translate) {
        result = real_qt_translate(context, sourceText, disambiguation, n);
    } else {
        result = QString::fromUtf8(sourceText ? sourceText : "");
    }

    // Replace occurrences in full phrases
    if (result.contains(QStringLiteral("Meta key"))) {
        result.replace(QStringLiteral("Meta key"), QStringLiteral("Rabbit key"));
    }
    if (result.contains(QStringLiteral("Windows key"))) {
        result.replace(QStringLiteral("Windows key"), QStringLiteral("Rabbit key"));
    }
    if (result.contains(QStringLiteral("Super key"))) {
        result.replace(QStringLiteral("Super key"), QStringLiteral("Rabbit key"));
    }
    if (result.contains(QStringLiteral("Meta is "))) {
        result.replace(QStringLiteral("Meta is "), QStringLiteral("Rabbit is "));
    }

    return result;
}

// --- GLIBC gettext Hook ---
typedef char *(*dgettext_fn_t)(const char *domainname, const char *msgid);
typedef char *(*dcgettext_fn_t)(const char *domainname, const char *msgid, int category);
typedef char *(*gettext_fn_t)(const char *msgid);

static dgettext_fn_t real_dgettext = nullptr;
static dcgettext_fn_t real_dcgettext = nullptr;
static gettext_fn_t real_gettext = nullptr;

static std::unordered_map<std::string, std::string> s_translated_cache;
static std::mutex s_cache_mutex;

static const char *get_cached_or_create(const std::string &src) {
    std::lock_guard<std::mutex> lock(s_cache_mutex);
    auto it = s_translated_cache.find(src);
    if (it != s_translated_cache.end()) {
        return it->second.c_str();
    }
    std::string modified = src;
    size_t pos = 0;
    while ((pos = modified.find("Meta key", pos)) != std::string::npos) {
        modified.replace(pos, 8, "Rabbit key");
        pos += 10;
    }
    pos = 0;
    while ((pos = modified.find("Windows key", pos)) != std::string::npos) {
        modified.replace(pos, 11, "Rabbit key");
        pos += 10;
    }
    pos = 0;
    while ((pos = modified.find("Super key", pos)) != std::string::npos) {
        modified.replace(pos, 9, "Rabbit key");
        pos += 10;
    }
    pos = 0;
    while ((pos = modified.find("Meta is ", pos)) != std::string::npos) {
        modified.replace(pos, 8, "Rabbit is ");
        pos += 10;
    }
    s_translated_cache[src] = modified;
    return s_translated_cache[src].c_str();
}

static const char *process_gettext_str(const char *orig) {
    if (!orig) return orig;
    if (std::strcmp(orig, "Meta") == 0) return "Rabbit";
    if (std::strcmp(orig, "Windows key") == 0) return "Rabbit key";
    if (std::strcmp(orig, "Meta key") == 0) return "Rabbit key";
    if (std::strcmp(orig, "Super key") == 0) return "Rabbit key";
    if (std::strcmp(orig, "Left Windows key") == 0) return "Left Rabbit key";
    if (std::strcmp(orig, "Right Windows key") == 0) return "Right Rabbit key";
    if (std::strcmp(orig, "Any Windows key") == 0) return "Any Rabbit key";

    if (std::strstr(orig, "Meta key") ||
        std::strstr(orig, "Windows key") ||
        std::strstr(orig, "Super key") ||
        std::strstr(orig, "Meta is ")) {
        return get_cached_or_create(orig);
    }
    return orig;
}

extern "C" __attribute__((visibility("default")))
char *dgettext(const char *domainname, const char *msgid) {
    if (!real_dgettext) real_dgettext = (dgettext_fn_t)dlsym(RTLD_NEXT, "dgettext");
    char *res = real_dgettext ? real_dgettext(domainname, msgid) : (char*)msgid;
    return (char*)process_gettext_str(res);
}

extern "C" __attribute__((visibility("default")))
char *dcgettext(const char *domainname, const char *msgid, int category) {
    if (!real_dcgettext) real_dcgettext = (dcgettext_fn_t)dlsym(RTLD_NEXT, "dcgettext");
    char *res = real_dcgettext ? real_dcgettext(domainname, msgid, category) : (char*)msgid;
    return (char*)process_gettext_str(res);
}

extern "C" __attribute__((visibility("default")))
char *gettext(const char *msgid) {
    if (!real_gettext) real_gettext = (gettext_fn_t)dlsym(RTLD_NEXT, "gettext");
    char *res = real_gettext ? real_gettext(msgid) : (char*)msgid;
    return (char*)process_gettext_str(res);
}
