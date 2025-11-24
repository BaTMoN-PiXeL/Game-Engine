#pragma once
#include "Attributed.h"
#include "Factory.h"
#include "signature.h"

namespace Fiea::GameEngine
{
	typedef size_t GameTime;
	class GameObject;

	class Action : public Attributed
	{
		RTTI_DECLARATIONS(Action, Attributed);

		
	public:

		// Default constructor.
		Action();

		// Copy constructor.
		Action(const Action& other) = default;

		// Move constructor.
		Action(Action&& other) = default;

		// Move assignment operator.
		Action& operator=(Action&& other) = default;

		// Copy assignment operator.
		Action& operator=(const Action& other) = default;

		// Virtual destructor.
		virtual ~Action() = default;

		// Returns the signatures of attributes expected in the Action class.
		static std::vector<signature> Signatures();

		// Name of the Action.
		std::string Name = "Actions";

		// Pure virtual function to update the Action.
		virtual void Update(const GameTime&) = 0;

		// Sets the parent GameObject of the Action.
		void SetParentGameObj(GameObject* parent);


	protected:
		// Protected constructor used for internal purposes.
		Action(size_t id);

		// Pointer to the parent GameObject.
		GameObject* GameObjectParent = nullptr;

	};
}
