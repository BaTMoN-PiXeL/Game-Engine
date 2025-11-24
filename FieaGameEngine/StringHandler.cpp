#include "pch.h"
#include "TableHandler.h"
#include "StringHandler.h"
#include "AttributedHandler.h"

namespace Fiea::GameEngine
{

	RTTI_DEFINITIONS(StringHandler::Wrapper);

	void StringHandler::Initialize()
	{
		initializeCalled = true;
	}

	void StringHandler::Cleanup()
	{
		cleanupCalled = true;
	}

	/**
	 * @brief Handles the start of parsing for a string value.
	 *
	 * @param wrapper The wrapper object for handling scope and depth.
	 * @param key The key associated with the parsed value.
	 * @param value The JSON value being parsed.
	 * @param isArrayElement Indicates whether the value is part of an array.
	 * @return true if the start of parsing is successful, false otherwise.
	 */
	bool StringHandler::StartHandler(ParseCoordinator::Wrapper& wrapper, const std::string& key, Json::Value& value, bool isArrayElement)
	{
		TableHandler::Wrapper* tableWrapper = wrapper.As<TableHandler::Wrapper>();
		AttributedHandler::Wrapper* attributedWrapper = wrapper.As<AttributedHandler::Wrapper>();
		if (tableWrapper != nullptr)
		{
			if (hasAttribute(key, "str"))
			{
				if (value.isString())
				{
					Datum& datum = tableWrapper->GetCurrentScope()->Append(key);
					datum.AddItem(value.asString());
					return true;
				}

				if (value.isArray())
				{
					if (value[0].isString())
					{
						for (unsigned int i = 0; i < value.size(); ++i)
						{
							Datum& datum= tableWrapper->GetCurrentScope()->Append(key);
							datum.AddItem(value[i].asString());
						}
						return true;
					}
				}
			}
		}
		if (attributedWrapper != nullptr)
		{
			if (hasAttribute(key, "str"))
			{
				if (value.isString())
				{
					Datum& datum = attributedWrapper->GetCurrentScope()->Append(key);
					datum.AddItem(value.asString());
					return true;
				}

				if (value.isArray())
				{
					if (value[0].isString())
					{
						for (unsigned int i = 0; i < value.size(); ++i)
						{
							Datum& datum = attributedWrapper->GetCurrentScope()->Append(key);
							datum.AddItem(value[i].asString());
						}
						return true;
					}
				}
			}
		}
		return false;
	}

	/**
	* @brief Handles the end of parsing for a string value.
	*
	* @param value The JSON value being parsed.
	* @param wrapper The wrapper object for handling scope and depth.
	* @param key The key associated with the parsed value.
	* @return true if the end of parsing is successful, false otherwise.
	*/
	bool StringHandler::EndHandler(Json::Value& value, ParseCoordinator::Wrapper& wrapper, const std::string& key)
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