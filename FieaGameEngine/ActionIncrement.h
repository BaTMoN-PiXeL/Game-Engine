#pragma once
#include "Action.h"
#include "GameObject.h"

namespace Fiea::GameEngine
{
	class ActionIncrement : public Action
	{
		RTTI_DECLARATIONS(ActionIncrement, Action);

		std::string ActionTarget;
		int AmountToIncrement;
	public:
		// Default constructor
		ActionIncrement();

		// Copy constructor
		ActionIncrement(const ActionIncrement& other) = default;

		// Move constructor
		ActionIncrement(ActionIncrement&& other) noexcept = default;

		// Copy assignment operator
		ActionIncrement& operator=(const ActionIncrement& rhs) = default;

		// Move assignment operator
		ActionIncrement& operator=(ActionIncrement&& rhs) noexcept = default;

		// Destructor
		virtual ~ActionIncrement() override = default;

		// Update function to be called every frame
		virtual void Update(const GameTime&) override;

		// Get the prescribed attributes of the ActionIncrement class
		static std::vector<signature> Signatures();

		// Clone function override
		[[nodiscard]] ActionIncrement* Clone() const override;


		std::string key = "ActionIncrement";
		int i;
		float f;
	};
}
