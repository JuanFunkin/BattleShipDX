#include "ModSwitch.h"

#include <libultraship/bridge/consolevariablebridge.h>
#include <ship/Context.h>
#include <ship/window/Window.h>
#include <ship/window/gui/Gui.h>

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <set>

#include "../app_paths.h"

namespace ssb64::modswitch {

namespace {
constexpr const char* kDisabledCvar = "gMods.Disabled";
constexpr const char* kRemixCvar = "gMods.SmashRemix";

std::string Lower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return (char)std::tolower(c); });
    return s;
}

std::vector<std::string> ReadList() {
    std::vector<std::string> out;
    const char* raw = CVarGetString(kDisabledCvar, "");
    std::string cur;
    for (const char* p = raw ? raw : ""; ; ++p) {
        if (*p == '|' || *p == '\0') {
            if (!cur.empty()) out.push_back(cur);
            cur.clear();
            if (*p == '\0') break;
        } else {
            cur += *p;
        }
    }
    return out;
}

void WriteList(const std::vector<std::string>& v) {
    std::string s;
    for (const std::string& k : v) {
        if (!s.empty()) s += '|';
        s += k;
    }
    CVarSetString(kDisabledCvar, s.c_str());
}
} // namespace

std::string KeyForPath(const std::string& pathIn) {
    std::string p = pathIn;
    while (!p.empty() && (p.back() == '/' || p.back() == '\\')) p.pop_back();
    const std::filesystem::path fp(p);
    std::string name = fp.filename().string();
    const std::string ext = Lower(fp.extension().string());
    if (ext == ".o2r" || ext == ".otr" || ext == ".zip") name = fp.stem().string();
    name = Lower(name);
    name.erase(std::remove(name.begin(), name.end(), '|'), name.end());
    return name;
}

bool IsRemixKey(const std::string& key) { return key.find("remix") != std::string::npos; }

bool RemixEnabled() { return CVarGetInteger(kRemixCvar, 1) != 0; }
void SetRemixEnabled(bool on) { CVarSetInteger(kRemixCvar, on ? 1 : 0); }

bool IsDisabled(const std::string& key) {
    if (key.empty()) return false;
    if (IsRemixKey(key) && !RemixEnabled()) return true;
    const std::vector<std::string> v = ReadList();
    return std::find(v.begin(), v.end(), key) != v.end();
}

void SetDisabled(const std::string& key, bool disabled) {
    if (key.empty()) return;
    std::vector<std::string> v = ReadList();
    auto it = std::find(v.begin(), v.end(), key);
    if (disabled && it == v.end()) v.push_back(key);
    if (!disabled && it != v.end()) v.erase(it);
    WriteList(v);
}

std::vector<std::string> DisabledKeys() { return ReadList(); }

std::vector<std::string> ModFolders() {
    std::vector<std::string> dirs;
    dirs.push_back(Ship::Context::GetPathRelativeToAppDirectory("mods"));
    const std::string bundle = ssb64::RealAppBundlePath() + "/mods";
    if (std::find(dirs.begin(), dirs.end(), bundle) == dirs.end()) dirs.push_back(bundle);
    return dirs;
}

std::vector<FoundPack> FindRemixPacks() {
    namespace fs = std::filesystem;
    std::vector<FoundPack> found;
    std::set<std::string> seen;
    for (const std::string& dir : ModFolders()) {
        std::error_code ec;
        if (!fs::is_directory(dir, ec)) continue;
        fs::recursive_directory_iterator it(dir, fs::directory_options::skip_permission_denied, ec), end;
        for (; !ec && it != end; it.increment(ec)) {
            if (it.depth() > 2) { it.disable_recursion_pending(); continue; }
            const fs::path p = it->path();
            const std::string name = Lower(p.filename().string());
            if (name.find("remix") == std::string::npos) continue;
            std::error_code e2;
            bool isPack = false;
            if (it->is_directory(e2)) {
                if (fs::exists(p / "manifest.json", e2)) { isPack = true; it.disable_recursion_pending(); }
            } else {
                const std::string ext = Lower(p.extension().string());
                isPack = (ext == ".o2r" || ext == ".otr" || ext == ".zip");
            }
            if (!isPack) continue;
            const std::string full = p.generic_string();
            if (!seen.insert(full).second) continue;
            found.push_back({ p.filename().string(), full });
        }
    }
    return found;
}

void SaveSettings() {
    auto ctx = Ship::Context::GetInstance();
    if (ctx && ctx->GetWindow() && ctx->GetWindow()->GetGui()) {
        ctx->GetWindow()->GetGui()->SaveConsoleVariablesNextFrame();
    }
}

} // namespace ssb64::modswitch
