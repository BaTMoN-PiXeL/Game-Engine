#pragma once
#include "IParseHandler.h"
#include <json/json.h>
#include <vector>

namespace Fiea::GameEngine 
{

    class IntegerHandler final : public IParseHandler
    {
    public:
        class Wrapper : public ParseCoordinator::Wrapper 
        {
            RTTI_DECLARATIONS(IntegerHandler::Wrapper, ParseCoordinator::Wrapper);

        private:
            std::vector<int> integers;
            int i;

        public:
            Wrapper() = default;
            ~Wrapper() = default;

            const std::vector<int>& GetIntegers() const
            {
                return integers;
            }

        };

        IntegerHandler() = default;
        ~IntegerHandler() = default;

        void Initialize() override;
        void Cleanup() override;
        bool StartHandler(ParseCoordinator::Wrapper& wrapper, const std::string& key, Json::Value& value, bool isArrayElement) override;
        bool EndHandler(Json::Value& value, ParseCoordinator::Wrapper& wrapper, const std::string& key) override;

        bool initializeCalled{ false };
        bool cleanupCalled{ false };
    };

}