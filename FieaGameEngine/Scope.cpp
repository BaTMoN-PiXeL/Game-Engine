#include "pch.h"
#include "Scope.h"
#include <functional>

using namespace Fiea::GameEngine;

RTTI_DEFINITIONS(Scope);

/**
* @brief Constructor with an optional initial capacity.
* @param initialCapacity Initial capacity of the Scope.
*/
Scope::Scope(std::size_t initialCapacity) : mDataVector(initialCapacity), mDataMap(), mParent(nullptr) {}

/**
 * @brief Destructor.
 */
Scope::~Scope()
{
    Clear();
}

/**
* @brief Copy constructor.
* @param other The other Scope object to copy.
*/
Scope::Scope(const Scope& other) : mDataVector(), mDataMap(), mParent(nullptr)
{
    CopyDataFrom(other);
}

/**
* @brief Assignment operator.
* @param other The other Scope object to assign.
* @return Reference to the current Scope object.
*/
Scope& Scope::operator=(const Scope& other)
{
    if (this != &other)
    {
        CopyDataFrom(other);
    }
    return *this;
}

/**
 * @brief Move constructor.
 * @param other The other Scope object to move.
 */
Scope::Scope(Scope&& other) noexcept : mDataVector(std::move(other.mDataVector)), mDataMap(std::move(other.mDataMap)), mParent(other.mParent)
{
    // Reset the moved Scope object
    other.Clear();
    other.mParent = nullptr;
}

/**
 * @brief Move assignment operator.
 * @param other The other Scope object to move.
 * @return Reference to the current Scope object.
 */
Scope& Scope::operator=(Scope&& other) noexcept
{
    if (this != &other)
    {
        // Clear the current data
        Clear();

        // Move data from the other Scope
        mDataVector = std::move(other.mDataVector);
        mDataMap = std::move(other.mDataMap);
        mParent = other.mParent;

        // Reset the moved Scope object
        other.Clear();
        other.mParent = nullptr;
    }
    return *this;
}

/**
* @brief Finds the Datum associated with the given name in this Scope.
* @param name The name of the Datum to find.
* @return Pointer to the found Datum, or nullptr if not found.
*/
Datum* Scope::Find(const std::string& name)
{
    auto it = mDataMap.find(name);
    return (it != mDataMap.end()) ? it->second.get() : nullptr;
}

/**
* @brief Searches for the Datum in this Scope or its ancestors. If not found in current Scope,
* recursively searches in the parent scope until datum is found or until no more parents.
* @param name The name of the Datum to search for.
* @param foundScope Optional output parameter to store the found Scope.
* @return Pointer to the found Datum, or nullptr if not found.
*/
Datum* Scope::Search(const std::string& name, Scope** foundScope)
{
    Datum* foundDatum = Find(name);

    if (!foundDatum && mParent)
    {
        if (foundScope)
        {
            *foundScope = this;
        }
        return mParent->Search(name, foundScope);
    }

    if (foundScope)
    {
        *foundScope = this;
    }
    return foundDatum;
}

/**
* @brief Appends a Datum with the given name.
* @param name The name of the Datum to append.
* @return Reference to the appended Datum.
*/
Datum& Scope::Append(const std::string& name)
{
    if (mDataMap.find(name) == mDataMap.end())
    {
        mDataVector.emplace_back(std::make_pair(name, std::make_shared<Datum>()));
        mDataMap[name] = mDataVector.back().second;
    }
    return *mDataMap[name];
}

/**
* @brief Appends a Scope with the given name.
* @param name The name of the Scope to append.
* @return Reference to the appended Scope.
*/
const Scope& Scope::AppendScope(const std::string& name)
{
    Datum& datum = Append(name);

    if (datum.GetType() != Datum::DatumType::Table)
    {
        datum.SetType(Datum::DatumType::Table);
        std::shared_ptr<Scope> newScope = std::make_shared<Scope>();  // Creating a new Scope using shared_ptr
        datum.AddItem(newScope.get());
        newScope->mParent = this;
        return *newScope;
    }

    return datum.GetScope(0);  // GetScope returns a reference
}

/**
 * @brief Takes a reference to a Scope and a string, removes it from its prior parent, and adopts it.
 * @param child The Scope to adopt.
 * @param name The name to assign to the adopted child in this Scope.
 * @throw std::invalid_argument If trying to adopt itself.
 */
