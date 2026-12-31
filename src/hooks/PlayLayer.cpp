#include "PlayLayer.hpp"
#include <object_collab.hpp>

using namespace object_collab::prelude;
using namespace geode::prelude;

void ModPlayLayer::prepareCreateObjectsFromSetup(std::string& levelString) {
    const CustomLevelData& customLevelData = CustomLevelData::load(this);

    for (const std::string_view object : customLevelData.getObjects()) {
        if (Result<ObjectVectors> objectVectorsResult = CustomObjectInterface::createObjectVectorsFromString(object)) {
            ObjectVectors objectVectors = std::move(objectVectorsResult).unwrap();

            if (CustomObjectInterface* customObject = typeinfo_cast<CustomObjectInterface*>(GameObject::objectFromVector(
                objectVectors.first,
                objectVectors.second,
                this,
                m_lowDetailMode
            ))) {
                this->addObject(customObject->getGameObject());
                customObject->postInit();
                customObject->postPlayLayerInit();
            } else {
                log::warn("Failed to initialize object");
            }
        } else {
            log::warn("Failed to load object: {}", std::move(objectVectorsResult).unwrapErr());
        }
    }

    PlayLayer::prepareCreateObjectsFromSetup(levelString);
}