#include "LevelEditorLayer.hpp"
#include <object_collab.hpp>
#include <alphalaneous.level-storage-api/LevelStorageAPI.hpp>

using namespace object_collab::prelude;
using namespace geode::prelude;

std::string ModLevelEditorLayer::getLevelString() {
    CCArray* objectsBackup = m_objects;
    std::vector<CustomObjectInterface*> customObjects;

    m_objects = CCArray::create();
    m_objects->addObjectsFromArray(objectsBackup);

    for (size_t i = 0; i < m_objects->count(); i++) {
        if (CustomObjectInterface* object = typeinfo_cast<CustomObjectInterface*>(m_objects->objectAtIndex(i))) {
            customObjects.emplace_back(object);
            m_objects->removeObjectAtIndex(i--, false);
        }
    }

    if (customObjects.empty()) {
        alpha::level_storage::getSaveContainer(this, Mod::get()).clear();
    } else {
        CustomLevelData::save(this, customObjects);
    }

    std::string levelString = LevelEditorLayer::getLevelString();
    m_objects = objectsBackup;
    return levelString;
}

void ModLevelEditorLayer::createObjectsFromSetup(std::string& setup) {
    const CustomLevelData& customLevelData = CustomLevelData::load(this);

    for (const std::string_view object : customLevelData.getObjects()) {
        if (Result<ObjectVectors> objectVectorsResult = CustomObjectInterface::createObjectVectorsFromString(object)) {
            ObjectVectors objectVectors = std::move(objectVectorsResult).unwrap();

            if (CustomObjectInterface* customObject = typeinfo_cast<CustomObjectInterface*>(this->addObjectFromVector(
                objectVectors.first,
                objectVectors.second
            ))) {
                customObject->postInit();
                customObject->postEditorInit();
            } else {
                log::warn("Failed to initialize object");
            }
        } else {
            log::warn("Failed to load object: {}", std::move(objectVectorsResult).unwrapErr());
        }
    }

    LevelEditorLayer::createObjectsFromSetup(setup);
}

CCArray* ModLevelEditorLayer::createObjectsFromString(const std::string& str, const bool noUndo, const bool noLimit) {
    CCArrayExt<GameObject> objectList = LevelEditorLayer::createObjectsFromString(str, noUndo, noLimit);

    for (GameObject* object : objectList) {
        if (CustomObjectInterface* customObject = typeinfo_cast<CustomObjectInterface*>(object)) {
            customObject->postInit();
            customObject->postEditorInit();
        }
    }

    return objectList.inner();
}

GameObject* ModLevelEditorLayer::createObject(const int key, const CCPoint position, const bool noUndo) {
    GameObject* object = LevelEditorLayer::createObject(key, position, noUndo);

    if (key >= ObjectAPI::getBaseCustomObjectID()) {
        if (CustomObjectInterface* customObject = typeinfo_cast<CustomObjectInterface*>(object)) {
            customObject->postInit();
            customObject->postEditorInit();
        } else {
            log::warn("Failed to initialize object");
        }
    }

    return object;
}