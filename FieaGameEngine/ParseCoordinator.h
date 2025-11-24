#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <json/json.h>
#include "RTTI.h"

namespace Fiea::GameEngine 
{

    class IParseHandler;
    class ParseCoordinator 
    {
    public:
        class Wrapper : public RTTI 
        {

            RTTI_DECLARATIONS(Wrapper, RTTI);

        protected:
            size_t nestingDepth;

        public:
            Wrapper() : nestingDepth(0) {}

            ~Wrapper() = default;

            void IncrementDepth() { nestingDepth++; }

            void DecrementDepth() { nestingDepth--; };

            size_t Depth() const { return nestingDepth; }

        };

    private:

        Wrapper* wrapper;

        std::vector<IParseHandler*> helpers;

        void ParseMembers(Json::Value value);

        void Parse(Json::Value& value, const std::string& key = "", bool isArrayElement = false);

    public:
        ParseCoordinator(Wrapper* wrapper);

        ~ParseCoordinator();

        void AddHelper(IParseHandler& helper);

        void RemoveHelper(IParseHandler& helper);

        bool DeserializeObject(const std::string& jsonData);

        bool DeserializeObjectFromFile(const std::string& filename);

        Wrapper* GetWrapper();
    };
}