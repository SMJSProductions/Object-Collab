#pragma once

#include <Geode/modify/EditorPauseLayer.hpp>

class $modify(ModEditorPauseLayer, EditorPauseLayer) {
    $override bool init(LevelEditorLayer* layer);
};