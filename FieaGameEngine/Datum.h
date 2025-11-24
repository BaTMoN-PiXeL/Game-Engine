#pragma once
#include <vector>
#include <stdexcept>
#include <glm/glm.hpp>
#include <memory>
#include "RTTI.h"
#include <unordered_map>
#include <any>
#include <functional>

namespace Fiea::GameEngine 
{

    class Scope;

    class Datum
    {
    public:

        enum class DatumType
        {
            Unknown,
            Integer,
            Float,
            Vector,
            Matrix,
            String,
            Table,
            Pointer
        };

        // Defaul constructor
        Datum();
        
        // Destructor
        ~Datum();

        // Copy constructor
        Datum(const Datum& other);
        // Move constrcutor
        Datum(Datum&& other) noexcept;

        // Copy assignment operator
        Datum& operator=(const Datum& other);
        // Move assignment operator
        Datum& operator=(Datum&& other) noexcept;

        // Copy assignment operator for shared_ptr
        Datum& operator=(const std::shared_ptr<Datum>& other);

        // Equality Operator
        bool operator==(const Datum& other) const;
        //Inequality Operator
        bool operator!=(const Datum& other) const;

        // Set Datum Type
        void SetType(DatumType newType);

        // Get Datum Type
        DatumType GetType() const;

        // As function
        Datum* AsDatum();
        const Datum* AsDatum() const;

        // Add items of different types to datum
        void AddItem(const int& value);
        void AddItem(const float& value);
        void AddItem(const glm::vec4& value);
        void AddItem(const glm::mat4& value);
        void AddItem(const std::string& value);
        // Add a Scope to the Datum
        void AddItem(Scope* value);
        // Add RTTI to the datum
        void AddItem(RTTI* value);

        // Remove an item at a specific index
        void RemoveItem(std::size_t index);

        // Clear the datum
        void Clear();

        // Get items of different types from the datum
        const int& GetInt(std::size_t index) const;
        const float& GetFloat(std::size_t index) const;
        const glm::vec4& GetVector(std::size_t index) const;
        const glm::mat4& GetMatrix(std::size_t index) const;
        const std::string& GetString(std::size_t index) const;
        // Get a scope from the datum
        const Scope& GetScope(std::size_t index) const;
        Scope& GetScope(std::size_t index);
        // Get RTTI from datum
        const RTTI& GetPointer(std::size_t index) const;

        // Return the size of the datum
        std::size_t Size() const;

        // Pushback items of different kinds to the datum
        void PushBack(const int& value);
        void PushBack(const float& value);
        void PushBack(const glm::vec4& value);
        void PushBack(const glm::mat4& value);
        void PushBack(const std::string& value);
        // Pushback a scope to the datum
        void PushBack(Scope* value);
        // Pushback a RTTI to the datum
        void PushBack(RTTI* value);

        // Popback an item from the datum
        void PopBack();

        // Set the size of the datum
        void SetSize(std::size_t newSize);

        // Resize the datum
        void Resize(std::size_t newSize);

        // Set the storage for different types using external arrays
        void SetStorage(const int* array, std::size_t size);
        void SetStorage(const float* array, std::size_t size);
        void SetStorage(const glm::vec4* array, std::size_t size);
        void SetStorage(const glm::mat4* array, std::size_t size);
        void SetStorage(const std::string* array, std::size_t size);
        void SetStorage(const Scope** array, std::size_t size);
        void SetStorage(const RTTI** array, std::size_t size);

        // Operator overloads for accessing nested Scopes
        Scope& operator[](std::uint32_t index);

        // Get a pointer to the internal data
        const void* GetDataPointer() const;

        // Return size of external array
        std::size_t exSize();

        void SetExternal() { isExternal = true; };

    private:
        DatumType type;
        union DatumData 
        {
            std::vector<int>* intData;
            std::vector<float>* floatData;
            std::vector<glm::vec4>* vectorData;
            std::vector<glm::mat4>* matrixData;
            std::vector<std::string>* stringData;
            std::vector<Scope*>* tableData;
            std::vector<RTTI*>* pointerData;
        } data;

        bool isExternal;

        // For external storage 
        const int* externalIntData;
        const float* externalFloatData;
        const glm::vec4* externalVectorData;
        const glm::mat4* externalMatrixData;
        const std::string* externalStringData;
        const Scope** externalTableData;
        const RTTI** externalPointerData;
        std::size_t size;

        // Helper Functions
        void ValidateType(DatumType expectedType) const;
        void ValidateUnknownType() const;
        void ValidateIndex(std::size_t index, std::size_t size) const;
       
        void CopyDataFrom(const Datum& other);

        // Check if Datum has External Storage
        bool External();

        void InferAndAddItem(const int& value);
        void InferAndAddItem(const float& value);
        void InferAndAddItem(const glm::vec4& value);
        void InferAndAddItem(const std::string& value);
        void InferAndAddItem(const glm::mat4& value);
        void InferAndAddItem(Scope* value);
        void InferAndAddItem(RTTI* value);
    };

} 
