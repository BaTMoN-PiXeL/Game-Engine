#include "pch.h"
#include "ActionIncrement.h"

using namespace std::string_literals;
namespace Fiea::GameEngine
{
	RTTI_DEFINITIONS(ActionIncrement);

    /**
    * @brief Default constructor for the ActionIncrement class.
    */
	ActionIncrement::ActionIncrement() : Action(ActionIncrement::TypeIdClass()) {}

    /**
    * @brief Returns the signatures associated with the ActionIncrement class.
    * @return A vector containing the signatures.
    */
	std::vector<signature> ActionIncrement::Signatures()
	{
		return std::vector<signature>
		{
			{ "this"s, Datum::DatumType::Pointer, 1, 0 },
			{ "ActionIncrement"s, Datum::DatumType::String, 1, offsetof(ActionIncrement, key) },
			{ "Integer"s, Datum::DatumType::Float, 1, offsetof(ActionIncrement, i) },
			{ "Float"s, Datum::DatumType::Float, 1, offsetof(ActionIncrement, f) }
		};
	}

    /**
     * @brief Updates the action by incrementing the value stored at a specific key in the parent GameObject.
     * @param time The current game time.
    */
    void ActionIncrement::Update(const GameTime&)
    {
        if (GameObjectParent == nullptr)
            GameObjectParent = GameObjectParent->GetRoot(GameObjectParent);
        if (GameObjectParent != nullptr)
        {
            Datum* root = GameObjectParent->Find(key);
            if (root != nullptr)
            {
                if (root->GetType() == Datum::DatumType::Integer)
                {
                    int a = root->GetInt(0); 
                    a += i; 
                }
                else if (root->GetType() == Datum::DatumType::Float)
                {
                    float fValue = root->GetFloat(0); 
                    fValue += f; 
                }
            }
        }
    }

    /**
    * @brief Creates a copy of the ActionIncrement object.
    * @return A pointer to the newly created copy.
    */
	ActionIncrement* ActionIncrement::Clone() const
	{
		return new ActionIncrement(*this);
	}
}