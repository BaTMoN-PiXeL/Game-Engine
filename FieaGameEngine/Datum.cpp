#include "pch.h"
#include "Datum.h"
#include <algorithm>


namespace Fiea::GameEngine {

    /**
     * @brief Default constructor: Initializes a Datum object with Unknown type and default values.
     */
    Datum::Datum() : type(DatumType::Unknown), data{}, isExternal(false) {}

    /**
     * @brief Destructor: Calls Clear to free allocated memory.
     */
    Datum::~Datum()
    {
        Clear();
    }

    /**
     * @brief Copy Constructor: Performs a deep copy of data from another Datum.
     * @param other The Datum object to copy from.
     */
    Datum::Datum(const Datum& other) : type(other.type), data{}, isExternal(false)
    {
        CopyDataFrom(other);
    }
    
    /**
     * @brief Helper method to recursively copy data from another Datum.
     * @param other The Datum object to copy data from.
     */
    void Datum::CopyDataFrom(const Datum& other)
    {
        // Ensure this Datum has the correct type before copying data
        ValidateType(other.type);

        switch (type)
        {
        case DatumType::Integer:
            if (other.data.intData)
                data.intData = new std::vector<int>(*other.data.intData);
            else
                data.intData = nullptr;
            break;
        case DatumType::Float:
            if (other.data.floatData)
                data.floatData = new std::vector<float>(*other.data.floatData);
            else
                data.floatData = nullptr;
            break;
        case DatumType::Vector:
            if (other.data.vectorData)
                data.vectorData = new std::vector<glm::vec4>(*other.data.vectorData);
            else
                data.vectorData = nullptr;
            break;
        case DatumType::Matrix:
            if (other.data.matrixData)
                data.matrixData = new std::vector<glm::mat4>(*other.data.matrixData);
            else
                data.matrixData = nullptr;
            break;
        case DatumType::String:
            if (other.data.stringData)
                data.stringData = new std::vector<std::string>(*other.data.stringData);
            else
                data.stringData = nullptr;
            break;
        case DatumType::Table:
            if (other.data.tableData)
            {
                data.tableData = new std::vector<Scope*>();
                for (const auto& scopePtr : *other.data.tableData)
                {
                    data.tableData->push_back(scopePtr);  // Just push the pointer
                }
            }
            else
            {
                data.tableData = nullptr;
            }
            break;
        case DatumType::Pointer:
            if (other.data.pointerData)
            {
                data.pointerData = new std::vector<RTTI*>();
                for (const auto& RTTIPtr : *other.data.pointerData)
                {
                    data.pointerData->push_back(RTTIPtr);  // Just push the pointer
                }
            }
            else
            {
                data.pointerData = nullptr;
            }
            break;
        }
    }

    /**
     * @brief Move Constructor: Moves data from another Datum and resets the source to prevent double deletion.
     * @param other The Datum object to move from.
     */
    Datum::Datum(Datum&& other) noexcept : type(std::exchange(other.type, DatumType::Unknown)),
        data(std::move(other.data)), isExternal(std::exchange(other.isExternal, false))
    {
        // Reset other.data after moving to prevent double deletion
        switch (type)
        {
        case DatumType::Integer:
            other.data.intData = nullptr;
            break;
        case DatumType::Float:
            other.data.floatData = nullptr;
            break;
        case DatumType::Vector:
            other.data.vectorData = nullptr;
            break;
        case DatumType::Matrix:
            other.data.matrixData = nullptr;
            break;
        case DatumType::String:
            other.data.stringData = nullptr;
            break;
        case DatumType::Table:
            other.data.tableData = nullptr;
            break;
        case DatumType::Pointer:
            other.data.pointerData = nullptr;
            break;
        }
    }

    /**
     * @brief Copy Assignment Operator: Performs a deep copy of data from another Datum.
     * @param other The Datum object to copy from.
     * @return Reference to the modified Datum object.
     */
    Datum& Datum::operator=(const Datum& other)
    {
        if (this != &other)
        {
            type = other.type;
            CopyDataFrom(other);
            isExternal = false;  // Reset isExternal when copying
        }
        return *this;
    }

