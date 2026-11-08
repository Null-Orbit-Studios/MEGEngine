#include "gmock/gmock.h"

#include "MEGEngine/Core/ScriptedBehaviour.hpp"

namespace Test::Mocks {

class MockScriptedBehaviour : public ScriptedBehaviour {
public:
    MockScriptedBehaviour() : ScriptedBehaviour() {}

    ~MockScriptedBehaviour() {}

    MOCK_METHOD0(onStart, void());
    MOCK_METHOD0(onUpdate, void());
};

}