#pragma once
#include "ParseCoordinator.h"
#include "IParseHandler.h"
#include <glm/glm.hpp>

namespace Fiea::GameEngine
{
	class MatrixHandler final : public IParseHandler
	{
	public:
		class Wrapper :public ParseCoordinator::Wrapper
		{
			RTTI_DECLARATIONS(MatrixHandler::Wrapper, ParseCoordinator::Wrapper);

		private:
			std::vector<glm::mat4> matrices;
			glm::mat4 m;

		public:

			Wrapper() = default;
			~Wrapper() = default;

			bool Equals(const RTTI* rhs) const;
			std::string ToString() const;

		};

		MatrixHandler() = default;
		~MatrixHandler() = default;

		void Initialize() override;
		void Cleanup() override;
		bool StartHandler(ParseCoordinator::Wrapper& wrapper, const std::string& key, Json::Value& value, bool isArrayElement) override;
		bool EndHandler(Json::Value& value, ParseCoordinator::Wrapper& wrapper, const std::string& key) override;

		bool initializeCalled{ false };
		bool cleanupCalled{ false };

	private:
		bool isMat4(Json::Value& jsonValue);
		glm::mat4 JsonToMat4(const Json::Value& jsonValue);
	};
}
