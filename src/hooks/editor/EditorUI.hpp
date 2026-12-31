#pragma once

#include <Geode/modify/EditorUI.hpp>

class $modify(ModEditorUI, EditorUI) {
    static EditorUI* INSTANCE;
public:
    static EditorUI* getEarly();

    ~ModEditorUI();
    $override bool init(LevelEditorLayer* editorLayer);
    $override void toggleEditObjectButton();
    $override void editObject(cocos2d::CCObject* sender);
    $override void editObjectSpecial(const int type);
    $override void onCreateObject(const int id);
    $override void updateObjectInfoLabel();
    void toggleButton(CCMenuItemSpriteExtra* button, const bool enabled);
    void fixEditSpecial(const std::optional<int>& selectedKey);
    std::optional<int> currentSelectedObjectID();
    std::vector<GameObject*> currentSelectedObjects();
};