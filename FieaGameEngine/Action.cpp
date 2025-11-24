#include "pch.h"
#include "Action.h"

using namespace std::string_literals;
namespace Fiea::GameEngine
{
	RTTI_DEFINITIONS(Action);

	/**
	 * @brief Default constructor for the Action class.
	 */
	Action::Action() : Attributed(TypeIdClass())
	{

	}

	/**
	 * @brief Parameterized constructor for the Action class.
	 * @param id The runtime type identification of the action.
	 */
	Action::Action(size_t id) : Attributed(id)
	{

	}

	/**
	 * @brief Returns the signatures associated with the Action class.
	 * @return A vector containing the signatures.
	 */
	std::vector<signature> Action::Signatures()
	{
		return std::vector<signature>
		{
			{ "this"s, Datum::DatumType::Pointer, 1, 0 },
			{ "Actions"s, Datum::DatumType::String, 1, offsetof(Action, Name) }
		};
	}

	/**
	 * @brief Sets the parent game object for the action.
	 * @param parent The parent game object to set.
	 */
	void Action::SetParentGameObj(GameObject* parent)
	{
		GameObjectParent = parent;
	}
}