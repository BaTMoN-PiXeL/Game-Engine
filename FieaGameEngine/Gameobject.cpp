#include "pch.h"
#include "GameObject.h"
#include "AttributedBar.h"
#include "FactoryManager.h"
#include "Action.h"
#include "ActionList.h"
#include "ActionListWhile.h"
#include "ActionIncrement.h"

using namespace std::string_literals;
namespace Fiea::GameEngine 
{
    RTTI_DEFINITIONS(GameObject);

    /**
    * @brief Default constructor for GameObject.
    * Initializes the GameObject with default attributes.
    */
    GameObject::GameObject() : Attributed(TypeIdClass())
    {
        this->Append("GameObject").SetType(Datum::DatumType::Table);
        actions = new Scope();
        Adopt(*actions, "Actions");
    }

    /**
    * @brief Parameterized constructor for GameObject.
    * Initializes the GameObject with the specified ID.
    * @param id The ID to assign to the GameObject.
    */
    GameObject::GameObject(size_t id) : Attributed(id)
    {
        this->Append("GameObject").SetType(Datum::DatumType::Table);
        actions = new Scope();
        Adopt(*actions, "Actions");
    }
    
    /**
    * @brief Returns the list of signatures defining the attributes of GameObject.
    * @return A vector containing the signatures of GameObject attributes.
    */
    std::vector<signature> GameObject::Signatures()
    {
        return std::vector<signature>
        {
            { "Name"s, Datum::DatumType::String, 1, offsetof(GameObject, Name)},
            { "Position"s,Datum::DatumType::Vector,1,offsetof(GameObject,Transform.Position) },
            { "Rotation"s,Datum::DatumType::Vector,1,offsetof(GameObject,Transform.Rotation) },
            { "Scale"s,Datum::DatumType::Vector,1,offsetof(GameObject,Transform.Scale) },
            { "children"s,Datum::DatumType::Table,0,0 }
        };
    }

    /**
    * @brief Adds a child GameObject to the current GameObject.
    * @param child Pointer to the child GameObject to be added.
    */
    void GameObject::addChild(GameObject* child)
    {
        if (child == nullptr)
        {
            return;
        }

        Datum* gameObjDatum = this->Find("GameObject");
        if (!gameObjDatum)
        {
            return; // GameObj Datum not found, cannot add child
        }

        // Check if the child is already in the list
        for (size_t i = 0; i < gameObjDatum->Size(); ++i)
        {
            const Scope& existingScope = gameObjDatum->GetScope(i);
            if (existingScope.As<GameObject>() == child)
            {
                return; // Child already exists, do not add again
            }
        }

        // Add the child to the "GameObj" Datum
        this->Adopt(*child, "GameObject");
    }

    /**
    * @brief Removes a child GameObject at the specified index.
    * @param index Index of the child GameObject to remove.
    */
    void GameObject::removeChild(size_t index)
    {
        if (index >= this->Find("GameObject")->Size())
        {
            return;
        }

        this->Find("GameObject")->RemoveItem(index);

    }

    /**
    * @brief Returns a vector containing signatures of all attributes of GameObject and its base class AttributedBar.
    * @return Vector of signatures of all attributes of GameObject and AttributedBar.
    */
    std::vector<signature> GameObject::AllSigs()
    {
        std::vector<signature> sig1 = AttributedBar::CombinedSigs();
        std::vector<signature> sig2 = GameObject::Signatures();

        for (auto& it : sig1)
        {
            sig2.push_back(it);
        }
        return sig2;
    }

    /**
    * @brief Returns the child GameObject at the specified index.
    * @param index Index of the child GameObject to retrieve.
    * @return Pointer to the child GameObject.
    * @throw std::runtime_error if the child GameObject is not found.
    */
    GameObject* GameObject::getChild(size_t index)
    {
        if (index >= this->Find("GameObject")->Size())
        {
            throw std::runtime_error("GameObject Child not found");
        }
        Datum* datum = this->Find("GameObject");
        const Scope& scope = datum->GetScope(index);
        const GameObject* gameObject = scope.As<GameObject>();
        return const_cast<GameObject*>(gameObject);
    }

