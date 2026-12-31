#include "EditorPauseLayer.hpp"
#include <object_collab.hpp>

using namespace object_collab::prelude;
using namespace geode::prelude;

bool ModEditorPauseLayer::init(LevelEditorLayer* layer) {
    if (!EditorPauseLayer::init(layer)) return false;

    /*
    CCNode* infoMenu = this->getChildByID("info-menu");
    if (!infoMenu) return false;
    CCNode* settingsMenu = this->getChildByID("settings-menu");
    if (!settingsMenu) return false;
    CCNode* actionsMenu = this->getChildByID("actions-menu");
    if (!actionsMenu) return false;
    ButtonSprite* buttonSprite = ButtonSprite::create("Copy\nC-Data", 50, 0, 0.4f, true, "goldFont.fnt", "GJ_button_04.png", 30);
    const float topY = infoMenu->getPositionY() + infoMenu->getContentHeight() * (1 - infoMenu->getAnchorPoint().y);

    buttonSprite->setScale(0.8f);

    CCMenuItemSpriteExtra* button = CCMenuItemExt::createSpriteExtra(buttonSprite, [this, topY](CCMenuItemSpriteExtra* sender) {
        TextAlertPopup* alert = TextAlertPopup::create("Copied custom level data", 0.5f, 0.6f, 150, "");

        utils::clipboard::write(CustomLevelData::raw(m_editorLayer).dump(0));

        alert->setPosition({ this->getContentWidth() / 2, topY - alert->m_height * (1 - alert->getAnchorPoint().y) });
        this->addChild(alert, 100);
    });

    settingsMenu->setPositionY(topY - settingsMenu->getScaledContentHeight() * (1 - settingsMenu->getAnchorPoint().y));
    actionsMenu->insertBefore(button, actionsMenu->getChildByID("keys-button"));
    actionsMenu->updateLayout();

    return true;
    */
    return true;
}