    /**
     * @brief Copy Assignment Operator for shared_ptr: Performs a deep copy of data from another Datum.
     * @param other The shared pointer to the Datum object to copy from.
     * @return Reference to the modified Datum object.
     */
    Datum& Datum::operator=(const std::shared_ptr<Datum>& other)
    {
        if (this != other.get())  // Ensure not assigning to itself
        {
            type = other->GetType();
            isExternal = false;  // Reset isExternal, assuming shared_ptr is not external
            CopyDataFrom(*other);
        }
        return *this;
    }


    /**
     * @brief Move Assignment Operator: Moves data from another Datum and resets the source to prevent double deletion.
     * @param other The Datum object to move from.
     * @return Reference to the modified Datum object.
     */
    Datum& Datum::operator=(Datum&& other) noexcept
    {
        if (this != &other)
        {
            type = other.type;
            data = std::move(other.data);
            isExternal = std::exchange(other.isExternal, false);  // Reset isExternal when moving
            other.type = DatumType::Unknown;
        }
        return *this;
    }

    /**
     * @brief Equality Operator: Checks if two Datum objects are equal.
     * @param other The Datum object to compare with.
     * @return True if the Datum objects are equal, false otherwise.
     */
    bool Datum::operator==(const Datum& other) const
    {
        if (type == other.type)
        {
            if (type != DatumType::Unknown)
            {
                switch (type)
                {
                case DatumType::Integer:
                    return *data.intData == *other.data.intData;
                case DatumType::Float:
                    return *data.floatData == *other.data.floatData;
                case DatumType::Vector:
                    return *data.vectorData == *other.data.vectorData;
                case DatumType::Matrix:
                    return *data.matrixData == *other.data.matrixData;
                case DatumType::String:
                    return *data.stringData == *other.data.stringData;
                case DatumType::Table:
                    if (data.tableData && other.data.tableData)
                    {
                        return *data.tableData == *other.data.tableData;
                    }
                    return !data.tableData && !other.data.tableData; 
                case DatumType::Pointer:
                    if (data.pointerData && other.data.pointerData)
                    {
                        return *data.pointerData == *other.data.pointerData;
                    }
                    return !data.pointerData && !other.data.pointerData;
                }
            }
            else
            {
                return true;  // Datum objects with Unknown type are considered equal
            }
        }

        return false;
    }

    /**
     * @brief Inequality Operator: Checks if two Datum objects are not equal.
     * @param other The Datum object to compare with.
     * @return True if the Datum objects are not equal, false otherwise.
     */
    bool Datum::operator!=(const Datum& other) const
    {
        return !(*this == other);
    }

    /**
     * @brief Sets the Datum type and allocates memory for the corresponding data type.
     * @param newType The new type for the Datum.
     */
    void Datum::SetType(DatumType newType)
    {
        ValidateType(DatumType::Unknown);
        
        type = newType;

        switch (type)
        {
        case DatumType::Integer:
            if(!isExternal)
                data.intData = new std::vector<int>();
            break;
        case DatumType::Float:
            if (!isExternal)
                data.floatData = new std::vector<float>();
            break;
        case DatumType::Vector:
            if (!isExternal)
                data.vectorData = new std::vector<glm::vec4>();
            break;
        case DatumType::Matrix:
            if (!isExternal)
                data.matrixData = new std::vector<glm::mat4>();
            break;
        case DatumType::String:
            if (!isExternal)
                data.stringData = new std::vector<std::string>();
            break;
        case DatumType::Table:
            if (!isExternal)
                data.tableData = new std::vector<Scope*>();
            break;
        case DatumType::Pointer:
            if (!isExternal)
                data.pointerData = new std::vector<RTTI*>();
            break;
        default:
            break;
        } 
    }

    /**
     * @brief Returns the Datum type.
     * @return The type of the Datum.
     */
    Datum::DatumType Datum::GetType() const
    {
        return type;
    }

