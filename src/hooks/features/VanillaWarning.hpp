#pragma once

#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/LevelTools.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>

class $modify(VanillaModPlayLayer, PlayLayer) {
    $override void prepareCreateObjectsFromSetup(std::string& levelString);
};

class $modify(VanillaModLevelEditorLayer, LevelEditorLayer) {
    $override void createObjectsFromSetup(std::string& levelString);
    $override std::string getLevelString();
};