#include <Geode/Geode.hpp>
#include <Geode/modify/SecretLayer.hpp>

using namespace geode::prelude;

class $modify(VaultNotesLayer, SecretLayer) {
    bool init() {
        if (!SecretLayer::init())
            return false;

        log::info("Vault opened");
        return true;
    }
};
