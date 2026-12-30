#pragma once

#include <Geode/modify/PlayLayer.hpp>

class $modify(ModPlayLayer, PlayLayer) {
    $override void prepareCreateObjectsFromSetup(std::string& levelString);
};