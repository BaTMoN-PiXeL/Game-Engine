#pragma once
#include "pch.h"
#include "RTTI.h"
#include <vector>
#include <memory>
#include <unordered_map>
#include "Datum.h"


namespace Fiea::GameEngine 
{

    class Scope : public RTTI 
    {
        RTTI_DECLARATIONS(Scope, RTTI);

    public:
        // Constructor with an optional initial capacity
        explicit Scope(std::size_t initialCapacity = 0);
        
        // Destructor
        ~Scope();

        // Copy constructor
        Scope(const Scope& other);
        // Assignment operator
        Scope& operator=(const Scope& other);

        // Move constructor
        Scope(Scope&& other) noexcept;
        // Move assignment operator
        Scope& operator=(Scope&& other) noexcept;

        // Find: returns the address of a Datum associated with the given name in this Scope
        Datum* Find(const std::string& name);

        // Search: returns the address of a Datum in this Scope or its ancestors
        Datum* Search(const std::string& name, Scope** foundScope = nullptr);

        // Append: returns a reference to a Datum with the associated name
        Datum& Append(const std::string& name);
        // AppendScope: returns a reference to a Scope with the associated name
        const Scope& AppendScope(const std::string& name);

        // Adopt: takes a reference to a Scope and a string, removes it from its prior parent, and adopts it
        void Adopt(Scope& child, const std::string& name);
        // GetParent: returns the address of the Scope containing this one
        Scope* GetParent() const;

        // Check if the current scope is an ancestor of the given scope
        bool IsAncestorOf(const Scope& potentialDescendant) const;

        // Check if the current scope is a descendant of the given scope
        bool IsDescendantOf(const Scope& potentialAncestor) const;

        // Const version of OrphanChildren
        void OrphanChildren(const Scope& target) const;

        // operator[] overload for constant string, wraps Append for syntactic convenience
        Datum& operator[](const std::string& name);
        // operator[] overload for unsigned integer, returns a reference to a Datum at the given index
        Datum& operator[](std::size_t index);
        // Const version of operator[]
        const Datum& operator[](std::size_t index) const;

        // operator== overload for comparing the contents of two Scope objects
        bool operator==(const Scope& other) const;
        // operator!= overload, returns the negation of operator==
        bool operator!=(const Scope& other) const;

        // Returns the Datum pointer and index at which the Scope was found
        Datum* FindContainedScope(Scope* scope, std::size_t& index);

        // Helper method to recursively clear data
        void RecursiveClear(Scope& current);

        // Clears all memory allocated by this object
        void Clear();

        const std::vector<std::pair<std::string, std::shared_ptr<Datum>>>& GetAttributes() const;

        std::size_t Size() const { return mDataVector.size(); }

    private:
        // Vector to store pointers to HashMap entries
        mutable std::vector<std::pair<std::string, std::shared_ptr<Datum>>> mDataVector;

        // HashMap to map names to Datum objects
        mutable std::unordered_map<std::string, std::shared_ptr<Datum>> mDataMap;

        // Parent Scope
        Scope* mParent;

        // Helper method to recursively copy data from another Scope
        void CopyDataFrom(const Scope& other);
    };
}
