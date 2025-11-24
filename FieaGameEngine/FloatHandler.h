#pragma once
#include "ParseCoordinator.h"
#include "IParseHandler.h"

namespace Fiea::GameEngine
{
	class FloatHandler final : public IParseHandler
	{
	public:
		class Wrapper :public ParseCoordinator::Wrapper
		{
			RTTI_DECLARATIONS(FloatHandler::Wrapper, ParseCoordinator::Wrapper);

		private:
			std::vector<float> floats;
			float f;

		public:

			Wrapper() = default;
			~Wrapper() = default;


		};

		FloatHandler() = default;
		~FloatHandler() = default;

		void Initialize() override;
		void Cleanup() override;
		bool StartHandler(ParseCoordinator::Wrapper& wrapper, const std::string& key, Json::Value& value, bool isArrayElement) override;
		bool EndHandler(Json::Value& value, ParseCoordinator::Wrapper& wrapper, const std::string& key) override;

		bool initializeCalled{ false };
		bool cleanupCalled{ false };
	};
}