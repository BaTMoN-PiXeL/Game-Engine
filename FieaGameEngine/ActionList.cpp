#include "pch.h"
#include "ActionList.h"
#include "FactoryManager.h"

using namespace std::string_literals;
namespace Fiea::GameEngine
{
	RTTI_DEFINITIONS(ActionList);

	/**
	 * @brief Default constructor for the ActionList class.
	*/
	ActionList::ActionList() : Action(ActionList::TypeIdClass())
	{

		actions = new Scope();
		Adopt(*actions, "Actions");
	}

	/**
	* @brief Constructor with an ID parameter for the ActionList class.
	* @param id The ID to assign to the ActionList.
	*/
	ActionList::ActionList(size_t id) : Action(id)
	{
		actions = new Scope();
		Adopt(*actions, "Actions");
	}

	/**
	* @brief Creates a new Action object based on the provided class name and adds it to the ActionList.
	* @param className The class name of the Action to create.
	* @return A pointer to the created Action.
	*/
	Action* ActionList::CreateAction(const std::string& className)
	{
		Action* action = FactoryManager<Scope>::Create(className)->As<Action>();
		actions->Adopt(*action, className);
		return action;
	}

	/**
	* @brief Adds an existing Action to the ActionList with the provided key.
	* @param action Pointer to the Action to add.
	* @param key The key to associate with the Action.
	*/
	void ActionList::addAction(Action* action, const std::string& key)
	{
		if (action == nullptr)
		{
			throw std::invalid_argument("INVALID");
		}

		size_t index = 0;
		if (actions->FindContainedScope(action, index) != nullptr || actions->Find(action->Name) != nullptr)
		{
			throw std::invalid_argument("Action already exists");
		}

		// Transfer ownership of the Action to this ActionList
		actions->Adopt(*action, action->Name);
	}

	/**
	* @brief Removes the Action associated with the provided key from the ActionList.
	* @param key The key of the Action to remove.
	*/
	void ActionList::removeAction(const std::string& key)
	{
		Datum* datum = actions->Find(key);
		if (datum == nullptr || datum->Size() == 0 || (*datum)[0].As<Action>() == nullptr)
		{
			throw std::invalid_argument("Action Does Not Exist");
		}

		datum->RemoveItem(0);
	}

	/**
	* @brief Retrieves the Action associated with the provided class name.
	* @param classname The class name of the Action to retrieve.
	* @return A pointer to the retrieved Action.
	*/
	Action* ActionList::getAction(const std::string& classname)
	{
		Datum* datum = actions->Find(classname);
		if (datum == nullptr || datum->Size() == 0)
		{
			throw std::invalid_argument("Action not Present");
		}

		return datum->GetScope(0).As<Action>();
	}

	/**
	* @brief Returns the signatures associated with the ActionList class.
	* @return A vector containing the signatures.
	*/
	std::vector<signature> ActionList::Signatures()
	{
		return std::vector<signature>
		{
			{ "this"s, Datum::DatumType::Pointer, 1, 0 },
			{ "Actions"s, Datum::DatumType::Table, 0, 0 }
		};
	}

	/**
	* @brief Updates all Actions within the ActionList with the provided GameTime.
	* @param time The GameTime to use for updating the Actions.
	*/
	void ActionList::Update(const GameTime& time)
	{
		if (actions == nullptr)
		{
			return; // Check if actions is nullptr before iterating over it
		}

		for (size_t i = 0; i < actions->Size(); ++i)
		{
			Datum& currentDatum = (*actions)[i]; // Get the Datum at index i

			for (size_t j = 0; j < currentDatum.Size(); ++j)
			{
				Scope* scope = &currentDatum.GetScope(j); // Get the Scope at index j within the currentDatum

				if (scope != nullptr)
				{
					Action* currentAction = scope->As<Action>(); // Convert the Scope to Action

					if (currentAction != nullptr)
					{
						currentAction->Update(time); // Call Update on the Action
					}
				}
			}
		}
	}

	/**
	* @brief Creates a copy of the ActionList object.
	* @return A pointer to the newly created copy.
	*/
	ActionList* ActionList::Clone() const
	{
		return new ActionList(*this);
	}
}