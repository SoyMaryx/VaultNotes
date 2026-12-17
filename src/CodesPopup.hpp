#pragma once

#include <Geode/Geode.hpp>
#include <Geode/binding/GameManager.hpp>
#include <Geode/binding/GameStatsManager.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/Notification.hpp>
#include <Geode/utils/general.hpp>
#include <string>
#include <vector>

using namespace geode::prelude;

class CodesPopup : public Popup {
    std::string m_name;
    std::vector<std::string> m_codes;
    size_t m_page = 0;
    static constexpr size_t PAGE_SIZE = 6;

    std::vector<CCMenuItemSpriteExtra*> m_codeButtons;

    size_t pageCount() const {
        return (m_codes.size() + PAGE_SIZE - 1) / PAGE_SIZE;
    }

    void onCopy(CCObject* sender) {
        auto index = static_cast<size_t>(
            static_cast<CCNode*>(sender)->getTag()
        );

        if (index >= m_codes.size())
            return;

        std::string code = m_codes[index];

        if (code.starts_with("Answer: "))
            code.erase(0, 8);
        else if (code == "Your Name")
            code = GameManager::get()->m_playerName.c_str();
        else if (code == "NUMBER OF STARS")
            code = std::to_string(GameStatsManager::sharedState()->getStat("6"));

        if (code.empty()) {
            Notification::create(
                "Code unavailable", NotificationIcon::Warning
            )->show();
            return;
        }

        if (utils::clipboard::write(code)) {
            Notification::create(
                "Code copied", NotificationIcon::Success
            )->show();
        } else {
            Notification::create(
                "Couldn't copy code", NotificationIcon::Error
            )->show();
        }
    }

    void onPrevious(CCObject*) {
        m_page = (m_page + pageCount() - 1) % pageCount();
        refresh();
    }

    void onNext(CCObject*) {
        m_page = (m_page + 1) % pageCount();
        refresh();
    }

    void refresh() {
        for (auto button : m_codeButtons)
            button->removeFromParent();

        m_codeButtons.clear();

        setTitle(fmt::format(
            "{} ({}/{})",
            m_name, m_page + 1, pageCount()
        ));

        size_t start = m_page * PAGE_SIZE;

        for (size_t i = 0; i < PAGE_SIZE; ++i) {
            size_t index = start + i;

            if (index >= m_codes.size())
                break;

            auto label = CCLabelBMFont::create(
                m_codes[index].c_str(), "bigFont.fnt"
            );

            label->limitLabelWidth(230.f, 0.65f, 0.3f);

            auto button = CCMenuItemSpriteExtra::create(
                label, this,
                menu_selector(CodesPopup::onCopy)
            );

            button->setTag(static_cast<int>(index));
            button->setPosition({
                150.f, 185.f - 24.f * i
            });

            m_buttonMenu->addChild(button);
            m_codeButtons.push_back(button);
        }
    }

    bool init(std::string name,
              std::vector<std::string> codes) {
        if (codes.empty() || !Popup::init(300.f, 240.f))
            return false;

        m_name = std::move(name);
        m_codes = std::move(codes);

        auto hint = CCLabelBMFont::create(
            "Tap a code to copy", "chatFont.fnt"
        );
        hint->setScale(0.65f);
        hint->setPosition({150.f, 37.f});
        m_mainLayer->addChild(hint);

        auto previous = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Prev"), this,
            menu_selector(CodesPopup::onPrevious)
        );

        auto next = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Next"), this,
            menu_selector(CodesPopup::onNext)
        );

        previous->setScale(0.65f);
        previous->m_baseScale = 0.65f;
        next->setScale(0.65f);
        next->m_baseScale = 0.65f;

        previous->setPosition({45.f, 18.f});
        next->setPosition({255.f, 18.f});

        previous->setID("previous-page"_spr);
        next->setID("next-page"_spr);

        m_buttonMenu->addChild(previous);
        m_buttonMenu->addChild(next);

        refresh();
        return true;
    }

public:
    static CodesPopup* create(
        std::string name,
        std::vector<std::string> codes
    ) {
        auto popup = new CodesPopup();

        if (popup->init(std::move(name), std::move(codes))) {
            popup->autorelease();
            return popup;
        }

        delete popup;
        return nullptr;
    }
};
