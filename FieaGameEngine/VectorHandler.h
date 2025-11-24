#pragma once
#include "ParseCoordinator.h"
#include "IParseHandler.h"
#include <glm/glm.hpp>

namespace Fiea::GameEngine
{
	class VectorHandler final : public IParseHandler
	{
	public:
		class Wrapper :public ParseCoordinator::Wrapper
		{
			RTTI_DECLARATIONS(VectorHandler::Wrapper, ParseCoordinator::Wrapper);

		private:
			std::vector<glm::vec4> vectors;
			glm::vec4 v;

		public:
			
			Wrapper() = default;
			~Wrapper() = default;

			bool Equals(const RTTI* rhs) const;
			std::string ToString() const;

		};

		VectorHandler() = default;
		~VectorHandler() = default;

		void Initialize() override;
		void Cleanup() override;
		bool StartHandler(ParseCoordinator::Wrapper& wrapper, const std::string& key, Json::Value& value, bool isArrayElement) override;
		bool EndHandler(Json::Value& value, ParseCoordinator::Wrapper& wrapper, const std::string& key) override;

		bool initializeCalled{ false };
		bool cleanupCalled{ false };

	private:
		bool isVector(Json::Value& jsonValue);
	};
}