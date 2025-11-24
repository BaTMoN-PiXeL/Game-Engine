#pragma once
#include "pch.h"
#include "Scope.h"
#include <vector>
#include <functional>
#include "signature.h"
#include "Foo.h"


namespace Fiea::GameEngine 
{

	class Attributed : public Scope 
	{
		RTTI_DECLARATIONS(Attributed, Scope);

	public:

		// Pure Virtual Destructor
		virtual ~Attributed() noexcept = default;

		// Copy constructor
		Attributed(const Attributed& other);

		// Move constructor
		Attributed(Attributed&& other) noexcept;

		// Copy assignment operator
		Attributed& operator=(const Attributed& other);

		// Move assignment operator
		Attributed& operator=(Attributed&& other) noexcept;

		// Mechanism to Populate the Scope with prescribed members
		void PopulatePrescribedAttributes();

		// Special attribute with the name "this"
		static const std::string THIS_KEY;

		// IsAttribute method
		bool IsAttribute(const std::string& name) const;

		// IsPrescribedAttribute method
		bool IsPrescribedAttribute(const std::string& name) const;

		// IsAuxiliaryAttribute method
		bool IsAuxiliaryAttribute(const std::string& name) const;

		// AppendAuxiliaryAttribute method
		Datum& AppendAuxiliaryAttribute(const std::string& name);

		// Find a prescribed attribute with the given name.
		const Datum& FindPrescribedAttribute(const std::string& attributeName) const;

		virtual Attributed* Clone() const = 0;

	protected:
		explicit Attributed(size_t id);

	private:
		// Prescribed attributes shared among all instances
		static std::vector<std::pair<std::string, Datum>> sPrescribedAttributes;

		// Non Static Auxiliary Attribute
		std::vector<std::pair<std::string, Datum>> sAuxiliaryAttributes;

		// For storing signatures
		std::vector<signature> sigs;

		// Scope to hold the attributes
		Scope mScope;

		size_t TypeId;
	};

}