#include "pch.h"
#include "AttributedBar.h"
#include "TypeManagerh.h"

using namespace std::string_literals;
namespace Fiea::GameEngine
{
	RTTI_DEFINITIONS(AttributedBar);

	/**
	* @brief Default constructor for the AttributedBar class.
	*/
	AttributedBar::AttributedBar() : AttributedFoo(AttributedBar::TypeIdClass())
	{

	}

	/**
	* @brief Creates a copy of the AttributedBar object.
	* @return A pointer to the newly created copy.
	*/
	AttributedBar* AttributedBar::Clone() const 
	{
		return new AttributedBar(*this);
	}

	/**
	* @brief Returns the signatures associated with the AttributedBar class.
	* @return A vector containing the signatures.
	*/
	std::vector<signature> AttributedBar::Signatures() 
	{	
		return std::vector<signature> 
		{
			{ "Strength"s, Datum::DatumType::Float, 1, offsetof(AttributedBar, Strength) },
			{ "Luck"s, Datum::DatumType::Float, 1, offsetof(AttributedBar, Luck) },
			{ "Dexterity"s, Datum::DatumType::Float, 1, offsetof(AttributedBar, Dexterity) },
			{ "Intelligence"s, Datum::DatumType::Float, 1, offsetof(AttributedBar, Intelligence) },
			{ "Vitality"s, Datum::DatumType::Float, 1, offsetof(AttributedBar, Vitality) },
		};
	}

	/**
	* @brief Combines the signatures of AttributedFoo and AttributedBar.
	* @return A vector containing the combined signatures.
	*/
	std::vector<signature> AttributedBar::CombinedSigs() 
	{
		std::vector<signature> sig1 = AttributedFoo::Signatures();
		std::vector<signature> sig2 = AttributedBar::Signatures();

		for (auto& it : sig1)
		{
			sig2.push_back(it);
		}
		return sig2;
	}
}