#pragma once
#include "ParseCoordinator.h"
#include "IParseHandler.h"
#include "scope.h"
#include <json/json.h>
#include <glm/glm.hpp>

namespace Fiea::GameEngine
{
	class AttributedHandler : public IParseHandler
	{
	public:
		class Wrapper : public ParseCoordinator::Wrapper
		{
			RTTI_DECLARATIONS(AttributedHandler::Wrapper, ParseCoordinator::Wrapper);

		private:
			Scope* rootScope = nullptr;
			Scope* crtScope = nullptr;

		public:
			Wrapper();
			~Wrapper();

			Scope* GetRoot() const { return rootScope; }
			Scope* GetCurrentScope() const { return crtScope; }
			Scope* SetCurrentScope(Scope* scope);
			Scope* resetParent(Scope* scope);
			void setRoot(Scope* scope);

			bool Equals(const RTTI* rhs) const;
		};

		void Initialize() override;
		void Cleanup() override;
		bool StartHandler(ParseCoordinator::Wrapper& wrapper, const std::string& key, Json::Value& value, bool isArrayElement) override;
		bool EndHandler(Json::Value& value, ParseCoordinator::Wrapper& wrapper, const std::string& key) override;

		bool initializeCalled{ false };
		bool cleanupCalled{ false };

	};
}