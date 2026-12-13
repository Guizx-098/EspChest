#include <pl/Mod.hpp>
#include <pl/memory/Hook.hpp>
#include <pl/memory/Signature.hpp>

#include <atomic>
#include <cstdint>
#include <filesystem>

namespace {
using ClientUpdateFn = bool (*)(void*, bool, bool);

void* originalUpdate = nullptr;
void* updateTarget = nullptr;

std::atomic<void*> clientInstance{nullptr};

bool clientUpdateDetour(void* client, bool first, bool second) {
    if (client) {
        clientInstance.store(client, std::memory_order_release);
    }

    auto original = reinterpret_cast<ClientUpdateFn>(originalUpdate);
    return original ? original(client, first, second) : false;
}

constexpr auto updatePattern =
    "59 D0 3B D5 ? ? ? 52 F5 03 02 2A 28 17 40 F9 "
    "F4 03 01 2A F3 03 00 AA";
}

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
            mSelf.getLogger().error("Config error: {}", error.message());
            return false;
        }

        mSelf.getLogger().info("EspChest loaded");
        return true;
    }

    bool enable() {
        if (mEnabled) return true;

        auto match = pl::memory::resolveSignature(
            updatePattern, "libminecraftpe.so"
        );

        if (!match || match < 36) {
            mSelf.getLogger().error("ClientInstanceUpdate signature not found");
            return false;
        }

        updateTarget = reinterpret_cast<void*>(match - 36);

        if (pl::memory::hook(
                updateTarget,
                reinterpret_cast<void*>(clientUpdateDetour),
                &originalUpdate) != 0) {
            updateTarget = nullptr;
            originalUpdate = nullptr;
            mSelf.getLogger().error("ClientInstanceUpdate hook failed");
            return false;
        }

        mEnabled = true;
        mSelf.getLogger().info("EspChest enabled; waiting for ClientInstance");
        return true;
    }

    bool disable() {
        if (updateTarget) {
            pl::memory::unhook(
                updateTarget,
                reinterpret_cast<void*>(clientUpdateDetour)
            );
        }

        updateTarget = nullptr;
        originalUpdate = nullptr;
        clientInstance.store(nullptr, std::memory_order_release);
        mEnabled = false;

        mSelf.getLogger().info("EspChest disabled");
        return true;
    }

    bool unload() {
        disable();
        mSelf.getLogger().info("EspChest unloaded");
        return true;
    }

private:
    ll::mod::NativeMod& mSelf;
    bool mEnabled{false};
};

PL_REGISTER_MOD(EspChestMod, EspChestMod::instance())
