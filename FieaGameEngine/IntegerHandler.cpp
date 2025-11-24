#include "pch.h"
#include "IntegerHandler.h"
#include "TableHandler.h"
#include "AttributedHandler.h"

namespace Fiea::GameEngine 
{
    RTTI_DEFINITIONS(IntegerHandler::Wrapper);

    /**
    * @brief Initializes the IntegerParseHandler.
    * Sets the initializeCalled flag to true.
    */
    void IntegerHandler::Initialize() 
    {
        initializeCalled = true;
    }

    /**
    * @brief Cleans up resources used by the IntegerParseHandler.
    * Sets the cleanupCalled flag to true.
    */
    void IntegerHandler::Cleanup() 
    {
        cleanupCalled = true;
    }

    /**
    * @brief Handles the start of parsing for an integer value.
    * 
    * This function checks if the JSON value is an integer. If it is, it retrieves the integer value
    * and adds it to the wrapper. Returns true if the value was handled successfully, false otherwise.
    * 
    * @param wrapper The wrapper object containing parsing information.
    * @param key The key associated with the JSON value.
    * @param value The JSON value being parsed.
    * @param isArrayElement Indicates whether the value is part of an array.
    * @return True if the value was handled successfully, false otherwise.
    */
    bool IntegerHandler::StartHandler(ParseCoordinator::Wrapper& wrapper, const std::string& key, Json::Value& value, bool isArrayElement) 
	{
		TableHandler::Wrapper* tableWrapper = wrapper.As<TableHandler::Wrapper>();
		AttributedHandler::Wrapper* attributedWrapper = wrapper.As<AttributedHandler::Wrapper>();
		if (tableWrapper != nullptr)
		{
			if (hasAttribute(key, "int"))
			{
				if (value.isInt())
				{
					Datum& datum = tableWrapper->GetCurrentScope()->Append(key);
					datum.AddItem(value.asInt());
					return true;
				}

				if (value.isArray())
				{
					if (value[0].isInt())
					{
						for (unsigned int i = 0; i < value.size(); ++i)
						{
							Datum& datum = tableWrapper->GetCurrentScope()->Append(key);
							datum.AddItem(value[i].asInt());
						}
					}
					return true;
				}
			}
		}

		if (attributedWrapper != nullptr)
		{
			if (hasAttribute(key, "int"))
			{
				if (value.isInt())
				{
					Datum& datum = attributedWrapper->GetCurrentScope()->Append(key);
					datum.AddItem(value.asInt());
					return true;
				}

				if (value.isArray())
				{
					if (value[0].isInt())
					{
						for (unsigned int i = 0; i < value.size(); ++i)
						{
							Datum& datum = attributedWrapper->GetCurrentScope()->Append(key);
							datum.AddItem(value[i].asInt());
						}
					}
					return true;
				}
			}
		}

		return false;
	}


    /**
    * @brief Handles the end of parsing for an integer value.
    *
    * This function is currently empty as no specific cleanup is required at the end of parsing an integer value.
    * Returns true to indicate successful handling of the end of parsing.
    *
    * @param wrapper The wrapper object containing parsing information.
    * @param key The key associated with the JSON value.
    * @return True if the end of parsing was handled successfully, false otherwise.
    */
    bool IntegerHandler::EndHandler(Json::Value& value, ParseCoordinator::Wrapper& wrapper, const std::string& key)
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