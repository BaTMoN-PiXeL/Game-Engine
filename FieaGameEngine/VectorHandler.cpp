#include "pch.h"
#include <glm/glm.hpp>
#include <sstream>
#include <stdexcept>
#include <string>
#include "VectorHandler.h"
#include "TableHandler.h"
#include <regex>
#include <json/json.h>
#include "AttributedHandler.h"

namespace Fiea::GameEngine
{
	RTTI_DEFINITIONS(VectorHandler::Wrapper);

	void VectorHandler::Initialize()
	{
		initializeCalled = true;
	}

	void VectorHandler::Cleanup()
	{
		cleanupCalled = true;
	}

	/**
	 * @brief Checks if the JSON value represents a valid 4-dimensional vector.
	 *
	 * @param value The JSON value to check.
	 * @return True if the value represents a valid vector, false otherwise.
	 */
	bool VectorHandler::StartHandler(ParseCoordinator::Wrapper& wrapper, const std::string& key, Json::Value& value, bool isArrayElement)
	{
		TableHandler::Wrapper* tableWrapper = wrapper.As<TableHandler::Wrapper>();
		AttributedHandler::Wrapper* attributedWrapper = wrapper.As<AttributedHandler::Wrapper>();
		if (tableWrapper != nullptr)
		{
			if (hasAttribute(key, "vec"))
			{
				if (isVector(value))
				{
					glm::vec4 vec = glm::vec4(value[0].asFloat(), value[1].asFloat(), value[2].asFloat(), value[3].asFloat());
					Datum& datum = tableWrapper->GetCurrentScope()->Append(key);
					datum.AddItem(vec);
					return true;
				}
			}

		}
		if (attributedWrapper != nullptr)
		{
			if (hasAttribute(key, "vec"))
			{
				if (isVector(value))
				{
					glm::vec4 vec = glm::vec4(value[0].asFloat(), value[1].asFloat(), value[2].asFloat(), value[3].asFloat());
					Datum& datum = attributedWrapper->GetCurrentScope()->Append(key);
					datum.AddItem(vec);
					return true;
				}
			}

		}
		return false;
	}

	/**
	 * @brief Ends handling of a JSON object representing a vector.
	 *
	 * @param value The JSON value that was being handled.
	 * @param wrapper The wrapper containing contextual information.
	 * @param key The key of the JSON object.
	 * @return True if handling ended successfully, false otherwise.
	 */
	bool VectorHandler::EndHandler(Json::Value& value, ParseCoordinator::Wrapper& wrapper, const std::string& key)
	{
		TableHandler::Wrapper* tableWrapper = wrapper.As<TableHandler::Wrapper>();
		AttributedHandler::Wrapper* attributedWrapper = wrapper.As<AttributedHandler::Wrapper>();
		if (tableWrapper == nullptr)
		{
			return false;
		}

		return true;
	}

	/**
   * @brief Checks if a JSON value represents a glm::vec4.
   * @param jsonValue The JSON value to check.
   * @return True if the JSON value represents a glm::vec4, false otherwise.
   */
	bool VectorHandler::isVector(Json::Value& jsonValue)
	{
		// Check if the JSON value is an array with 4 elements
		if (!jsonValue.isArray() || jsonValue.size() != 4)
		{
			return false;
		}

		// Iterate through each element in the array
		for (unsigned int i = 0; i < 4; ++i)
		{
			// Check if each element is a numerical value
			if (!jsonValue[i].isNumeric())
			{
				return false; // JSON value does not represent a valid glm::vec4 (non-numeric element found)
			}
		}
		return true;
	}
}