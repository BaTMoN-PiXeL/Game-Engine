#include "pch.h"
#include "Factory.h"

namespace Fiea::GameEngine 
{
    // Abstract Factory class implementation
    template <class AbstractProduct>
    AbstractFactory<AbstractProduct>& AbstractFactory<AbstractProduct>::Find(const std::string& className) 
    {
        auto it = factories().find(className);
        if (it != factories().end()) {
            return *it->second;
        }
        static AbstractFactory<AbstractProduct> defaultFactory;
        return defaultFactory;
    }

    template <class AbstractProduct>
    AbstractProduct* AbstractFactory<AbstractProduct>::Create(const std::string& className) 
    {
        auto it = factories().find(className);
        if (it != factories().end()) {
            return it->second->Create();
        }
        return nullptr;
    }

    template <class AbstractProduct>
    void AbstractFactory<AbstractProduct>::Add(AbstractFactory& factory) 
    {
        factories()[factory.ClassName()] = &factory;
    }

    template <class AbstractProduct>
    void AbstractFactory<AbstractProduct>::Remove(AbstractFactory& factory) 
    {
        auto it = factories().find(factory.ClassName());
        if (it != factories().end()) 
        {
            factories().erase(it);
        }
    }

    template <class AbstractProduct>
    std::unordered_map<std::string, AbstractFactory<AbstractProduct>*>& AbstractFactory<AbstractProduct>::factories() 
    {
        static std::unordered_map<std::string, AbstractFactory<AbstractProduct>*> factoryMap;
        return factoryMap;
    }
