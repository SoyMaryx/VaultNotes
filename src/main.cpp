#include <Geode/ui/Popup.hpp>
#include <vector>
#include <string>
#include <Geode/Geode.hpp>
#include <Geode/modify/SecretLayer.hpp>
#include <Geode/modify/SecretLayer2.hpp>
#include <Geode/modify/SecretLayer4.hpp>
#include <Geode/modify/SecretLayer5.hpp>

using namespace geode::prelude;
static void showCodePage(
    std::string name,
    std::vector<std::string> pages,
    size_t page = 0) {
    if (pages.empty() || page >= pages.size())
        return;

    auto title = fmt::format(
        "{} ({}/{})", name, page + 1, pages.size()
    );

    auto next = (page + 1) % pages.size();
    const char* nextLabel = next == 0 ? "First" : "Next";

    auto popup = createQuickPopup(
        title.c_str(),
        pages[page].c_str(),
        "Close",
        nextLabel,
        [name, pages, next](auto, bool clickedNext) {
            if (clickedNext) {
                Loader::get()->queueInMainThread([name, pages, next] {
                    showCodePage(name, pages, next);
                });
            }
        }
    );

    if (popup)
        popup->setID("codes-popup"_spr);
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
        showCodePage("The Vault", {"FINAL BOSS\nAHEAD\nLENNY\nSPARKY\nSPOOKY\n8-16-30-32-46-84", "NEVERENDING\nBLOCKBITE\nMULE\nGANDALFPOTTER\nROBTOP\nYour Name"
});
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
        showCodePage("Vault of Secrets", {"THECHICKENISREADY\nD4SHG30ME7RY\nBRAINPOWER\nTHECHICKENISONFIRE\nGIMMIETHECOLOR\nGLUBFUB", "THE CHALLENGE\nOCTOCUBE\nSEVEN\nNUMBER OF STARS\nCOD3BREAKER"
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
        showCodePage("Chamber of Time", {"BACKONTRACK\nGIVEMEHELPER\nDARKNESS\nSILENCE\nRIVER\nHUNGER", "VOLCANO"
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
        showCodePage("The Wraith", {"ROBTOPISNICE\nSKIBIDI\nCHECKSTEAM\nFIREINTHEHOLE\nWELLMET\nWATERONTHEHILL", "BUSSIN\nTHICKOFIT\nTOUCHGRASS\nBACKONDASH\nKEY\nGEOMETRY", "CITADEL\nRETROSPECTIVE\nSPACEGAUNTLET\nIAMINPAIN\nRUINS\nBACKSTREETBOY", "CHEATCODES\nNOELELECTRA\nGD2025\nDUCKSTEP\nSKYLINEPT2\nBOOGIE", "BUTTONMASHER\nGDAWARDS\nNCSALBUM\nGULLIBLE\nPUTYAHANDSUP\n67", "RANDOMGAUNTLET\nRAVENOUSBEASTS\nBRAINPOWAH47\nKINGSAMGD\nV0RTROX\nGEOMETRYDASH.COM", "DUALITYGAUNTLET\nGDS2MIL\nTIMETHIEF\nSHRIMPLE"
    });
}
};
