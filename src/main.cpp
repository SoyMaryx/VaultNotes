#include <Geode/Geode.hpp>
#include <Geode/modify/SecretLayer.hpp>

using namespace geode::prelude;

class $modify(VaultNotesLayer, SecretLayer) {
    bool init() {
        if (!SecretLayer::init())
            return false;

        auto menu = CCMenu::create();
        menu->setID("codes-menu"_spr);

        auto button = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Codes"),
            this,
            menu_selector(VaultNotesLayer::onCodes)
        );

        button->setID("codes-button"_spr);
        button->setScale(0.65f);

        auto size = CCDirector::sharedDirector()->getWinSize();
        menu->setPosition({size.width - 48.f, size.height - 30.f});

        menu->addChild(button);
        addChild(menu);

        return true;
    }

    void onCodes(CCObject*) {
        FLAlertLayer::create(
            "The Vault",
            "Vault codes",
            "Close"
        )->show();
    }
};