    /**
     * @brief Adds an item to the Datum with type int.
     * @param value The value to add.
     */
    void Datum::AddItem(const int& value)
    {
        InferAndAddItem(value);
    }

    void Datum::InferAndAddItem(const int& value)
    {
        if (type == DatumType::Unknown)
        {
            SetType(DatumType::Integer);
        }

        ValidateType(DatumType::Integer);
        data.intData->push_back(value);
    }

    /**
     * @brief Adds an item to the Datum with type float.
     * @param value The value to add.
     */
    void Datum::AddItem(const float& value)
    {
        InferAndAddItem(value);
    }

    void Datum::InferAndAddItem(const float& value)
    {
        if (type == DatumType::Unknown)
        {
            SetType(DatumType::Float);
        }

        ValidateType(DatumType::Float);
        data.floatData->push_back(value);
    }

    /**
     * @brief Adds an item to the Datum with type glm::vec4.
     * @param value The value to add.
     */
    void Datum::AddItem(const glm::vec4& value)
    {
        InferAndAddItem(value);
    }

    void Datum::InferAndAddItem(const glm::vec4& value)
    {
        if (type == DatumType::Unknown)
        {
            SetType(DatumType::Vector);
        }

        ValidateType(DatumType::Vector);
        data.vectorData->push_back(value);
    }

    /**
     * @brief Adds an item to the Datum with type glm::mat4.
     * @param value The value to add.
     */
    void Datum::AddItem(const glm::mat4& value)
    {
        InferAndAddItem(value);
    }

    void Datum::InferAndAddItem(const glm::mat4& value)
    {
        if (type == DatumType::Unknown)
        {
            SetType(DatumType::Matrix);
        }

        ValidateType(DatumType::Matrix);
        data.matrixData->push_back(value);
    }

    /**
     * @brief Adds an item to the Datum with type std::string.
     * @param value The value to add.
     */
    void Datum::AddItem(const std::string& value)
    {
        InferAndAddItem(value);
    }

    void Datum::InferAndAddItem(const std::string& value)
    {
        if (type == DatumType::Unknown)
        {
            SetType(DatumType::String);
        }

        ValidateType(DatumType::String);
        data.stringData->push_back(value);
    }
    
    /**
     * @brief Adds an item to the Datum with type Scope*.
     * @param value The value to add.
     */
    void Datum::AddItem(Scope* value)
    {
        InferAndAddItem(value);
    }

    void Datum::InferAndAddItem(Scope* value)
    {
        if (type == DatumType::Unknown)
        {
            SetType(DatumType::Table);
        }

        ValidateType(DatumType::Table);
        data.tableData->push_back(value);  
    }
    
    /**
     * @brief Adds an item to the Datum with type RTTI*.
     * @param value The value to add.
     */
    void Datum::AddItem(RTTI* value)
    {
        InferAndAddItem(value);
    }

    void Datum::InferAndAddItem(RTTI* value)
    {
        if (type == DatumType::Unknown)
        {
            SetType(DatumType::Pointer);
        }

        ValidateType(DatumType::Pointer);
        data.pointerData->push_back(value);
    }


    /**
     * @brief Removes an item of the specified type from the Datum at the specified index.
     * @param index The index of the item to remove.
     */
    void Datum::RemoveItem(std::size_t index)
    {
        ValidateUnknownType();

        switch (type)
        {
        case DatumType::Integer:
            ValidateIndex(index, data.intData->size());
            data.intData->erase(data.intData->begin() + index);
            break;
        case DatumType::Float:
            ValidateIndex(index, data.floatData->size());
            data.floatData->erase(data.floatData->begin() + index);
            break;
        case DatumType::Vector:
            ValidateIndex(index, data.vectorData->size());
            data.vectorData->erase(data.vectorData->begin() + index);
            break;
        case DatumType::Matrix:
            ValidateIndex(index, data.matrixData->size());
            data.matrixData->erase(data.matrixData->begin() + index);
            break;
        case DatumType::String:
            ValidateIndex(index, data.stringData->size());
            data.stringData->erase(data.stringData->begin() + index);
            break;
        case DatumType::Table:
            ValidateIndex(index, data.tableData->size());
            data.tableData->erase(data.tableData->begin() + index);
            break;
        case DatumType::Pointer:
            ValidateIndex(index, data.pointerData->size());
            data.pointerData->erase(data.pointerData->begin() + index);
            break;
        default:
            break;
        }
    }

