#include <MEGEngine/Core/Scene.hpp>

#include <mocks/MockLight.hpp>
#include <mocks/MockCamera.hpp>
#include <mocks/MockScriptedBehaviour.hpp>

namespace Test::Fixtures {

class SceneTestFixture : public ::testing::Test {
protected:
    // Access scene private variables
    std::vector<std::unique_ptr<Entity>>& sceneEntities(Scene& s) { return s._entities; }
    Camera& sceneCamera(Scene& s) { return *s._camera; }

    void SetUp() override {

    }

    void TearDown() override {

    }    
};

}