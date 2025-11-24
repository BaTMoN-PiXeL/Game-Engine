#include "pch.h"
#include "AttributedHandler.h"
#include "Factory.h"
#include "FactoryManager.h"

namespace Fiea::GameEngine
{
	RTTI_DEFINITIONS(AttributedHandler::Wrapper);

	/**
	* @brief Compares this Wrapper object with another RTTI object for equality.
	* @param rhs The other RTTI object to compare with.
	* @return True if the objects are equal, false otherwise.
	*/
	bool AttributedHandler::Wrapper::Equals(const RTTI* rhs) const
	{
		if (rhs == nullptr) return false;

		const AttributedHandler::Wrapper* other = rhs->As<AttributedHandler::Wrapper>();
		return rootScope == other->rootScope;
	}

	/**
	* @brief Initializes the AttributedHandler.
	*/
	void AttributedHandler::Initialize()
	{
		initializeCalled = true;
	}

	/**
	* @brief Cleans up resources used by the AttributedHandler.
	*/
	void AttributedHandler::Cleanup()
	{
		cleanupCalled = true;
	}

	/**
	* @brief constructor for the Wrapper class.
	*/
	AttributedHandler::Wrapper::Wrapper()
	{
		rootScope = new Scope();
		SetCurrentScope(rootScope);
	}

	/**
	* @brief Destructor for the Wrapper class.
	*/
	AttributedHandler::Wrapper::~Wrapper()
	{
		delete rootScope;
	}

	/**
	* @brief Sets the root Scope for the Wrapper.
	* @param scope The root Scope to set.
	*/
	void AttributedHandler::Wrapper::setRoot(Scope* scope)
	{
		rootScope = scope;
		SetCurrentScope(rootScope);
	}

	/**
	* @brief Sets the current Scope for the Wrapper.
	* @param scope The Scope to set as current.
	* @return The current Scope.
	*/
	Scope* AttributedHandler::Wrapper::SetCurrentScope(Scope* scope)
	{
		crtScope = scope;
		return crtScope;
	}
	
	/**
	* @brief Resets the parent Scope for the Wrapper.
	* @param scope The Scope whose parent needs to be reset.
	* @return The new current Scope.
	*/
	Scope* AttributedHandler::Wrapper::resetParent(Scope* scope)
	{
		crtScope = scope->GetParent();
		return crtScope;
	}

	/**
	* @brief Starts the handling process for parsing JSON data.
	* @param wrapper The wrapper containing the Scope to handle.
	* @param key The key of the JSON data being processed.
	* @param value The JSON value being processed.
	* @param isArrayElement Indicates whether the JSON value is an array element.
	* @return True if handling started successfully, false otherwise.
	*/
	bool AttributedHandler::StartHandler(ParseCoordinator::Wrapper& wrapper, const std::string& key, Json::Value& value, bool isArrayElement)
	{
		AttributedHandler::Wrapper* attributedWrapper = wrapper.As<AttributedHandler::Wrapper>();
		if (attributedWrapper == nullptr) return false;

		if (hasAttribute(key, "obj"))
		{
			Scope nestedScope = attributedWrapper->GetCurrentScope()->AppendScope(key);
			attributedWrapper->SetCurrentScope(&nestedScope);
			return true;
		}

		else if (hasAttribute(key, "AttributedBar"))
		{
			Scope* currentScope = attributedWrapper->GetCurrentScope();
			Scope* nestedScope = FactoryManager<Scope>::Create("AttributedBar");
			attributedWrapper->SetCurrentScope(nestedScope);
			currentScope->Adopt((*nestedScope), key);
			return true;
		}
		return false;
	}

	/**
	* @brief Ends the handling process for parsing JSON data.
	* @param value The JSON value being processed.
	* @param wrapper The wrapper containing the Scope being handled.
	* @param key The key of the JSON data being processed.
	* @return True if handling ended successfully, false otherwise.
	*/
	bool AttributedHandler::EndHandler(Json::Value& value, ParseCoordinator::Wrapper& wrapper, const std::string& key)
	{
		AttributedHandler::Wrapper* attributedWrapper = wrapper.As<AttributedHandler::Wrapper>();
		if (attributedWrapper == nullptr) return false;

		if (hasAttribute(key, "AttributedBar") || hasAttribute(key, "obj"))
		{
			attributedWrapper->resetParent(attributedWrapper->GetCurrentScope());
			return true;
		}
		return false;
	}
}