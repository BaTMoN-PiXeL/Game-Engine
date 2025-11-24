#pragma once
#include <string>
#include <unordered_map>
#include "Scope.h"
#include "AttributedFoo.h"
#include "AttributedBar.h"
#include "GameObject.h"
#include <memory>
#include <unordered_map>


namespace Fiea::GameEngine
{
    template<class Base>
    class Factory
    {
    public:
        virtual Base* Create() = 0;
        virtual std::string className() = 0;
        virtual ~Factory() = default;
    };
}

// Concrete Factory macro
#define MAKE_FACTORY(BaseType, ConcreteType)                                            \
class ConcreteType##Factory : public Factory<BaseType> {                                \
public:                                                                                 \
    Fiea::GameEngine::ConcreteType* Create() override { return new ConcreteType(); }    \
    std::string ClassName() override { return #ConcreteType; }                          \
};