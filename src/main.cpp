#include <Geode/modify/SecretNumberLayer.hpp>
#include <algorithm>
#include "CodesPopup.hpp"
#include <Geode/ui/Popup.hpp>
#include <vector>
#include <string>
#include <Geode/Geode.hpp>
#include <Geode/modify/SecretLayer.hpp>
#include <Geode/modify/SecretLayer2.hpp>
#include <Geode/modify/SecretLayer4.hpp>
#include <Geode/modify/SecretLayer5.hpp>

using namespace geode::prelude;

static std::string breakerAnswer;
static void showCodePage(
    std::string name,
    std::vector<std::string> codes
) {
    if (name == "Vault of Secrets" && !breakerAnswer.empty())
        codes.push_back("Answer: " + breakerAnswer);

    auto popup = CodesPopup::create(name, codes);

    if (popup) {
        popup->setID("codes-popup"_spr);
        popup->show();
    }
}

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
        showCodePage("The Vault", {
            "FINAL BOSS",
            "AHEAD",
            "LENNY",
            "SPARKY",
            "SPOOKY",
            "8", "16", "30", "32", "46", "84",
            "NEVERENDING",
            "BLOCKBITE",
            "MULE",
            "GANDALFPOTTER",
            "ROBTOP",
            "Your Name"
        });
}
};

class $modify(VaultNotesLayer2, SecretLayer2) {
    bool init() {
        if (!SecretLayer2::init())
            return false;

        breakerAnswer.clear();

        addCodesButton(this, menu_selector(VaultNotesLayer2::onCodes));
        return true;
    }

    void onCodes(CCObject*) {
        showCodePage("Vault of Secrets", {
            "THECHICKENISREADY",
            "D4SHG30ME7RY",
            "BRAINPOWER",
            "THECHICKENISONFIRE",
            "GIMMIETHECOLOR",
            "GLUBFUB",
            "THE CHALLENGE",
            "OCTOCUBE",
            "SEVEN",
            "NUMBER OF STARS",
            "COD3BREAKER"
        });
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
        showCodePage("Chamber of Time", {
            "BACKONTRACK",
            "GIVEMEHELPER",
            "DARKNESS",
            "SILENCE",
            "RIVER",
            "HUNGER",
            "VOLCANO"
        });    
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
        showCodePage("The Wraith", {
            "ROBTOPISNICE",
            "SKIBIDI",
            "CHECKSTEAM",
            "FIREINTHEHOLE",
            "WELLMET",
            "WATERONTHEHILL",
            "BUSSIN",
            "THICKOFIT",
            "TOUCHGRASS",
            "BACKONDASH",
            "KEY",
            "GEOMETRY",
            "CITADEL",
            "RETROSPECTIVE",
            "SPACEGAUNTLET",
            "IAMINPAIN",
            "RUINS",
            "BACKSTREETBOY",
            "CHEATCODES",
            "NOELELECTRA",
            "GD2025",
            "DUCKSTEP",
            "SKYLINEPT2",
            "BOOGIE",
            "BUTTONMASHER",
            "GDAWARDS",
            "NCSALBUM",
            "GULLIBLE",
            "PUTYAHANDSUP",
            "67",
            "RANDOMGAUNTLET",
            "RAVENOUSBEASTS",
            "BRAINPOWAH47",
            "KINGSAMGD",
            "V0RTROX",
            "GEOMETRYDASH.COM",
            "DUALITYGAUNTLET",
            "GDS2MIL",
            "TIMETHIEF",
            "SHRIMPLE"
        });
}
};


class $modify(VaultNotesNumbers, SecretNumberLayer) {
    void playNumberEffect(int secretNumber) {
        SecretNumberLayer::playNumberEffect(secretNumber);

        breakerAnswer.clear();
        std::vector<int> numbers;

        if (!getChildrenCount())
            return;

        for (auto child : CCArrayExt<CCNode*>(getChildren())) {
            auto label = typeinfo_cast<CCLabelBMFont*>(child);

            if (!label)
                continue;

            auto value = numFromString<int>(label->getString());

            if (value.isOk())
                numbers.push_back(value.unwrap());
        }

        std::sort(numbers.begin(), numbers.end());
        numbers.erase(
            std::unique(numbers.begin(), numbers.end()),
            numbers.end()
        );

        if (numbers.size() != 6)
            return;

        for (size_t i = 1; i < numbers.size(); ++i)
            breakerAnswer += std::to_string(
                numbers[i] - numbers[i - 1]
            );

        if (utils::clipboard::write(breakerAnswer)) {
            Notification::create(
                "Cod3breaker answer copied",
                NotificationIcon::Success
            )->show();
        } else {
            Notification::create(
                "Answer ready. Tap Codes to copy.",
                NotificationIcon::Warning
            )->show();
        }
    }
};
