#pragma once

#include <Geode/modify/LevelEditorLayer.hpp>

class $modify(ModLevelEditorLayer, LevelEditorLayer) {
    static void onModify(auto& self) {
        (void) self.setHookPriorityPre("LevelEditorLayer::getLevelString", geode::Priority::VeryEarlyPre);
    }

    $override std::string getLevelString();
    $override void createObjectsFromSetup(std::string& setup);
    $override cocos2d::CCArray* createObjectsFromString(const std::string& str, const bool noUndo, const bool noLimit);
    $override GameObject* createObject(const int key, const cocos2d::CCPoint position, const bool noUndo);
};