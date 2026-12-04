#include "../includes.hpp"
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;

class $modify(ScarletUtilsPauseLayerHook, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto sprite = CCSprite::create("logo-button.png"_spr);
        if (!sprite || sprite->getContentSize().width == 0) {
            sprite = CCSprite::createWithSpriteFrameName("GJ_optionsBtn_001.png");
            sprite->setScale(0.75f);
        }

        auto btn = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(ScarletUtilsPauseLayerHook::onButton)
        );
        btn->setID("scarlet-utils-button"_spr);

        if (auto rightButtonMenu = this->getChildByID("right-button-menu")) {
            rightButtonMenu->addChild(btn);
            rightButtonMenu->updateLayout();
        } else {
            auto winSize = CCDirector::sharedDirector()->getWinSize();
            auto menu = CCMenu::create();
            menu->setPosition({winSize.width - 35.f, winSize.height / 2.f});
            menu->addChild(btn);
            this->addChild(menu);
        }
    }

    void onButton(CCObject* sender) {
        menuVisible = !menuVisible;
    }
};
