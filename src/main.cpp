#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class $modify(TitleMenu, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto title = this->getChildByID("main-title");
        if (!title) return true;

        auto sprite = CCSprite::createWithSpriteFrameName("GJ_logo_001.png");
        auto button = CCMenuItemSpriteExtra::create(
            sprite, this, menu_selector(TitleMenu::onTitle)
        );
        button->setID("title-button"_spr);
        button->m_scaleMultiplier = 1.05f;

        auto menu = CCMenu::create();
        menu->setID("title-menu"_spr);
        menu->setPosition(title->getPosition());
        sprite->setScale(title->getScale());
        button->setContentSize(sprite->getScaledContentSize());
        sprite->setPosition(button->getContentSize() / 2);
        menu->addChild(button);
        this->addChild(menu);
        title->setVisible(false); // kept so other mods can still find it

        return true;
    }

    void onTitle(CCObject*) {
        FMODAudioEngine::sharedEngine()->playEffect("geometry-dash.ogg"_spr);
    }
};
