#include "pch.h"
#include "ParseCoordinator.h"
#include "IParseHandler.h"

namespace Fiea::GameEngine
{
    RTTI_DEFINITIONS(ParseCoordinator::Wrapper);

    /**
    * @brief Constructor for ParseCoordinator class
    * Initializes the ParseCoordinator with the provided wrapper
    * @param wrapper Pointer to the wrapper object.
    */
    ParseCoordinator::ParseCoordinator(Wrapper* wrapper) : wrapper(wrapper) {}

    /**
    * @brief Destructor for ParseCoordinator class.
    * Clears the list of helpers.
    */
    ParseCoordinator::~ParseCoordinator()
    {
        helpers.clear(); // Clear the list of helpers
        wrapper = nullptr;
    }

    /**
    * @brief Adds a parse handler to the list of helpers.
    * @param helper Reference to the parse handler to be added.
    */
    void ParseCoordinator::AddHelper(IParseHandler& helper)
    {
        helpers.push_back(&helper); // Add the helper to the list
    }

    /**
    * @brief Removes a parse handler from the list of helpers.
    * Throws an out_of_range exception if there are no helpers to remove.
    * @param helper Reference to the parse handler to be removed.
    */
    void ParseCoordinator::RemoveHelper(IParseHandler& helper)
    {
        if (helpers.empty()) {
            throw std::out_of_range("No helpers to remove");
        }

        auto it = std::find(helpers.begin(), helpers.end(), &helper);
        if (it != helpers.end()) {
            helpers.erase(it); // Remove the helper from the list
        }
    }

    /**
    * @brief Deserializes JSON data from a string.
    * Parses the JSON data and invokes ParseMembers to handle the parsing.
    * @param jsonData The JSON data in string format.
    * @return True if deserialization is successful, false otherwise.
    */
    bool ParseCoordinator::DeserializeObject(const std::string& jsonData)
    {
        try {
            Json::Value root;
            Json::CharReaderBuilder builder;
            std::unique_ptr<Json::CharReader> reader(builder.newCharReader());
            Json::String errs;

            if (reader->parse(jsonData.c_str(), jsonData.c_str() + jsonData.length(), &root, &errs)) {
                ParseMembers(root); // Parse the JSON object
                return true; // Deserialization successful
            }
            else {
                std::cerr << "Failed to parse JSON: " << errs << std::endl;
                return false; // Deserialization failed
            }
        }
        catch (const std::exception& e) {
            std::cerr << "Exception occurred during deserialization: " << e.what() << std::endl;
            return false; // Deserialization failed
        }
    }

    /**
    * @brief Deserializes JSON data from a file.
    * Opens the file, reads the JSON data, and invokes DeserializeObject to handle the parsing.
    * @param filename The name of the file containing JSON data.
    * @return True if deserialization is successful, false otherwise.
    */
    bool ParseCoordinator::DeserializeObjectFromFile(const std::string& filename)
    {
        std::ifstream file(filename);
        if (file.is_open()) {
            std::string jsonData((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
            return DeserializeObject(jsonData); // Deserialize JSON from file
        }
        else {
            std::cerr << "Failed to open file: " << filename << std::endl;
            return false; // File opening failed
        }
    }

    /**
    * @brief Parses JSON object members recursively.
    * Recursively parses the members of a JSON object.
    * @param value The JSON object to be parsed.
    */
    void ParseCoordinator::ParseMembers(Json::Value value)
    {
        if (value.isObject()) {
            for (const auto& member : value.getMemberNames())
            {
                Parse(value[member], member, false); // Parse object members
            }
        }
        else if (value.isArray())
        {
            for (const auto& element : value)
            {
                ParseMembers(element); // Recursively parse array elements
            }
        }
    }

    /**
    * @brief Parses a JSON value.
    * Iterates through the list of helpers and invokes their StartHandler and EndHandler functions.
    * @param value The JSON value to be parsed.
    * @param key The key associated with the JSON value.
    * @param isArrayElement Indicates whether the value is part of an array.
    */
    void ParseCoordinator::Parse(Json::Value& value, const std::string& key, bool isArrayElement)
    {
        for (auto helper : helpers) {
            if (helper->StartHandler(*wrapper, key, value, isArrayElement))
            {
                // Increment the depth before parsing members
                wrapper->IncrementDepth();
                ParseMembers(value);
                // Decrement the depth after parsing members
                wrapper->DecrementDepth();
                helper->EndHandler(value, *wrapper, key);
                return;
            }
        }
    }

    /**
    * @brief Returns the wrapper associated with the ParseCoordinator.
    * @return Pointer to the wrapper object.
    */
    ParseCoordinator::Wrapper* ParseCoordinator::GetWrapper()
    {
        return wrapper;
    }
}