    void Datum::ValidateIndex(std::size_t index, std::size_t size) const
    {
        if (index >= size)
        {
            throw std::out_of_range("Index out of bounds");
        }
    }

    /**
     * @brief Clears the Datum by releasing allocated memory.
     * Only performs deletion if the data is not external.
     */
    void Datum::Clear()
    {
        if (!isExternal)
        {
            switch (type)
            {
            case DatumType::Integer:
                delete data.intData;
                data.intData = nullptr;
                break;
            case DatumType::Float:
                delete data.floatData;
                data.floatData = nullptr;
                break;
            case DatumType::Vector:
                delete data.vectorData;
                data.vectorData = nullptr;
                break;
            case DatumType::Matrix:
                delete data.matrixData;
                data.matrixData = nullptr;
                break;
            case DatumType::String:
                delete data.stringData;
                data.stringData = nullptr;
                break;
            case DatumType::Table:
                delete data.tableData;
                data.tableData = nullptr;
                break;
            case DatumType::Pointer:
                delete data.pointerData;
                data.pointerData = nullptr;
                break;
            default:
                break;
            }
        }

        type = DatumType::Unknown;
        isExternal = false;
    }

    /**
     * @brief Retrieves an integer at the specified index.
     * @param index The index of the integer to retrieve.
     * @return The integer value at the specified index.
     */
    const int& Datum::GetInt(std::size_t index) const
    {
        ValidateType(DatumType::Integer);
        ValidateIndex(index, data.intData->size());
        return (*data.intData)[index];
    }

    /**
     * @brief Retrieves a float at the specified index.
     * @param index The index of the float to retrieve.
     * @return The float value at the specified index.
     */
    const float& Datum::GetFloat(std::size_t index) const
    {
        ValidateType(DatumType::Float);
        ValidateIndex(index, data.floatData->size());
        return (*data.floatData)[index];
    }

    /**
     * @brief Retrieves a vector at the specified index.
     * @param index The index of the vector to retrieve.
     * @return The vector value at the specified index.
     */
    const glm::vec4& Datum::GetVector(std::size_t index) const
    {
        ValidateType(DatumType::Vector);
        ValidateIndex(index, data.vectorData->size());
        return (*data.vectorData)[index];
    }

    /**
     * @brief Retrieves a matrix at the specified index.
     * @param index The index of the matrix to retrieve.
     * @return The matrix value at the specified index.
     */
    const glm::mat4& Datum::GetMatrix(std::size_t index) const
    {
        ValidateType(DatumType::Matrix);
        ValidateIndex(index, data.matrixData->size());
        return (*data.matrixData)[index];
    }

    /**
     * @brief Retrieves a string at the specified index.
     * @param index The index of the string to retrieve.
     * @return The string value at the specified index.
     */
    const std::string& Datum::GetString(std::size_t index) const
    {
        ValidateType(DatumType::String);
        ValidateIndex(index, data.stringData->size());
        return (*data.stringData)[index];
    }

    /**
     * @brief Retrieves a Scope at the specified index.
     * @param index The index of the Scope to retrieve.
     * @return A reference to the Scope at the specified index.
     */
    const Scope& Datum::GetScope(std::size_t index) const
    {
        ValidateType(DatumType::Table);
        ValidateIndex(index, data.tableData->size());
        return *(*data.tableData)[index];  
    }

    Scope& Datum::GetScope(std::size_t index)
    {
        ValidateType(DatumType::Table);
        ValidateIndex(index, data.tableData->size());
        return *(*data.tableData)[index];
    }

