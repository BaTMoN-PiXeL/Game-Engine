#include "pch.h"
#include "TableHandler.h"
#include "Scope.h"
#include "Factory.h"
#include "Scope.h"
#include "Attributed.h"
#include "AttributedFoo.h"
#include "AttributedBar.h"
#include "AttributedHandler.h"


namespace Fiea::GameEngine
{
    RTTI_DEFINITIONS(TableHandler::Wrapper);

    Scope* TableHandler::Wrapper::SetCurrentScope(Scope* scope)
    {
        subScopes.push_back(crtScope);
        crtScope = scope;
        return crtScope;
    }

    Scope* TableHandler::Wrapper::resetParent(Scope* scope)
    {
        crtScope = scope->GetParent();
        return crtScope;
    }

    /**
    * @brief Initializes the TableHandler.
    */
    void TableHandler::Initialize()
    {
        initializeCalled = true;
    }

    /**
    * @brief Cleans up resources used by the TableHandler.
    */
    void TableHandler::Cleanup()
    {
        cleanupCalled = true;
    }

    /**
    * @brief Handles the start of parsing for a Scope object
    * @param wrapper The wrapper containing contextual information for parsing.
    * @param key The key of the JSON object.
    * @param value The value of the JSON object.
    * @param isArrayElement Indicates whether the value is an element of an array.
    * @return True if parsing was successful, false otherwise.
    */
    bool TableHandler::StartHandler(ParseCoordinator::Wrapper& wrapper, const std::string& key, Json::Value& value, bool isArrayElement)
    {
        TableHandler::Wrapper* scopeWrapper = wrapper.As<TableHandler::Wrapper>();

        if (scopeWrapper == nullptr) return false;

        if (value.isObject())
        {
            Scope nestedScope = scopeWrapper->GetCurrentScope()->AppendScope(key);
            scopeWrapper->SetCurrentScope(&nestedScope);
            return true;
        }
        return false;
    }

    /**
    * @brief Handles the end of parsing for a Scope object
    * @param wrapper The wrapper containing contextual information for parsing.
    * @param key The key of the JSON object.
    * @return True if parsing was successful, false otherwise.
    */
    bool TableHandler::EndHandler(Json::Value& value, ParseCoordinator::Wrapper& wrapper, const std::string& key)
    {
        TableHandler::Wrapper* scopeWrapper = wrapper.As<TableHandler::Wrapper>();
        AttributedHandler::Wrapper* attwrapper = wrapper.As<AttributedHandler::Wrapper>();
        if (scopeWrapper == nullptr) return false;

        if (value.isObject())
        {
            scopeWrapper->resetParent(scopeWrapper->GetCurrentScope());
            return true;
        }
        return false;
    }

}