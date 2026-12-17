#include <Geode/Geode.hpp>
#include <Geode/modify/SecretLayer.hpp>
#include <Geode/modify/SecretLayer2.hpp>
#include <Geode/modify/SecretLayer4.hpp>
#include <Geode/modify/SecretLayer5.hpp>

using namespace geode::prelude;

static void addCodesButton(CCLayer* layer, SEL_MenuHandler callback) {
    auto menu = CCMenu::create();
    menu->setID("codes-menu"_spr);

    auto button = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("Codes"),
        layer,
        callback
    );

    button->setID("codes-button"_spr);
    button->setScale(0.65f);

    auto size = CCDirector::sharedDirector()->getWinSize();
    menu->setPosition({size.width - 48.f, size.height - 30.f});

    menu->addChild(button);
    layer->addChild(menu);
}

class $modify(VaultNotesLayer, SecretLayer) {
    bool init() {
        if (!SecretLayer::init())
            return false;

        addCodesButton(this, menu_selector(VaultNotesLayer::onCodes));
        return true;
    }

    void onCodes(CCObject*) {
        FLAlertLayer::create("The Vault", "Vault codes", "Close")->show();
    }
};

class $modify(VaultNotesLayer2, SecretLayer2) {
    bool init() {
        if (!SecretLayer2::init())
            return false;

        addCodesButton(this, menu_selector(VaultNotesLayer2::onCodes));
        return true;
    }

    void onCodes(CCObject*) {
        FLAlertLayer::create("Vault of Secrets", "Vault codes", "Close")->show();
    }
};

class $modify(VaultNotesLayer4, SecretLayer4) {
    bool init() {
        if (!SecretLayer4::init())
            return false;

        addCodesButton(this, menu_selector(VaultNotesLayer4::onCodes));
        return true;
    }

    void onCodes(CCObject*) {
        FLAlertLayer::create("Chamber of Time", "Vault codes", "Close")->show();
    }
};

class $modify(VaultNotesLayer5, SecretLayer5) {
    bool init() {
        if (!SecretLayer5::init())
            return false;

        addCodesButton(this, menu_selector(VaultNotesLayer5::onCodes));
        return true;
    }

    void onCodes(CCObject*) {
        FLAlertLayer::create("The Wraith", "Vault codes", "Close")->show();
    }
};