    /**
     * @brief Retrieves a RTTI pointer at the specified index.
     * @param index The index of the RTTI pointer to retrieve.
     * @return A reference to the RTTI pointer at the specified index.
     */
    const RTTI& Datum::GetPointer(std::size_t index) const
    {
        ValidateType(DatumType::Pointer);
        ValidateIndex(index, data.pointerData->size());
        return *(*data.pointerData)[index];
    }


    /**
     * @brief Returns the size of the Datum based on its type.
     * @return The size of the Datum.
     */
    std::size_t Datum::Size() const
    {

        switch (type)
        {
        case DatumType::Integer:
            return data.intData->size();
        case DatumType::Float:
            return data.floatData->size();
        case DatumType::Vector:
            return data.vectorData->size();
        case DatumType::Matrix:
            return data.matrixData->size();
        case DatumType::String:
            return data.stringData->size();
        case DatumType::Table:
            return data.tableData->size();
        case DatumType::Pointer:
            return data.pointerData->size();
        default:
            return 0;
        }
    }

    // Validates the Datum type against the expected type.
    void Datum::ValidateType(DatumType expectedType) const
    {
        if (type != expectedType && type != DatumType::Unknown)
        {
            throw std::invalid_argument("Invalid data type");
        }
    }

    // Validates that the Datum type is not Unknown.
    void Datum::ValidateUnknownType() const
    {
        if (type == DatumType::Unknown)
        {
            throw std::invalid_argument("Datum type is unknown");
        }
    }

    /**
     * @brief Pushes an item of integer type to the back of the Datum.
     * @param value The value to push back.
     */
    void Datum::PushBack(const int& value)
    {
        ValidateType(DatumType::Integer);
        data.intData->push_back(value);
    }

    /**
     * @brief Pushes an item of float type to the back of the Datum.
     * @param value The value to push back.
     */
    void Datum::PushBack(const float& value)
    {
        ValidateType(DatumType::Float);
        data.floatData->push_back(value);
    }

    /**
     * @brief Pushes an item of glm::vec4 type to the back of the Datum.
     * @param value The value to push back.
     */
    void Datum::PushBack(const glm::vec4& value)
    {
        ValidateType(DatumType::Vector);
        data.vectorData->push_back(value);
    }

    /**
     * @brief Pushes an item of glm::mat4 type to the back of the Datum.
     * @param value The value to push back.
     */
    void Datum::PushBack(const glm::mat4& value)
    {
        ValidateType(DatumType::Matrix);
        data.matrixData->push_back(value);
    }

    /**
     * @brief Pushes an item of string type to the back of the Datum.
     * @param value The value to push back.
     */
    void Datum::PushBack(const std::string& value)
    {
        ValidateType(DatumType::String);
        data.stringData->push_back(value);
    }

    /**
     * @brief Pushes an item of scope type to the back of the Datum.
     * @param value The value to push back.
     */
    void Datum::PushBack(Scope* value)
    {
        ValidateType(DatumType::Table);
        if (!data.tableData)
        {
            data.tableData = new std::vector<Scope*>();
        }
        data.tableData->push_back(value); 
    }

    /**
     * @brief Pushes an item of the specified type to the back of the Datum.
     * @param value The value to push back.
     */
    void Datum::PushBack(RTTI* value)
    {
        ValidateType(DatumType::Pointer);
        if (!data.pointerData)
        {
            data.pointerData = new std::vector<RTTI*>();
        }
        data.pointerData->push_back(value);
    }