void Scope::Adopt(Scope& child, const std::string& name)
{
    if (&child == this)
    {
        throw std::invalid_argument("Cannot adopt itself.");
    }

    Scope* childParent = child.GetParent();
    if (childParent)
    {
        childParent->OrphanChildren(child);  // Pass the child scope as the target
    }

    // Assign the parent to the child
    child.mParent = this;

    // Append the child as a scope to mDataMap
    const Scope& newScope = AppendScope(name);

    // Add the name and child to mDataVector
    mDataVector.push_back(std::make_pair(name, mDataMap[name]));
}

/**
 * @brief Checks if the current scope is an ancestor of the given scope.
 * @param potentialDescendant The potential descendant to check against.
 * @return True if the current scope is an ancestor of the given scope, false otherwise.
 */
bool Scope::IsAncestorOf(const Scope& potentialDescendant) const
{
    const Scope* currentScope = &potentialDescendant;

    while (currentScope)
    {
        if (currentScope->GetParent() == this)
        {
            return true; // Found the ancestor
        }

        currentScope = currentScope->GetParent();
    }

    return false; // Not an ancestor
}

/**
 * @brief Checks if the current scope is a descendant of the given scope.
 * @param potentialAncestor The potential ancestor to check against.
 * @return True if the current scope is a descendant of the given scope, false otherwise.
 */
bool Scope::IsDescendantOf(const Scope& potentialAncestor) const
{
    const Scope* currentScope = this;

    while (currentScope)
    {
        if (currentScope->GetParent() == &potentialAncestor)
        {
            return true; // Found the descendant
        }

        currentScope = currentScope->GetParent();
    }

    return false; // Not a descendant
}

/**
 * @brief Returns the address of the Scope containing this one.
 * @return Pointer to the parent Scope.
 */
Scope* Scope::GetParent() const
{
    return mParent;
}

/**
 * @brief Provides access to a Datum associated with the given name.
 * @param name The name of the Datum.
 * @return Reference to the Datum.
 */
Datum& Scope::operator[](const std::string& name)
{
    Datum* foundDatum = Find(name);
    if (foundDatum == nullptr)
    {
        // If Datum is not found, create a new one with the given name
        return Append(name);
    }

    return *foundDatum;
}

/**
 * @brief Provides access to a Datum at the specified index.
 * @param index The index of the Datum.
 * @return Reference to the Datum.
 * @throw std::out_of_range If the index is out of bounds.
 */
Datum& Scope::operator[](std::size_t index)
{
    if (index < mDataVector.size())
    {
        // Dereference the shared_ptr to get a reference to Datum
        return *(mDataVector[index].second);
    }

    throw std::out_of_range("Index out of bounds.");
}

/**
 * @brief Provides access to a const Datum at the specified index.
 * @param index The index of the Datum.
 * @return Const reference to the Datum.
 * @throw std::out_of_range If the index is out of bounds.
 */
const Datum& Scope::operator[](std::size_t index) const
{
    if (index < mDataVector.size())
    {
        // Dereference the shared_ptr to get a const reference to Datum
        return *(mDataVector[index].second);
    }

    throw std::out_of_range("Index out of bounds.");
}

/**
 * @brief Compares the contents of two Scope objects for equality(nested scopes as well).
 * @param other The other Scope object to compare against.
 * @return True if the two Scope objects are equal, false otherwise.
 */
bool Scope::operator==(const Scope& other) const
{
    // Check if sizes are equal
    if (mDataVector.size() != other.mDataVector.size())
    {
        return false;
    }

    // Compare each entry in mDataVector
    for (std::size_t i = 0; i < mDataVector.size(); ++i)
    {
        if (mDataVector[i].first != other.mDataVector[i].first)
        {
            return false;
        }

        // Check if the current entry is a nested scope
        if (mDataVector[i].second->GetType() == Datum::DatumType::Table)
        {
            // Recursively compare nested scopes
            const Scope* thisNestedScope = &mDataVector[i].second->GetScope(0);
            const Scope* otherNestedScope = &other.mDataVector[i].second->GetScope(0);
            if (!(*thisNestedScope == *otherNestedScope))
            {
                return false;
            }
        }
        else
        {
            // Compare values directly for non-nested scopes
            if (!(*(mDataVector[i].second) == *(other.mDataVector[i].second)))
            {
                return false;
            }
        }
    }

    return true;
}

