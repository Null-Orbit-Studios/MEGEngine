#include <gtest/gtest.h>
#include <MEGEngine/Core/Scene.hpp>
#include <fixtures/SceneTestFixture.hpp>

using Test::Fixtures::SceneTestFixture;
using namespace Test;
using ::testing::NiceMock;

/**
 * Test Suite: SceneTestFixture
 * Test Case: creatEntity_AddsToVector
 * 
 * When createEntity<Entity>() is called, an entity is added to the
 * entities vector
 */
TEST_F(SceneTestFixture, createEntity_AddsToVector) {
    Scene scene;

    auto& entity = scene.createEntity<Entity>();
    const auto& entities = sceneEntities(scene);

    // Assert that entities vector contains 1 item
    ASSERT_EQ(entities.size(), 1u);

    // Expect entity in vector to have the same address as that returned by createEntity
    EXPECT_EQ(&entity,entities[0].get());
}


/**
 * Test Suite: SceneTestFixture
 * Test Case: createCameraEntity_AddsToVector
 * 
 * When createEntity<Camera>() is called, a camera entity is added to the
 * entities vector
 */
TEST_F(SceneTestFixture, createCameraEntity_AddsToVector) {
    Scene scene;

    auto& camera = scene.createEntity<Camera>(1, 1);
    const auto& entities = sceneEntities(scene);

    // Assert that entities vector contains 1 item
    ASSERT_EQ(entities.size(), 1u);

    // Expect entity in vector to have the same address as that returned by createEntity
    EXPECT_EQ(&camera,entities[0].get());
}


/**
 * Test Suite: SceneTestFixture
 * Test Case: createCameraEntity_StoresRefToCamera
 * 
 * When createEntity<Camera>() is called, a reference to the camera is stored
 */
TEST_F(SceneTestFixture, createCameraEntity_StoresRefToCamera) {
    Scene scene;

    auto& camera = scene.createEntity<Camera>(1, 1);

    EXPECT_EQ(&camera, &sceneCamera(scene));
    EXPECT_EQ(&camera, &scene.camera());
}


/**
 * Test Suite: SceneTestFixture
 * Test Case: createCameraEntity_Fails_WhenViewportIsZero
 * 
 * When createEntity<Camera>() is called with any value of zero, exception is thrown
 */
TEST_F(SceneTestFixture, createCameraEntity_Fails_WhenViewportIsZero) {
    Scene scene;

    EXPECT_EXIT(scene.createEntity<Camera>(0, 1), testing::KilledBySignal(SIGABRT), ".*");
    EXPECT_EXIT(scene.createEntity<Camera>(1, 0), testing::KilledBySignal(SIGABRT), ".*");
    EXPECT_EXIT(scene.createEntity<Camera>(0, 0), testing::KilledBySignal(SIGABRT), ".*");
}


/**
 * Test Suite: SceneTestFixture
 * Test Case: Update_Succeeds_WhenSceneIsEmpty
 * 
 * When update() is called and the scene is empty, the function passes
 */
TEST_F(SceneTestFixture, Update_Succeeds_WhenSceneIsEmpty) {
    Scene scene;

    ASSERT_EXIT((scene.update(),exit(0)),::testing::ExitedWithCode(0),".*");
}


/**
 * Test Suite: SceneTestFixture
 * Test Case: Update_Succeeds_WhenNoCameraInScene
 * 
 * When update() is called without a camera is in the scene, the
 * function should return no error
 */
TEST_F(SceneTestFixture, Update_Succeeds_WhenNoCameraInScene) {
    Scene scene;

    scene.createEntity<Mocks::MockLight>();

    ASSERT_EXIT((scene.update(),exit(0)),::testing::ExitedWithCode(0),".*");
}

/**
 * Test Suite: SceneTestFixture
 * Test Case: Update_RefreshesCamMatrix
 * 
 * When update() is called, the camera matrix is updated
 */
TEST_F(SceneTestFixture, Update_RefreshesCamMatrix) {
    Scene scene;
    auto& mockCam = scene.createEntity<Mocks::MockCamera>(100, 100);

    // Use mocked camera to check updateCamMatrix gets called
    EXPECT_CALL(mockCam, updateCamMatrix()).Times(::testing::Exactly(1));
    scene.update();
}


/**
 * Test Suite: SceneTestFixture
 * Test Case: Update_TriggersScriptBehaviour
 * 
 * When update() is called, the onUpdate() function gets called
 */
TEST_F(SceneTestFixture, Update_TriggersScriptBehaviour) {
    Scene scene;

    scene.createEntity<Camera>(100, 100);
    auto* mockScript = sceneCamera(scene).addComponent<NiceMock<Mocks::MockScriptedBehaviour>>();

    EXPECT_CALL(*mockScript, onUpdate()).Times(::testing::Exactly(1));

    scene.update();
}


/**
 * Test Suite: SceneTestFixture
 * Test Case: Update_RefreshesLightData
 * 
 * When update() is called, the scene light data is updated
 */
TEST_F(SceneTestFixture, Update_RefreshesLightData) {
    Scene scene;

    // Get light data of empty scene
    std::vector<LightData> emptyLightData = scene.lightData();

    // Add light to scene
    auto& light = scene.createEntity<Light>();
    light.setType(LightType::SPOT_LIGHT);
    light.setColour(Colour(255.0f, 255.0f, 255.0f, 255.0f));
    light.setIntensity(1.0f);
    light.getComponent<Transform>()->setPosition({17, 38, 0});

    // Call update
    scene.update();

    // Check light data has changed
    auto& lightData = scene.lightData();
    ASSERT_NE(emptyLightData.size(), lightData.size());

    // Check light data is correct
    EXPECT_EQ(lightData[0].position.x, light.getComponent<Transform>()->position().x);
    EXPECT_EQ(lightData[0].position.y, light.getComponent<Transform>()->position().y);
    EXPECT_EQ(lightData[0].position.z, light.getComponent<Transform>()->position().z);
    EXPECT_EQ(lightData[0].type, light.type());
    EXPECT_EQ(lightData[0].colour.r, light.colour().r);
    EXPECT_EQ(lightData[0].colour.g, light.colour().g);
    EXPECT_EQ(lightData[0].colour.b, light.colour().b);
    EXPECT_EQ(lightData[0].colour.a, light.colour().a);
    EXPECT_EQ(lightData[0].intensity, light.intensity());

    // Change values of light in scene
    light.setType(LightType::POINT_LIGHT);
    light.setColour(Colour(100.0f, 100.0f, 100.0f, 255.0f));
    light.setIntensity(10.0f);
    light.getComponent<Transform>()->setPosition({69, 420, 0});

    // Call update
    scene.update();

    // check light data is correct
    EXPECT_EQ(lightData[0].position.x, light.getComponent<Transform>()->position().x);
    EXPECT_EQ(lightData[0].position.y, light.getComponent<Transform>()->position().y);
    EXPECT_EQ(lightData[0].position.z, light.getComponent<Transform>()->position().z);
    EXPECT_EQ(lightData[0].type, light.type());
    EXPECT_EQ(lightData[0].colour.r, light.colour().r);
    EXPECT_EQ(lightData[0].colour.g, light.colour().g);
    EXPECT_EQ(lightData[0].colour.b, light.colour().b);
    EXPECT_EQ(lightData[0].colour.a, light.colour().a);
    EXPECT_EQ(lightData[0].intensity, light.intensity());
}