    /**
     * @brief Removes the last item from the Datum.
     * @details Throws an exception if the Datum is of Unknown type or is empty.
     */
    void Datum::PopBack()
    {
        if (type == DatumType::Unknown)
        {
            throw std::out_of_range("Cannot pop from Datum with unknown type");
        }

        switch (type)
        {
        case DatumType::Integer:
            if (!data.intData->empty())
            {
                data.intData->pop_back();
            }
            else
            {
                throw std::out_of_range("Cannot pop from empty Integer Datum");
            }
            break;
        case DatumType::Float:
            if (!data.floatData->empty())
            {
                data.floatData->pop_back();
            }
            else
            {
                throw std::out_of_range("Cannot pop from empty Float Datum");
            }
            break;
        case DatumType::Vector:
            if (!data.vectorData->empty())
            {
                data.vectorData->pop_back();
            }
            else
            {
                throw std::out_of_range("Cannot pop from empty Vector Datum");
            }
            break;
        case DatumType::Matrix:
            if (!data.matrixData->empty())
            {
                data.matrixData->pop_back();
            }
            else
            {
                throw std::out_of_range("Cannot pop from empty Matrix Datum");
            }
            break;
        case DatumType::String:
            if (!data.stringData->empty())
            {
                data.stringData->pop_back();
            }
            else
            {
                throw std::out_of_range("Cannot pop from empty String Datum");
            }
            break;
        case DatumType::Table :
            if (!data.tableData->empty())
            {
                data.tableData->pop_back();
            }
            else
            {
                throw std::out_of_range("Cannot pop from empty Table Datum");
            }
            break;
        case DatumType::Pointer:
            if (!data.pointerData->empty())
            {
                data.pointerData->pop_back();
            }
            else
            {
                throw std::out_of_range("Cannot pop from empty Pointer Datum");
            }
            break;
        default:
            throw std::invalid_argument("Invalid Datum type");

        }
    }

    /**
     * @brief Sets the size of the Datum for each data type.
     * @details Throws an exception if the Datum is of Unknown type.
     * @param newSize The new size to set for the Datum.
     */
    void Datum::SetSize(std::size_t newSize)
    {
        ValidateUnknownType();

        switch (type)
        {
        case DatumType::Integer:
            data.intData->resize(newSize);
            break;
        case DatumType::Float:
            data.floatData->resize(newSize);
            break;
        case DatumType::Vector:
            data.vectorData->resize(newSize);
            break;
        case DatumType::Matrix:
            data.matrixData->resize(newSize);
            break;
        case DatumType::String:
            data.stringData->resize(newSize);
            break;
        case DatumType::Table:
            data.tableData->resize(newSize);
            break;
        case DatumType::Pointer:
            data.pointerData->resize(newSize);
            break;
        default:
            break;
        }
    }

    /**
     * @brief Resizes the Datum for each data type.
     * @details Throws an exception if the Datum is of Unknown type.
     * @param newSize The new size to resize the Datum to.
     */
    void Datum::Resize(std::size_t newSize)
    {
        ValidateUnknownType();

        switch (type)
        {
        case DatumType::Integer:
            data.intData->resize(newSize);
            break;
        case DatumType::Float:
            data.floatData->resize(newSize);
            break;
        case DatumType::Vector:
            data.vectorData->resize(newSize);
            break;
        case DatumType::Matrix:
            data.matrixData->resize(newSize);
            break;
        case DatumType::String:
            data.stringData->resize(newSize);
            break;
        case DatumType::Table:
            data.tableData->resize(newSize);
            break;
        case DatumType::Pointer:
            data.pointerData->resize(newSize);
            break;
        default:
            break;
        }
    }

    // for external storage, you are not allowed to COPY the data into your internal storage. it is critical for you 
    // to be able to operate on it in-place, as defined in the specification

    /**
     * @brief Sets the storage of the Datum using an external array.
     * @param array A pointer to the external array.
     * @param size The size of the external array.
     */
    void Datum::SetStorage(const int* array, std::size_t size)
    {

        if (!isExternal) 
        {
            isExternal = true;
            if (type == DatumType::Unknown)
            {
                SetType(DatumType::Integer);  
            }
            else
            {
                ValidateType(DatumType::Integer);
            }

            externalIntData = array;
            this->size = size;
        }
    }

    void Datum::SetStorage(const float* array, std::size_t size)
    {
        if (!isExternal)
        {
            isExternal = true;
            if (type == DatumType::Unknown)
            {
                SetType(DatumType::Float);
            }
            else
            {
                ValidateType(DatumType::Float);
            }

            externalFloatData = array;
            this->size = size;
        }
    }

