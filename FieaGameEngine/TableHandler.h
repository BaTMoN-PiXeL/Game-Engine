#pragma once
#include "IParseHandler.h"
#include "Scope.h"
#include <json/json.h>
#include <regex>
#include <glm/glm.hpp>

namespace Fiea::GameEngine
{
    class TableHandler final :public IParseHandler
    {
    public:
        class Wrapper : public ParseCoordinator::Wrapper
        {
            RTTI_DECLARATIONS(TableHandler::Wrapper, ParseCoordinator::Wrapper);

        private:

            Scope* rootScope;
            Scope* crtScope;
            std::vector<Scope*> subScopes;

        public:

            Wrapper() = delete;
            Wrapper(Scope* passScope) : rootScope(passScope), crtScope(passScope) {};
            Scope* GetCurrentScope() const { return crtScope; }
            Scope* GetRoot() const { return rootScope; }
            Scope* SetCurrentScope(Scope* newScope);
            Scope* resetParent(Scope* scope);
        };

        void Initialize() override;
        void Cleanup() override;
        bool StartHandler(ParseCoordinator::Wrapper& wrapper, const std::string& key, Json::Value& value, bool isArrayElement) override;
        bool EndHandler(Json::Value& value, ParseCoordinator::Wrapper& wrapper, const std::string& key) override;

        bool initializeCalled{ false };
        bool cleanupCalled{ false };
        
    };
}