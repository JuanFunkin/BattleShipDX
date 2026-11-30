// Per-mod enable / disable switches shared by the loader (port.cpp) and the Mods menu.
// Always compiled (also on Android), independent of the C mod loader.
#pragma once

#include <string>
#include <vector>

namespace ssb64::modswitch {

// Stable key of a mod: the folder name or the archive file name without .o2r/.otr/.zip, lowercase.
std::string KeyForPath(const std::string& path);

// True when the key belongs to a Smash Remix pack (the key contains "remix").
bool IsRemixKey(const std::string& key);

// Master switch for Smash Remix. Default on, so dropping a pack into mods/ is enough.
bool RemixEnabled();
void SetRemixEnabled(bool on);

// True when the loader must NOT mount/load this mod at startup.
bool IsDisabled(const std::string& key);
void SetDisabled(const std::string& key, bool disabled);
std::vector<std::string> DisabledKeys();

struct FoundPack {
    std::string name;
    std::string path;
};
// Smash Remix packs present in the mods folders (works even when they are disabled / not mounted).
std::vector<FoundPack> FindRemixPacks();
// Folders searched for mods, for display.
std::vector<std::string> ModFolders();

// Writes the console variables to the config file on the next frame (UI thread only).
void SaveSettings();

} // namespace ssb64::modswitch