    void Datum::SetStorage(const glm::vec4* array, std::size_t size)
    {
        if (!isExternal)
        {
            isExternal = true;
            if (type == DatumType::Unknown)
            {
                SetType(DatumType::Vector);
            }
            else
            {
                ValidateType(DatumType::Vector);
            }

            externalVectorData = array;
            this->size = size;
        }
    }

    void Datum::SetStorage(const glm::mat4* array, std::size_t size)
    {
        if (!isExternal)
        {
            isExternal = true;
            if (type == DatumType::Unknown)
            {
                SetType(DatumType::Matrix);
            }
            else
            {
                ValidateType(DatumType::Matrix);
            }

            externalMatrixData = array;
            this->size = size;
        }
    }

    void Datum::SetStorage(const std::string* array, std::size_t size)
    {
        if (!isExternal)
        {
            isExternal = true;
            if (type == DatumType::Unknown)
            {
                SetType(DatumType::String);
            }
            else
            {
                ValidateType(DatumType::String);
            }

            externalStringData = array;
            this->size = size;
        }
    }
    
    void Datum::SetStorage(const Scope** array, std::size_t size)
    {
        if (!isExternal)
        {
            isExternal = true;
            if (type == DatumType::Unknown)
            {
                SetType(DatumType::Table);
            }
            else
            {
                ValidateType(DatumType::Table);
            }

            externalTableData = array;
            this->size = size;
        }
    }

    void Datum::SetStorage(const RTTI** array, std::size_t size)
    {
        if (!isExternal)
        {
            isExternal = true;
            if (type == DatumType::Unknown)
            {
                SetType(DatumType::Pointer);
            }
            else
            {
                ValidateType(DatumType::Pointer);
            }
            
            externalPointerData = array;
            this->size = size;
        }
    }

    /**
     * @brief Overloaded subscript operator for accessing elements in the Datum of type Table.
     * @details Throws an exception if the Datum type is not Table or if the index is out of range.
     * @param index The index of the element to access.
     * @return A reference to the element at the specified index.
     */
    Scope& Datum::operator[](std::uint32_t index)
    {
        ValidateType(DatumType::Table);
        ValidateIndex(index, data.tableData->size());
        return *(*data.tableData)[index];
    }

    /**
     * @brief Indicates whether the Datum is using external storage.
     * @return True if the Datum is using external storage, false otherwise.
     */
    bool Datum::External()
    {
        return isExternal;
    }

    /**
     * @brief Retrieves a pointer to the data stored in the Datum.
     * @details Returns nullptr if the Datum is of Unknown type or if the data is not allocated.
     * @return A pointer to the data stored in the Datum.
     */
    const void* Datum::GetDataPointer() const
    {
        switch (type)
        {
        case DatumType::Integer:
            return data.intData ? data.intData->data() : nullptr;
        case DatumType::Float:
            return data.floatData ? data.floatData->data() : nullptr;
        case DatumType::Vector:
            return data.vectorData ? data.vectorData->data() : nullptr;
        case DatumType::Matrix:
            return data.matrixData ? data.matrixData->data() : nullptr;
        case DatumType::String:
            return data.stringData ? data.stringData->data() : nullptr;
        case DatumType::Table:
            return data.tableData ? data.tableData->data() : nullptr;
        case DatumType::Pointer:
            return data.pointerData ? data.pointerData->data() : nullptr;
        default:
            return nullptr;
        }
    }

    /**
     * @brief Returns a pointer to this Datum if its type is not Unknown.
     * @details Returns nullptr if the Datum type is Unknown.
     * @return A pointer to this Datum if its type is not Unknown, otherwise nullptr.
     */
    Datum* Datum::AsDatum()
    {
        return (type == DatumType::Unknown) ? nullptr : this;
    }

    /**
     * @brief Returns a const pointer to this Datum if its type is not Unknown.
     * @details Returns nullptr if the Datum type is Unknown.
     * @return A const pointer to this Datum if its type is not Unknown, otherwise nullptr.
     */
    const Datum* Datum::AsDatum() const
    {
        return (type == DatumType::Unknown) ? nullptr : this;
    }

    std::size_t Datum::exSize()
    {
        return size;
    }
}


