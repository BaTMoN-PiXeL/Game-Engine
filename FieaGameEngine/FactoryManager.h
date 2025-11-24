#pragma once
#include "Factory.h"
#include <memory>
#include <iostream>
#include <unordered_map>
#include <string>

namespace Fiea::GameEngine 
{
    template <class Base>
    class FactoryManager
    {
    public:
        static Factory<Base>& Find(const std::string& classname);
        static void Add(std::unique_ptr<Factory<Base>>&& factory);
        static void Remove(Factory<Base>& factory);
        static Base* Create(const std::string& classname);
        static void Clear();

    private:
        inline static std::unordered_map<std::string, std::unique_ptr<Factory<Base>>> factories;
    };

    class AttributedFooFactory : public Factory<Scope> 
    {
    public: Fiea::GameEngine::AttributedFoo* Create() override
    {
        return new AttributedFoo();
    }
          std::string className() override
          {
              return "AttributedFoo";
          }
    };;

    class AttributedBarFactory : public Factory<Scope> 
    {
    public: Fiea::GameEngine::AttributedBar* Create() override
    {
        return new AttributedBar();
    }
          std::string className() override
          {
              return "AttributedBar";
          }
    };;

    class GameObjectFactory : public Factory<Scope> 
    {
    public: Fiea::GameEngine::GameObject* Create() override
    {
        return new GameObject();
    }
          std::string className() override
          {
              return "GameObject";
          }
    };;
}

#include "FactoryManager.inl"