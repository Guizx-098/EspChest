#include <pl/Mod.hpp>
#include <filesystem>

class EspChestMod {
public:
    static EspChestMod& instance() {
        static EspChestMod mod;
        return mod;
    }

    EspChestMod() : mSelf(*ll::mod::NativeMod::current()) {}

    bool load() {
        std::error_code error;
        std::filesystem::create_directories(mSelf.getConfigDir(), error);

        if (error) {
            mSelf.getLogger().error("Config directory error: {}", error.message());
            return false;
        }

        mSelf.getLogger().info("EspChest {} loaded", mSelf.getVersion());
        return true;
    }

    bool enable() {
        mEnabled = true;
        mSelf.getLogger().info("EspChest enabled");
        return true;
    }

    bool disable() {
        mEnabled = false;
        mSelf.getLogger().info("EspChest disabled");
        return true;
    }

    bool unload() {
        mEnabled = false;
        mSelf.getLogger().info("EspChest unloaded");
        return true;
    }

private:
    ll::mod::NativeMod& mSelf;
    bool mEnabled{false};
};

PL_REGISTER_MOD(EspChestMod, EspChestMod::instance())
