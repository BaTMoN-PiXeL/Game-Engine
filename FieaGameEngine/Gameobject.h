#pragma once
#include "Attributed.h"
#include "Factory.h"
#include <stddef.h>
#include "signature.h"
#include "TypeManagerh.h"
#include "AttributedBar.h"


using namespace std::string_literals;
namespace Fiea::GameEngine 
{
	class Action;
	class GameObject : public Attributed
	{
		RTTI_DECLARATIONS(GameObject, Attributed);

		typedef size_t GameTime;

	public:
		GameObject();
		virtual ~GameObject() override = default;
		GameObject(const GameObject& other) = default;
		GameObject(GameObject&& other) noexcept = default;
		GameObject& operator=(const GameObject& other) = default;
		GameObject& operator=(GameObject&& other) noexcept = default;

		void Update(const GameTime& time);
		void addChild(GameObject* child);
		void removeChild(size_t idx);
		GameObject* getChild(size_t idx);

		static std::vector<signature> Signatures();
		static std::vector<signature> AllSigs();
		GameObject* GetRoot(GameObject* GameObj);

		Datum* Actions();
		void addAction(Action* action, const std::string& key = "");
		Action* CreateAction(const std::string& className, const std::string& instanceName = "");
		Action* getAction(const std::string& classname);

		[[nodiscard]] GameObject* Clone() const override;

		struct Transformation
		{
			glm::vec4 Position;
			glm::vec4 Rotation;
			glm::vec4 Scale;
		};

		Transformation Transform;

		std::string Name = "GameObjectParent";

		bool updateCall = false;

	protected:
		GameObject(size_t id);

	private:
		Scope* scope;
		Scope* actions;

	};
}