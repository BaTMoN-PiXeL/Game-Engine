#pragma once
#include "ParseCoordinator.h"
#include "IParseHandler.h"

namespace Fiea::GameEngine
{
	class StringHandler final : public IParseHandler
	{
	public:
		class Wrapper :public ParseCoordinator::Wrapper
		{
			RTTI_DECLARATIONS(StringHandler::Wrapper, ParseCoordinator::Wrapper);

		private:
			std::vector<std::string> strings;
			std::string s;

		public:

			Wrapper() = default;
			~Wrapper() = default;

			bool Equals(const RTTI* rhs) const;
			std::string ToString() const;

		};

		StringHandler() = default;
		~StringHandler() = default;

		void Initialize() override;
		void Cleanup() override;
		bool StartHandler(ParseCoordinator::Wrapper& wrapper, const std::string& key, Json::Value& value, bool isArrayElement) override;
		bool EndHandler(Json::Value& value, ParseCoordinator::Wrapper& wrapper, const std::string& key) override;

		bool initializeCalled{ false };
		bool cleanupCalled{ false };
	};
}
