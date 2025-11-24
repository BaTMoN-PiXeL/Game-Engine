#include "pch.h"
#include "FloatHandler.h"
#include "TableHandler.h"
#include "AttributedHandler.h"


namespace Fiea::GameEngine
{
#pragma region TestIntegerHandler::Wrapper

	RTTI_DEFINITIONS(FloatHandler::Wrapper);

	/**
	* @brief Initializes the IntegerParseHandler.
	* Sets the initializeCalled flag to true.
	*/
	void FloatHandler::Initialize()
	{
		initializeCalled = true;
	}

	/**
	* @brief Cleans up resources used by the IntegerParseHandler.
	* Sets the cleanupCalled flag to true.
	*/
	void FloatHandler::Cleanup()
	{
		cleanupCalled = true;
	}

	/**
    * @brief Handles the start of parsing for an float value.
    *
    * This function checks if the JSON value is an float. Returns true if the value was handled successfully, false otherwise.
    *
    * @param wrapper The wrapper object containing parsing information.
    * @param key The key associated with the JSON value.
    * @param value The JSON value being parsed.
    * @param isArrayElement Indicates whether the value is part of an array.
    * @return True if the value was handled successfully, false otherwise.
    */
	bool FloatHandler::StartHandler(ParseCoordinator::Wrapper& wrapper, const std::string& key, Json::Value& value, bool isArrayElement)
	{
		TableHandler::Wrapper* tableWrapper = wrapper.As<TableHandler::Wrapper>();
		AttributedHandler::Wrapper* attributedWrapper = wrapper.As<AttributedHandler::Wrapper>();
		if (tableWrapper != nullptr)
		{
			if (hasAttribute(key, "float"))
			{
				if (value.isDouble())
				{
					Datum& datum = tableWrapper->GetCurrentScope()->Append(key);
					datum.AddItem(value.asFloat());
					return true;
				}

				if (value.isArray())
				{
					if (value[0].isDouble())
					{
						for (unsigned int i = 0; i < value.size(); ++i)
						{
							Datum& datum = tableWrapper->GetCurrentScope()->Append(key);
							datum.AddItem(value[i].asFloat());
						}
						return true;
					}
				}
			}
		}

		if (attributedWrapper != nullptr)
		{
			if (hasAttribute(key, "float"))
			{
				if (value.isDouble())
				{
					Datum& datum = attributedWrapper->GetCurrentScope()->Append(key);
					datum.AddItem(value.asFloat());
					return true;
				}

				if (value.isArray())
				{
					if (value[0].isDouble())
					{
						for (unsigned int i = 0; i < value.size(); ++i)
						{
							Datum& datum = attributedWrapper->GetCurrentScope()->Append(key);
							datum.AddItem(value[i].asFloat());
						}
					}
					return true;
				}
			}
		}
		return false;
	}

	/**
    * @brief Handles the end of parsing for a float value.
    *
    * Returns true to indicate successful handling of the end of parsing.
    *
    * @param wrapper The wrapper object containing parsing information.
    * @param key The key associated with the JSON value.
    * @return True if the end of parsing was handled successfully, false otherwise.
    */
	bool FloatHandler::EndHandler(Json::Value& value, ParseCoordinator::Wrapper& wrapper, const std::string& key)
	{
		TableHandler::Wrapper* tableWrapper = wrapper.As<TableHandler::Wrapper>();
		AttributedHandler::Wrapper* attributedWrapper = wrapper.As<AttributedHandler::Wrapper>();

		if (tableWrapper && attributedWrapper == nullptr)
		{
			return false;
		}

		return true;
	}
}
