#include "gmock/gmock.h"

#include "MEGEngine/Core/Camera.hpp"

namespace Test::Mocks {

class MockCamera : public Camera {
public:
    MockCamera(int width, int height) : Camera(width, height) {}

    ~MockCamera() {}

    MOCK_METHOD0(updateCamMatrix, void());
    MOCK_METHOD0(camMatrix, Mat4());
};

}