/**
 * @brief Compares the contents of two Scope objects for inequality.
 * @param other The other Scope object to compare against.
 * @return True if the two Scope objects are not equal, false otherwise.
 */
bool Scope::operator!=(const Scope& other) const
{
    return !(*this == other);
}


/**
 * @brief Find the Datum containing the given nested Scope within the current Scope.
 * @param scope A pointer to the nested Scope to search for.
 * @param index [out] Upon successful finding of the nested Scope, this parameter is updated with the index of the nested Scope within its containing Datum.
 * @return A pointer to the Datum containing the nested Scope if found, nullptr otherwise.
 */
Datum* Scope::FindContainedScope(Scope* scope, std::size_t& index)
{
    for (auto& entry : mDataMap)
    {
        Datum* childDatum = entry.second.get();
        if (childDatum->GetType() == Datum::DatumType::Table)
        {
            for (std::size_t i = 0; i < childDatum->Size(); ++i)
            {
                if (&childDatum->GetScope(i) == scope)
                {
                    index = i;
                    return childDatum;
                }
            }
        }
    }
    return nullptr;
}

/**
 * @brief Clears all memory allocated by this Scope object.
 */
void Scope::Clear()
{
    mDataMap.clear();
    mDataVector.clear();
}

/**
 * @brief Orphan the children Scopes from the current Scope.
 * @param target The target Scope to orphan children from.
 */
void Scope::OrphanChildren(const Scope& target) const
{
    std::vector<const Scope*> childArray;

    // Helper function for recursively collecting orphaned child Scopes
    std::function<void(const Scope&)> collectOrphanedChildren = [&](const Scope& currentScope) {
        for (const auto& entry : currentScope.mDataMap)
        {
            const Datum* childDatum = entry.second->AsDatum();
            if (childDatum && childDatum->GetType() == Datum::DatumType::Table)
            {
                const Scope& childScope = childDatum->GetScope(0);
                if (&childScope != &target)
                {
                    childArray.push_back(&childScope);
                    collectOrphanedChildren(childScope); // Recursively collect orphaned children
                }
            }
        }
        };

    // Collect orphaned children recursively starting from the target Scope
    collectOrphanedChildren(target);

    // Clear mDataMap and add orphaned children back to mDataMap
    for (auto& entry : mDataMap)
    {
        Datum* childDatum = entry.second.get();
        childDatum->Clear(); // Clear the existing data

        for (const Scope* child : childArray)
        {
            // Add orphaned children to the Datum
            childDatum->AddItem(const_cast<Scope*>(child));
        }
    }

    // Clear mDataMap
    mDataMap.clear();
}

/**
 * @brief Helper method to recursively copy data from another Scope.
 * @param other The Scope from which to copy data.
 */
void Scope::CopyDataFrom(const Scope& other)
{
    mDataVector.reserve(other.mDataVector.size());
    for (const auto& entry : other.mDataVector)
    {
        Datum& targetDatum = Append(entry.first);

        // Deep copy nested scope if present
        if (entry.second->GetType() == Datum::DatumType::Table)
        {
            const Scope& otherNestedScope = entry.second->GetScope(0);
            Scope* newNestedScope = new Scope();
            targetDatum.PushBack(newNestedScope); // Add new Scope to targetDatum
            Scope& targetNestedScope = *newNestedScope; // Obtain reference to the newly added Scope
            targetNestedScope.CopyDataFrom(otherNestedScope); // Recursively copy nested scope
        }
        else
        {
            // Manually set the value of the targetDatum
            targetDatum = entry.second;
        }
    }
}

/**
 * @brief Helper method to recursively clear data.
 * @param current The current Scope to clear data from.
 */
void Scope::RecursiveClear(Scope& current)
{
    for (auto& entry : current.mDataVector)
    {
        if (entry.second)
        {
            entry.second->Clear();
        }
    }
    current.mDataMap.clear();
}

/**
 * @brief Get a vector of attribute pairs containing name-Datum pairs.
 * @return Vector of attribute pairs.
 */
const std::vector<std::pair<std::string, std::shared_ptr<Datum>>>& Scope::GetAttributes() const
{
    return mDataVector;
}