    /**
    * @brief Clones the GameObject.
    * @return Pointer to the cloned GameObject.
    */
    GameObject* GameObject::Clone() const
    {
        return new GameObject(*this);
    }

    /**
    * @brief Updates the GameObject.
    * Calls the Update function on each child GameObject.
    * @param time Reference to the GameTime object.
    */
    void GameObject::Update(const GameTime& time)
    {
        Datum* datum = Find("GameObject");
        assert(datum != nullptr);
        for (size_t i = 0; i < datum->Size(); ++i)
        {
            const Scope& scope = datum->GetScope(i);
            const GameObject* gameObjectPtr = scope.As<GameObject>(); // Convert to const GameObject*
            assert(gameObjectPtr != nullptr); // Ensure the conversion was successful
            GameObject* nonConstGameObjectPtr = const_cast<GameObject*>(gameObjectPtr); // Convert to non-const GameObject*
            nonConstGameObjectPtr->Update(time); // Call the non-const Update function on the GameObject
        }
    }

    /**
    * @brief Returns the Datum containing the list of actions for the GameObject.
    * @return Pointer to the Datum containing the list of actions.
    */
    Datum* GameObject::Actions()
    {
        return this->Find("Actions");
    }

    /**
    * @brief Creates an Action of the specified class name and adds it to the GameObject.
    * @param className Name of the class of the Action to create.
    * @param instanceName Optional instance name for the created Action.
    * @return Pointer to the created Action.
    */
    Action* GameObject::CreateAction(const std::string& className, const std::string& instanceName)
    {
        Action* action = FactoryManager<Scope>::Create(className)->As<Action>();
        addAction(action, instanceName);
        return action;
    }

    /**
    * @brief Retrieves the Action with the specified class name from the GameObject.
    * @param classname The class name of the Action to retrieve.
    * @return Pointer to the retrieved Action.
    * @throw std::invalid_argument if the Action is not found.
    * @throw std::runtime_error if the Action Scope is null.
    */
    Action* GameObject::getAction(const std::string& classname)
    {
        Datum* datum = this->Find(classname);
        if (datum == nullptr || datum->Size() == 0)
        {
            throw std::invalid_argument("Action Not Found");
        }

        Scope* scope = &datum->GetScope(0);
        if (scope == nullptr)
        {
            throw std::runtime_error("Action Scope is null");
        }

        return scope->As<Action>();
    }

    
    /**
    * @brief Retrieves the root GameObject of the specified GameObject.
    * @param GameObj The GameObject whose root GameObject is to be retrieved.
    * @return Pointer to the root GameObject.
    */
    GameObject* GameObject::GetRoot(GameObject* GameObj)
    {
        GameObject* gameObj = this->GetParent()->As<GameObject>();
        if (gameObj != nullptr)
        {
            GetRoot(gameObj);
        }
        else
        {
            return gameObj;
        }

        return nullptr;
    }

    /**
    * @brief Adds an Action to the GameObject.
    * @param action Pointer to the Action to be added.
    * @param key Optional key to use when adding the Action.
    * @throw std::invalid_argument if the Action is nullptr or already exists in the GameObject.
    */
    void GameObject::addAction(Action* action, const std::string& key)
    {
        if (action == nullptr)
        {
            throw std::invalid_argument("Cannot add a nullptr as an Action");
        }

        size_t index = 0;
        if (actions->FindContainedScope(action, index) != nullptr || actions->Find(action->Name) != nullptr)
        {
            throw std::invalid_argument("Action already exists in this GameObject");
        }

        // Transfer ownership of the Action to this GameObject
        actions->Adopt(*action, action->Name);
        action->SetParentGameObj(this);
    }
}