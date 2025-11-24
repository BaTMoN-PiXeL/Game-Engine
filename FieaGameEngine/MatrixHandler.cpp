#include "pch.h"
#include "MatrixHandler.h"
#include "TableHandler.h"
#include "AttributedHandler.h"
#include <glm/glm.hpp>
#include <sstream>
#include <stdexcept>
#include <string>
#include <regex>
#include <json/json.h>

namespace Fiea::GameEngine
{
	RTTI_DEFINITIONS(MatrixHandler::Wrapper);

	void MatrixHandler::Initialize()
	{
		initializeCalled = true;
	}
	
	void MatrixHandler::Cleanup()
	{
		cleanupCalled = true;
	}

	/**
	* @brief Handles the start of parsing for a matrix.
	*
	* @param wrapper The wrapper object for handling scope and depth.
	* @param key The key associated with the parsed value.
	* @param value The JSON value being parsed.
	* @param isArrayElement A flag indicating if the value is an element of an array.
	* @return true if the start of parsing is successful, false otherwise.
	*/
	bool MatrixHandler::StartHandler(ParseCoordinator::Wrapper& wrapper, const std::string& key, Json::Value& value, bool isArrayElement)
	{
		TableHandler::Wrapper* tableWrapper = wrapper.As<TableHandler::Wrapper>();
		AttributedHandler::Wrapper* attributedWrapper = wrapper.As<AttributedHandler::Wrapper>();
		if (tableWrapper != nullptr)
		{
			if (hasAttribute(key, "mat"))
			{
				if (isMat4(value))
				{

					Datum& datum = tableWrapper->GetCurrentScope()->Append(key);
					datum.AddItem(JsonToMat4(value));
					return true;
				}

			}
		}
		if (attributedWrapper != nullptr)
		{
			if (hasAttribute(key, "mat"))
			{
				if (isMat4(value))
				{

					Datum& datum = attributedWrapper->GetCurrentScope()->Append(key);
					datum.AddItem(JsonToMat4(value));
					return true;
				}
			}

		}
		return false;
	}

	/**
	* @brief Handles the end of parsing for a matrix.
	*
	* @param value The JSON value being parsed.
	* @param wrapper The wrapper object for handling scope and depth.
	* @param key The key associated with the parsed value.
	* @return true if the end of parsing is successful, false otherwise.
	*/
	bool MatrixHandler::EndHandler(Json::Value& value, ParseCoordinator::Wrapper& wrapper, const std::string& key)
	{
		TableHandler::Wrapper* tableWrapper = wrapper.As<TableHandler::Wrapper>();
		AttributedHandler::Wrapper* attributedWrapper = wrapper.As<AttributedHandler::Wrapper>();
		if (tableWrapper && attributedWrapper == nullptr)
		{
			return false;
		}

		return true;
	}

	/**
    * @brief Checks if a JSON value represents a glm::mat4.
    * @param jsonValue The JSON value to check.
    * @return True if the JSON value represents a glm::mat4, false otherwise.
    */
	bool MatrixHandler::isMat4(Json::Value& jsonValue)
	{
		// Check if the JSON value is an array with 4 elements (rows)
		if (!jsonValue.isArray() || jsonValue.size() != 4)
		{
			return false; // JSON value does not represent a valid glm::mat4 (incorrect row count)
		}

		// Iterate through each row of the array
		for (unsigned int i = 0; i < 4; ++i) {
			// Check if each row is an array with 4 elements (columns)
			if (!jsonValue[i].isArray() || jsonValue[i].size() != 4)
			{
				return false; // JSON value does not represent a valid glm::mat4 (incorrect column count)
			}

			// Iterate through each element in the row
			for (unsigned int j = 0; j < 4; ++j)
			{
				// Check if each element is a numerical value
				if (!jsonValue[i][j].isNumeric())
				{
					return false; // JSON value does not represent a valid glm::mat4 (non-numeric element found)
				}
			}
		}

		return true;
	}

	/**
	* @brief Converts a JSON value to a glm::mat4.
	* @param jsonValue The JSON value representing the mat4.
	* @return The glm::mat4 object.
	*/
	glm::mat4 MatrixHandler::JsonToMat4(const Json::Value& jsonValue)
	{
		glm::mat4 mat4Value;
		for (unsigned int i = 0; i < 4; ++i) {
			for (unsigned int j = 0; j < 4; ++j) {
				mat4Value[i][j] = jsonValue[i][j].asFloat();
			}
		}
		return mat4Value;
	}

}