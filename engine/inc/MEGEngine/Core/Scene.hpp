#ifndef MEGENGINEPROJECT_SCENE_H
#define MEGENGINEPROJECT_SCENE_H

#include <memory>
#include <vector>
#include <assert.h>

#include "MEGEngine/Common.hpp"
#include "MEGEngine/Core/Entity.hpp"
#include "MEGEngine/Core/Light.hpp"
#include "MEGEngine/Core/Camera.hpp"

/**
 * For unit tests
 * 
 * Forward declared as this class doesn't need any
 * knowledge of it's implementation or dependency on it
 */
namespace Test::Fixtures {
    class SceneTestFixture;
}

class ENGINE_API Scene {
public:
    Scene() = default;
    ~Scene() = default;

    // Template allows for creation of entities AND entity sub-types.
    // i.e. lights, which can have a colour without requiring a mesh renderer
    template<typename T>
    T& createEntity()
    {
        static_assert(std::is_base_of_v<Entity, T>);

        auto entity = std::make_unique<T>();
        T& ref = *entity;
        _entities.push_back(std::move(entity));

        return ref;
    }

    // Special entity creation for camera type.
    template<typename T>
    T& createEntity(float width, float height) {
        static_assert(std::is_base_of_v<Camera, T>);
        assert(width > 0 && height > 0);

        auto entity = std::make_unique<T>(width, height);
        T& ref = *entity;
        _entities.push_back(std::move(entity));

        _camera = &ref;

        return ref;
    }

    void update();

    const std::vector<std::unique_ptr<Entity>>& entities() const;

    const std::vector<LightData>& lightData() const;

    Camera& camera() const;

private:
    std::vector<std::unique_ptr<Entity>> _entities;
    std::vector<LightData> _lightData;
    Camera* _camera = nullptr;



    /**
     * For unit tests
     */
    friend Test::Fixtures::SceneTestFixture;
};


#endif //MEGENGINEPROJECT_SCENE_H