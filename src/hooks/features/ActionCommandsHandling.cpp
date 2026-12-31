#include "ActionCommandsHandling.hpp"
#include <object_collab.hpp>

using namespace object_collab::prelude;
using namespace geode::prelude;

void ActionCommandsModGJEffectManager::controlActionsForControlID(const int id, const GJActionCommand command) {
    GJEffectManager::controlActionsForControlID(id, command);

    for (const GroupCommandObject2& groupCommandObject : m_groupCommandVector) {
        if (groupCommandObject.m_controlID != id) continue;

        CUSTOM_OBJECT_IMPLEMENT(groupCommandObject.m_gameObject, CustomObjectInterface, custom, {
            const ObjectTraits& traits = custom->getTraits();

            if (traits.hasControlIDCommand()) {
                traits.controlIDCommand(command);
            }
        });
    }
}

void ActionCommandsModGJBaseGameLayer::controlTriggersInGroup(const int group, const GJActionCommand command) {
    GJBaseGameLayer::controlTriggersInGroup(group, command);

    for (GameObject* object : CCArrayExt<GameObject*>(this->getGroup(group))) {
        CUSTOM_OBJECT_IMPLEMENT(object, CustomObjectInterface, custom, {
            const ObjectTraits& traits = custom->getTraits();

            if (traits.hasObjectGroupCommand()) {
                traits.objectGroupCommand(command);
            }
        });
    }
}