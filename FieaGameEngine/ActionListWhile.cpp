#include "pch.h"
#include "ActionListWhile.h"

using namespace std::string_literals;
namespace Fiea::GameEngine
{
	RTTI_DEFINITIONS(ActionListWhile);

	/**
	* @brief Default constructor for the ActionListWhile class.
	*/
	ActionListWhile::ActionListWhile() : ActionList(ActionListWhile::TypeIdClass())
	{
	}

	/**
	* @brief Sets the preamble action for the ActionListWhile.
	* @param action Pointer to the Action to set as the preamble.
	*/
	void ActionListWhile::SetPreamble(Action* action)
	{
		if (action == nullptr)
			throw std::invalid_argument("Cannot set a nullptr as the preamble action");

		preamble = action;
		Adopt(*preamble, "PreambleObj"s);
	}

	/**
	* @brief Returns the signatures associated with the ActionListWhile class.
	* @return A vector containing the signatures.
	*/
	std::vector<signature> ActionListWhile::Signatures()
	{
		return std::vector<signature>
		{
			{ "this"s, Datum::DatumType::Pointer, 1, 0 },
			{ "IntCondition"s, Datum::DatumType::Integer, 1, offsetof(ActionListWhile, condition) },
			{ "PreamblePrescribed"s, Datum::DatumType::Table, 0, 0 },
			{ "IncrementPrescribed"s, Datum::DatumType::Table, 0, 0 }
		};
	}

	/**
	* @brief Updates the ActionListWhile with the provided GameTime.
	* @param time The GameTime to use for updating the ActionListWhile.
	*/
	void ActionListWhile::Update(const GameTime& time)
	{
		if (!isConditionSet)
			return;

		if (preamble != nullptr)
			preamble->Update(time);

		while (condition > 0)
		{
			for (size_t i = 0; i < actions->Size(); ++i)
			{
				Datum* datum = actions->Find("Action");
				if (datum != nullptr)
				{
					Scope* scope = &(datum->GetScope(0));
					if (scope != nullptr)
					{
						Action* action = scope->As<Action>();
						if (action != nullptr)
						{
							action->Update(time);
						}
					}
				}
			}

			if (increment != nullptr)
				increment->Update(time);

			--condition;
		}
	}

	/**
	* @brief Sets the condition for the ActionListWhile.
	* @param num The integer value to set as the condition.
	*/
	void ActionListWhile::SetCondition(int num)
	{
		condition = num;
		isConditionSet = true;
	}

	/**
	* @brief Sets the increment action for the ActionListWhile.
	* @param action Pointer to the Action to set as the increment.
	*/
	void ActionListWhile::SetIncrement(Action* action)
	{
		if (action == nullptr)
			throw std::invalid_argument("This is a null ptr cannot set as action");

		increment = action;
		Adopt(*increment, "Increment"s);
	}

	/**
	* @brief Creates a copy of the ActionListWhile object.
	* @return A pointer to the newly created copy.
	*/
	ActionListWhile* ActionListWhile::Clone() const
	{
		return new ActionListWhile(*this);
	}
}
	
