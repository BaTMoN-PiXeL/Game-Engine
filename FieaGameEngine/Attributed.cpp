#include "pch.h"
#include "Attributed.h"
#include "TypeManagerh.h"

namespace Fiea::GameEngine 
{
	RTTI_DEFINITIONS(Attributed);

	const std::string Attributed::THIS_KEY = "this";

	std::vector<std::pair<std::string, Datum>> Attributed::sPrescribedAttributes;

	/**
	 * @brief Constructor.
	 */
	Attributed::Attributed(size_t id)
	{
		sigs = TypeManager::instance->GetSignature(id);
		PopulatePrescribedAttributes();

		Datum& thisAttribute = AppendAuxiliaryAttribute(THIS_KEY);
		const RTTI* newP = this;
		thisAttribute.SetStorage(&newP, size_t(1));
	}

	/**
	* @brief Copy constructor.
	* @param other The other Attributed object to copy.
	*/
	Attributed::Attributed(const Attributed& other) : Scope(other)
	{
		sigs = other.sigs;
		sAuxiliaryAttributes = other.sAuxiliaryAttributes;
		PopulatePrescribedAttributes();
	}

	/**
	 * @brief Move constructor.
	 * @param other The other Attributed object to move.
	 */
	Attributed::Attributed(Attributed&& other) noexcept
	{
		// Move prescribed attributes
		sigs = std::move(other.sigs);

		// Move auxiliary attributes
		sAuxiliaryAttributes = std::move(other.sAuxiliaryAttributes);
	}

	/**
	 * @brief Copy assignment operator.
	 * @param other The other Attributed object to copy.
	 * @return Reference to the current Attributed object.
	 */
	Attributed& Attributed::operator=(const Attributed& other)
	{
		if (this != &other)
		{
			// Assign base class members
			Scope::operator=(other);

			// Copy the prescribed attributes
			sigs = other.sigs;

			// Copy the auxiliary attributes
			sAuxiliaryAttributes = other.sAuxiliaryAttributes;
		}
		return *this;
	}

	/**
	* @brief Move assignment operator.
	* @param other The other Attributed object to move.
	* @return Reference to the current Attributed object.
	*/
	Attributed& Attributed::operator=(Attributed&& other) noexcept
	{
		if (this != &other)
		{
			// Move the base Scope part
			Scope::operator=(std::move(other));

			// Move the prescribed attributes
			sigs = std::move(other.sigs);
		}
		return *this;
	}

	/**
	* @brief Populates the prescribed attributes of the Attributed object.
	*/
	void Attributed::PopulatePrescribedAttributes()
	{
		std::vector<signature> Prescribedlist = sigs;
		const RTTI* me = this;
		char* c = (char*)this;
		Append("self").SetStorage(&me, 1);
		for (auto &sig : Prescribedlist) 
		{
			char* ptr = reinterpret_cast<char*>(this);
			ptr += sig.Offset;

			switch (sig._type) {
			case Datum::DatumType::Integer:
				Append(sig.name).SetStorage(reinterpret_cast<int*>(ptr), sig.size);
				break;
			case Datum::DatumType::Float:
				Append(sig.name).SetStorage(reinterpret_cast<float*>(ptr), sig.size);
				break;
			case Datum::DatumType::Vector:
				Append(sig.name).SetStorage(reinterpret_cast<glm::vec4*>(ptr), sig.size);
				break;
			case Datum::DatumType::Matrix:
				Append(sig.name).SetStorage(reinterpret_cast<glm::mat4*>(ptr), sig.size);
				break;
			case Datum::DatumType::String:
				Append(sig.name).SetStorage(reinterpret_cast<std::string*>(ptr), sig.size);
				break;
			default:
				break;
			}
		}
	}

	/**
	* @brief Checks if an attribute with the given name exists.
	* @param name The name of the attribute to check.
	* @return True if the attribute exists, false otherwise.
	*/
	bool Attributed::IsAttribute(const std::string& name) const
	{
		return IsPrescribedAttribute(name) || IsAuxiliaryAttribute(name);
	}

	/**
	 * @brief Checks if a prescribed attribute with the given name exists.
	 * @param name The name of the attribute to check.
	 * @return True if the prescribed attribute exists, false otherwise.
	 */
	bool Attributed::IsPrescribedAttribute(const std::string& name) const
	{
		for (const auto& attribute : sigs)
		{
			if (attribute.name == name)
			{
				return true;
			}
		}
		return false;
	}

	/**
	* @brief Checks if an auxiliary attribute with the given name exists.
	* @param name The name of the attribute to check.
	* @return True if the auxiliary attribute exists, false otherwise.
	*/
	bool Attributed::IsAuxiliaryAttribute(const std::string& name) const
	{
		for (const auto& attribute : sAuxiliaryAttributes)
		{
			if (attribute.first == name)
			{
				return true;
			}
		}
		return false;
	}
	
	/**
	* @brief Appends an auxiliary attribute with the given name.
	* @param name The name of the attribute to append.
	* @return Reference to the appended Datum object.
	*/
	Datum& Attributed::AppendAuxiliaryAttribute(const std::string& name)
	{
		if (IsPrescribedAttribute(name))
		{
			throw std::invalid_argument("Cannot append a prescribed attribute as auxiliary.");
		}

		Datum& attribute = Append(name);
		sAuxiliaryAttributes.push_back({ name,attribute });
		return attribute;
	}

	/**
	* @brief Find a prescribed attribute with the given name.
	* @param name The name of the prescribed attribute to find.
	* @return Reference to the found Datum object if the prescribed attribute exists.
	* @throws std::out_of_range if the prescribed attribute does not exist.
	*/
	const Datum& Attributed::FindPrescribedAttribute(const std::string& attributeName) const
	{
		for (const auto& prescribedAttribute : sPrescribedAttributes)
		{
			if (prescribedAttribute.first == attributeName)
			{
				return prescribedAttribute.second;
			}
		}
		throw std::runtime_error("Prescribed attribute not found: " + attributeName);
	}
}
