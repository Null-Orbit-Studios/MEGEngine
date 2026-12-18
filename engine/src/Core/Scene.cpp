#include "MEGEngine/Core/Scene.hpp"
#include "MEGEngine/Core/ScriptedBehaviour.hpp"

const std::vector<std::unique_ptr<Entity>>& Scene::entities() const {
    return _entities;
}

const std::vector<LightData>& Scene::lightData() const {
    return _lightData;
}

Camera& Scene::camera() const {
    return *_camera;
}

void Scene::update() {
    // trigger updates for each entity in the scene
    for (auto& entity : _entities) {
        for (auto& component : entity->getComponents()) {
            if (auto script = dynamic_cast<ScriptedBehaviour*>(component.get())) {
                script->onUpdate();
            }
        }
    }

    // clear and refresh scene light data
    _lightData.clear();
    for (auto& entity : _entities) {
        if (auto* light = dynamic_cast<Light*>(entity.get())) {
            LightData data{};
            data.position = light->getComponent<Transform>()->position();
            data.colour = light->colour();
            data.intensity = light->intensity();
            data.type = light->type();

            _lightData.push_back(data);

            light->clearDirty();
        }
    }
    
    if (_camera) {
        _camera->updateCamMatrix();
    }
}
