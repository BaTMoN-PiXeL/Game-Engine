#pragma once
#include "pch.h"
#include "FactoryManager.h"

namespace Fiea::GameEngine
{
    /**
    * @brief Finds the factory associated with the given class name.
    * @tparam Base The base class type of the factories.
    * @param className The name of the class.
    * @return A reference to the found factory.
    * @throw std::runtime_error if the factory for the given class name is not found.
    */
    template <class Base>
    Factory<Base>& FactoryManager<Base>::Find(const std::string& className)
    {
        auto& factoryMap = factories;
        auto it = factoryMap.find(className);
        if (it != factoryMap.end()) 
        {
            return *it->second;
        }
        else
        {
            throw std::runtime_error("Factory not found for class name: " + className);
        }
    }

    /**
    * @brief Creates an instance of the class associated with the given class name.
    * @tparam Base The base class type of the factories.
    * @param className The name of the class.
    * @return A pointer to the created instance, or nullptr if the class is not found.
    */
    template <class Base>
    Base* FactoryManager<Base>::Create(const std::string& className)
    {
        auto it = factories.find(className);
        if (it != factories.end()) 
        {
            return it->second->Create();
        }
        return nullptr;
    }

    /**
    * @brief Adds a factory to the manager.
    * @tparam Base The base class type of the factories.
    * @param factory A unique pointer to the factory to be added.
    */
    template <class Base>
    void FactoryManager<Base>::Add(std::unique_ptr<Factory<Base>>&& factory)
    {
        for (auto& it : factories)
        {
            if (it.second == factory)
            {
                return;
            }
        }
        factories[factory->className()] = std::move(factory);
    }

    /**
    * @brief Removes a factory from the manager.
    * @tparam Base The base class type of the factories.
    * @param factory The factory to be removed.
    */
    template <class Base>
    void FactoryManager<Base>::Remove(Factory<Base>& factory)
    {
        auto it = factories.find(factory.ClassName());
        if (it != factories.end())
        {
            factories.erase(it);
        }
    }

    /**
    * @brief Clears all factories from the manager.
    * @tparam Base The base class type of the factories.
    */
    template <class Base>
    void FactoryManager<Base>::Clear()
    {
        factories.clear();
    }
}