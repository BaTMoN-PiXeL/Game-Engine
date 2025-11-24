#include "pch.h"
#include "CppUnitTest.h"
#include "Scope.h"
#include "Foo.h"
#include "Attributed.h"
#include "ParseCoordinator.h"
#include "IParseHandler.h"
#include "TestParseHandler.h"
#include "IntegerHandler.h"
#include "TableHandler.h"
#include "Factory.h"
#include "FactoryManager.h"
#include "Datum.h"
#include "AttributedBar.h"
#include "AttributedFoo.h"
#include "TypeManagerh.h"
#include "Gameobject.h"
#include "FloatHandler.h"
#include "AttributedHandler.h"
#include "MatrixHandler.h"
#include "VectorHandler.h"
#include "StringHandler.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace Fiea::GameEngine;
using Fiea::GameEngine::Datum;

class Empty : public RTTI
{
public:
    RTTI_DECLARATIONS(Empty, RTTI);
    static const RTTI::IdType _typeId;
};

class EmptyChild : public Empty
{
public:
    RTTI_DECLARATIONS(EmptyChild, Empty);
    static const RTTI::IdType _typeId;
};

RTTI_DEFINITIONS(Empty);
RTTI_DEFINITIONS(EmptyChild);

namespace Microsoft::VisualStudio::CppUnitTestFramework
{

    // Convert Datum to wstring
    template<>
    inline std::wstring ToString<Datum>(const Datum& T) {
        RETURN_WIDE_STRING(&T);
    }

    // Convert Datum pointer to wstring
    template<>
    inline std::wstring ToString<Datum>(Datum* T) {
        RETURN_WIDE_STRING(T);
    }

    // Convert const Datum pointer to wstring
    template<>
    inline std::wstring ToString<Datum>(const Datum* T) {
        RETURN_WIDE_STRING(T);
    }

    // Convert glm::vec4 to wstring
    template<>
    inline std::wstring ToString<glm::vec4>(const glm::vec4& q) {
    
        return L"glm::vec4(" +
            std::to_wstring(q.x) + L", " +
            std::to_wstring(q.y) + L", " +
            std::to_wstring(q.z) + L", " +
            std::to_wstring(q.w) + L")";
    }

    // Convert glm::mat4 to wstring
    template<>
    inline std::wstring ToString<glm::mat4>(const glm::mat4& mat) {
 
        std::wstringstream ss;
        ss << L"glm::mat4(\n"
            << L"  " << mat[0][0] << L", " << mat[0][1] << L", " << mat[0][2] << L", " << mat[0][3] << L",\n"
            << L"  " << mat[1][0] << L", " << mat[1][1] << L", " << mat[1][2] << L", " << mat[1][3] << L",\n"
            << L"  " << mat[2][0] << L", " << mat[2][1] << L", " << mat[2][2] << L", " << mat[2][3] << L",\n"
            << L"  " << mat[3][0] << L", " << mat[3][1] << L", " << mat[3][2] << L", " << mat[3][3] << L"\n"
            << L")";

        return ss.str();
    }

    // Convert DatumType to wstring
    template<>
    inline std::wstring ToString<Fiea::GameEngine::Datum::DatumType>(const Fiea::GameEngine::Datum::DatumType& type)
    {
        switch (type)
        {
        case Fiea::GameEngine::Datum::DatumType::Unknown:
            return L"Unknown";
        case Fiea::GameEngine::Datum::DatumType::Integer:
            return L"Integer";
        case Fiea::GameEngine::Datum::DatumType::Float:
            return L"Float";
        case Fiea::GameEngine::Datum::DatumType::Vector:
            return L"Vector";
        case Fiea::GameEngine::Datum::DatumType::Matrix:
            return L"Matrix";
        case Fiea::GameEngine::Datum::DatumType::String:
            return L"String";
        case Fiea::GameEngine::Datum::DatumType::Table:
            return L"Table";
        case Fiea::GameEngine::Datum::DatumType::Pointer:
            return L"Pointer";
        default:
            return L"Invalid DatumType";
        }
    }

    template<>
    inline std::wstring ToString<Scope>(const Scope& v)
    {
        RETURN_WIDE_STRING(0);
    }
    template<>
    inline std::wstring ToString<Scope>(const Scope* v)
    {
        RETURN_WIDE_STRING(v);
    }
    template<>
    inline std::wstring ToString<Scope>(Scope* v)
    {
        RETURN_WIDE_STRING(v);
    }

    template<>
    inline std::wstring ToString<GameObject>(const GameObject* t)
    {
        RETURN_WIDE_STRING(L"GameObject Ptr");
    }

    template<>
    inline std::wstring ToString<GameObject>(GameObject* t)
    {
        RETURN_WIDE_STRING(L"GameObject Ptr");
    }
}

namespace DatumTest
{
    TEST_CLASS(DatumTest)
    {
    public:
        TEST_METHOD_INITIALIZE(Initialize)
        {
#if defined(DEBUG) || defined(_DEBUG)
            _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF);
            _CrtMemCheckpoint(&_startMemState);
#endif
        }

        TEST_METHOD_CLEANUP(Cleanup)
        {
#if defined(DEBUG) || defined(_DEBUG)
            _CrtMemState endMemState, diffMemState;
            _CrtMemCheckpoint(&endMemState);
            if (_CrtMemDifference(&diffMemState, &_startMemState, &endMemState))
            {
                _CrtMemDumpStatistics(&diffMemState);
                Assert::Fail(L"Memory Leaks!");
            }
#endif
        }

        // Test method for default constructor
        TEST_METHOD(DefaultConstructor)
        {
            // Create a Datum object using the default constructor
            Datum datum;

            // Ensure that the size of the Datum is initialized to zero
            Assert::AreEqual(datum.Size(), size_t(0));
            Assert::AreEqual(datum.GetType(), Datum::DatumType::Unknown);
        }

        // Test method for copy constructor
        TEST_METHOD(CopyConstructor)
        {
            // Create a Datum and add elements for each type
            Datum datumint, datumfloat, datummat, datumstr, datumvec;
            datumint.SetType(Datum::DatumType::Integer);
            datumfloat.SetType(Datum::DatumType::Float);
            datumstr.SetType(Datum::DatumType::String);
            datummat.SetType(Datum::DatumType::Matrix);
            datumvec.SetType(Datum::DatumType::Vector);

            // Integer type
            datumint.PushBack(42);
            datumint.PushBack(23);

            // Create a new Datum using the copy constructor
            Datum copyDatumint(datumint);

            // Ensure the copied Datum is equal to the original
            Assert::IsTrue(copyDatumint == datumint);
            Assert::AreEqual(copyDatumint.Size(), datumint.Size());

            // Float type
            datumfloat.PushBack(42.5f);
            datumfloat.PushBack(23.5f);

            // Create a new Datum using the copy constructor
            Datum copyDatumfloat(datumfloat);

            // Ensure the copied Datum is equal to the original
            Assert::IsTrue(copyDatumfloat == datumfloat);
            Assert::AreEqual(copyDatumfloat.Size(), datumfloat.Size());

            // Vector type
            glm::vec4 originalVector(1.0f, 2.0f, 3.0f, 4.0f);
            datumvec.PushBack(originalVector);

            // Create a new Datum using the copy constructor
            Datum copyDatumvec(datumvec);

            // Ensure the copied Datum is equal to the original
            Assert::IsTrue(copyDatumvec == datumvec);
            Assert::AreEqual(copyDatumvec.Size(), datumvec.Size());

            // Matrix type
            glm::mat4 originalMatrix(1.0f);
            datummat.PushBack(originalMatrix);

            // Create a new Datum using the copy constructor
            Datum copyDatummat(datummat);

            // Ensure the copied Datum is equal to the original
            Assert::IsTrue(copyDatummat == datummat);
            Assert::AreEqual(copyDatummat.Size(), datummat.Size());

            // String type
            datumstr.PushBack("Hello");
            datumstr.PushBack("World");

            // Create a new Datum using the copy constructor
            Datum copyDatumstr(datumstr);

            // Ensure the copied Datum is equal to the original
            Assert::IsTrue(copyDatumstr == datumstr);
            Assert::AreEqual(copyDatumstr.Size(), datumstr.Size());
        }

        // Test method for move constructor
        TEST_METHOD(MoveConstructor)
        {
            // Create a Datum and add elements for each type
            Datum datumint, datumfloat, datummat, datumstr, datumvec;
            datumint.SetType(Datum::DatumType::Integer);
            datumfloat.SetType(Datum::DatumType::Float);
            datumstr.SetType(Datum::DatumType::String);
            datummat.SetType(Datum::DatumType::Matrix);
            datumvec.SetType(Datum::DatumType::Vector);

            // Integer type
            datumint.PushBack(42);
            datumint.PushBack(23);

            // Create a new Datum using the move constructor
            Datum moveDatumint(std::move(datumint));

            // Ensure the moved Datum has the correct size
            Assert::AreEqual(moveDatumint.Size(), size_t(2));
            Assert::AreEqual(moveDatumint.GetInt(0), 42);
            Assert::AreEqual(moveDatumint.GetInt(1), 23);

            // Float type
            datumfloat.PushBack(42.5f);
            datumfloat.PushBack(23.5f);

            // Create a new Datum using the move constructor
            Datum moveDatumfloat(std::move(datumfloat));

            // Ensure the moved Datum has the correct size
            Assert::AreEqual(moveDatumfloat.Size(), size_t(2));
            Assert::AreEqual(moveDatumfloat.GetFloat(0), 42.5f);
            Assert::AreEqual(moveDatumfloat.GetFloat(1), 23.5f);

            // Vector type
            glm::vec4 originalVector(1.0f, 2.0f, 3.0f, 4.0f);
            datumvec.PushBack(originalVector);

            // Create a new Datum using the move constructor
            Datum moveDatumvec(std::move(datumvec));

            // Ensure the moved Datum has the correct size
            Assert::AreEqual(moveDatumvec.Size(), size_t(1));
            Assert::IsTrue(moveDatumvec.GetVector(0) == originalVector);

            // Matrix type
            glm::mat4 originalMatrix(1.0f);
            datummat.PushBack(originalMatrix);

            // Create a new Datum using the move constructor
            Datum moveDatummat(std::move(datummat));

            // Ensure the moved Datum has the correct size
            Assert::AreEqual(moveDatummat.Size(), size_t(1));
            Assert::IsTrue(moveDatummat.GetMatrix(0) == originalMatrix);

            // String type
            datumstr.PushBack("Hello");
            datumstr.PushBack("World");

            // Create a new Datum using the move constructor
            Datum moveDatumstr(std::move(datumstr));

            // Ensure the moved Datum has the correct size
            Assert::AreEqual(moveDatumstr.Size(), size_t(2));
            Assert::AreEqual(moveDatumstr.GetString(0), std::string("Hello"));
            Assert::AreEqual(moveDatumstr.GetString(1), std::string("World"));
        }

        // Test method for copy assignment operator
        TEST_METHOD(CopyAssignmentOperator)
        {
            // Create a Datum and add elements for each type
            Datum datumint, datumfloat, datummat, datumstr, datumvec;

            datumint.SetType(Datum::DatumType::Integer);
            datumfloat.SetType(Datum::DatumType::Float);
            datumstr.SetType(Datum::DatumType::String);
            datummat.SetType(Datum::DatumType::Matrix);
            datumvec.SetType(Datum::DatumType::Vector);

            // Integer type
            datumint.PushBack(42);
            datumint.PushBack(23);

            // Create a new Datum and use the copy assignment operator
            Datum copyDatumint;
            copyDatumint = datumint;

            // Ensure the copied Datum is equal to the original
            Assert::IsTrue(copyDatumint == datumint);
            Assert::AreEqual(copyDatumint.Size(), datumint.Size());

            // Float type
            datumfloat.PushBack(42.5f);
            datumfloat.PushBack(23.5f);

            // Create a new Datum and use the copy assignment operator
            Datum copyDatumfloat;
            copyDatumfloat = datumfloat;

            // Ensure the copied Datum is equal to the original
            Assert::IsTrue(copyDatumfloat == datumfloat);
            Assert::AreEqual(copyDatumfloat.Size(), datumfloat.Size());

            // Vector type
            glm::vec4 originalVector(1.0f, 2.0f, 3.0f, 4.0f);
            datumvec.PushBack(originalVector);

            // Create a new Datum and use the copy assignment operator
            Datum copyDatumvec;
            copyDatumvec = datumvec;

            // Ensure the copied Datum is equal to the original
            Assert::IsTrue(copyDatumvec == datumvec);
            Assert::AreEqual(copyDatumvec.Size(), datumvec.Size());

            // Matrix type
            glm::mat4 originalMatrix(1.0f);
            datummat.PushBack(originalMatrix);

            // Create a new Datum and use the copy assignment operator
            Datum copyDatummat;
            copyDatummat = datummat;

            // Ensure the copied Datum is equal to the original
            Assert::IsTrue(copyDatummat == datummat);
            Assert::AreEqual(copyDatummat.Size(), datummat.Size());

            // String type
            datumstr.PushBack("Hello");
            datumstr.PushBack("World");

            // Create a new Datum and use the copy assignment operator
            Datum copyDatumstr;
            copyDatumstr = datumstr;

            // Ensure the copied Datum is equal to the original
            Assert::IsTrue(copyDatumstr == datumstr);
            Assert::AreEqual(copyDatumstr.Size(), datumstr.Size());
        }

        // Test method for move assignment operator
        TEST_METHOD(MoveAssignmentOperator)
        {
            // Create a Datum and add elements for each type
            Datum datumint, datumfloat, datummat, datumstr, datumvec;
            datumint.SetType(Datum::DatumType::Integer);
            datumfloat.SetType(Datum::DatumType::Float);
            datumstr.SetType(Datum::DatumType::String);
            datummat.SetType(Datum::DatumType::Matrix);
            datumvec.SetType(Datum::DatumType::Vector);

            // Integer type
            datumint.PushBack(42);
            datumint.PushBack(23);

            // Create a new Datum and use the move assignment operator
            Datum moveDatumint;
            moveDatumint = std::move(datumint);

            // Ensure the moved Datum has the correct size
            Assert::AreEqual(moveDatumint.Size(), size_t(2));
            Assert::AreEqual(moveDatumint.GetInt(0), 42);
            Assert::AreEqual(moveDatumint.GetInt(1), 23);

            // Float type
            datumfloat.PushBack(42.5f);
            datumfloat.PushBack(23.5f);

            // Create a new Datum and use the move assignment operator
            Datum moveDatumfloat;
            moveDatumfloat = std::move(datumfloat);

            // Ensure the moved Datum has the correct size
            Assert::AreEqual(moveDatumfloat.Size(), size_t(2));
            Assert::AreEqual(moveDatumfloat.GetFloat(0), 42.5f);
            Assert::AreEqual(moveDatumfloat.GetFloat(1), 23.5f);

            // Vector type
            glm::vec4 originalVector(1.0f, 2.0f, 3.0f, 4.0f);
            datumvec.PushBack(originalVector);

            // Create a new Datum and use the move assignment operator
            Datum moveDatumvec;
            moveDatumvec = std::move(datumvec);

            // Ensure the moved Datum has the correct size
            Assert::AreEqual(moveDatumvec.Size(), size_t(1));
            Assert::IsTrue(moveDatumvec.GetVector(0) == originalVector);

            // Matrix type
            glm::mat4 originalMatrix(1.0f);
            datummat.PushBack(originalMatrix);

            // Create a new Datum and use the move assignment operator
            Datum moveDatummat;
            moveDatummat = std::move(datummat);

            // Ensure the moved Datum has the correct size
            Assert::AreEqual(moveDatummat.Size(), size_t(1));
            Assert::IsTrue(moveDatummat.GetMatrix(0) == originalMatrix);

            // String type
            datumstr.PushBack("Hello");
            datumstr.PushBack("World");

            // Create a new Datum and use the move assignment operator
            Datum moveDatumstr;
            moveDatumstr = std::move(datumstr);

            // Ensure the moved Datum has the correct size
            Assert::AreEqual(moveDatumstr.Size(), size_t(2));
            Assert::AreEqual(moveDatumstr.GetString(0), std::string("Hello"));
            Assert::AreEqual(moveDatumstr.GetString(1), std::string("World"));
        }


        // Test method for equality operator
        TEST_METHOD(EqualityOperator)
        {
            // Create two empty Datum objects for each type
            Datum datumint1, datumint2, datumfloat1, datumfloat2, datummat1, datummat2, datumstr1, datumstr2, datumvec1, datumvec2;

            datumint1.SetType(Datum::DatumType::Integer);
            datumfloat1.SetType(Datum::DatumType::Float);
            datumstr1.SetType(Datum::DatumType::String);
            datummat1.SetType(Datum::DatumType::Matrix);
            datumvec1.SetType(Datum::DatumType::Vector);

            datumint2.SetType(Datum::DatumType::Integer);
            datumfloat2.SetType(Datum::DatumType::Float);
            datumstr2.SetType(Datum::DatumType::String);
            datummat2.SetType(Datum::DatumType::Matrix);
            datumvec2.SetType(Datum::DatumType::Vector);

            // Ensure two empty Datum objects are equal
            Assert::IsTrue(datumint1 == datumint2);
            Assert::IsTrue(datumfloat1 == datumfloat2);
            Assert::IsTrue(datummat1 == datummat2);
            Assert::IsTrue(datumstr1 == datumstr2);
            Assert::IsTrue(datumvec1 == datumvec2);

            // Add an element to one of the Datum objects for each type
            datumint1.PushBack(42);
            datumfloat1.PushBack(42.5f);
            glm::vec4 originalVector(1.0f, 2.0f, 3.0f, 4.0f);
            datumvec1.PushBack(originalVector);
            glm::mat4 originalMatrix(1.0f);
            datummat1.PushBack(originalMatrix);
            datumstr1.PushBack("Hello");

            // Ensure two Datum objects with different sizes are not equal
            Assert::IsFalse(datumint1 == datumint2);
            Assert::IsFalse(datumfloat1 == datumfloat2);
            Assert::IsFalse(datumvec1 == datumvec2);
            Assert::IsFalse(datummat1 == datummat2);
            Assert::IsFalse(datumstr1 == datumstr2);

            // Add the same element to the second Datum object for each type
            datumint2.PushBack(42);
            datumfloat2.PushBack(42.5f);
            datumvec2.PushBack(originalVector);
            datummat2.PushBack(originalMatrix);
            datumstr2.PushBack("Hello");

            // Ensure two Datum objects with the same elements are equal
            Assert::IsTrue(datumint1 == datumint2);
            Assert::IsTrue(datumfloat1 == datumfloat2);
            Assert::IsTrue(datumvec1 == datumvec2);
            Assert::IsTrue(datummat1 == datummat2);
            Assert::IsTrue(datumstr1 == datumstr2);
        }


        // Test method for inequality operator
        TEST_METHOD(InequalityOperator)
        {
            // Create two empty Datum objects for each type
            Datum datumint1, datumint2, datumfloat1, datumfloat2, datummat1, datummat2, datumstr1, datumstr2, datumvec1, datumvec2;

            datumint1.SetType(Datum::DatumType::Integer);
            datumfloat1.SetType(Datum::DatumType::Float);
            datumstr1.SetType(Datum::DatumType::String);
            datummat1.SetType(Datum::DatumType::Matrix);
            datumvec1.SetType(Datum::DatumType::Vector);

            datumint2.SetType(Datum::DatumType::Integer);
            datumfloat2.SetType(Datum::DatumType::Float);
            datumstr2.SetType(Datum::DatumType::String);
            datummat2.SetType(Datum::DatumType::Matrix);
            datumvec2.SetType(Datum::DatumType::Vector);

            // Ensure two empty Datum objects are not unequal
            Assert::IsFalse(datumint1 != datumint2);
            Assert::IsFalse(datumfloat1 != datumfloat2);
            Assert::IsFalse(datummat1 != datummat2);
            Assert::IsFalse(datumstr1 != datumstr2);
            Assert::IsFalse(datumvec1 != datumvec2);

            // Add an element to one of the Datum objects for each type
            datumint1.PushBack(42);
            datumfloat1.PushBack(42.5f);
            glm::vec4 originalVector(1.0f, 2.0f, 3.0f, 4.0f);
            datumvec1.PushBack(originalVector);
            glm::mat4 originalMatrix(1.0f);
            datummat1.PushBack(originalMatrix);
            datumstr1.PushBack("Hello");

            // Ensure two Datum objects with different sizes are unequal
            Assert::IsTrue(datumint1 != datumint2);
            Assert::IsTrue(datumfloat1 != datumfloat2);
            Assert::IsTrue(datumvec1 != datumvec2);
            Assert::IsTrue(datummat1 != datummat2);
            Assert::IsTrue(datumstr1 != datumstr2);

            // Add the same element to the second Datum object for each type
            datumint2.PushBack(42);
            datumfloat2.PushBack(42.5f);
            datumvec2.PushBack(originalVector);
            datummat2.PushBack(originalMatrix);
            datumstr2.PushBack("Hello");

            // Ensure two Datum objects with the same elements are not unequal
            Assert::IsFalse(datumint1 != datumint2);
            Assert::IsFalse(datumfloat1 != datumfloat2);
            Assert::IsFalse(datumvec1 != datumvec2);
            Assert::IsFalse(datummat1 != datummat2);
            Assert::IsFalse(datumstr1 != datumstr2);
        }


        // Test method for SetType function
        TEST_METHOD(SetType)
        {
            // Create a Datum object for each type
            Datum datumint, datumfloat, datummat, datumstr, datumvec;

            // Set type to Integer, expect the type to be set and size to be 0, add an element and attempt to change the type, expect an exception
            datumint.SetType(Datum::DatumType::Integer);
            Assert::AreEqual(datumint.Size(), size_t(0));
            datumint.PushBack(42);
            Assert::AreEqual(datumint.GetType(), Datum::DatumType::Integer);
            Assert::ExpectException<std::invalid_argument>([&] { datumint.SetType(Datum::DatumType::Float); });
            Assert::AreEqual(datumint.Size(), size_t(1));

            // Repeat the same for other types
            datumfloat.SetType(Datum::DatumType::Float);
            Assert::AreEqual(datumfloat.Size(), size_t(0));
            datumfloat.PushBack(42.5f);
            Assert::AreEqual(datumfloat.GetType(), Datum::DatumType::Float);
            Assert::ExpectException<std::invalid_argument>([&] { datumfloat.SetType(Datum::DatumType::Integer); });
            Assert::AreEqual(datumfloat.Size(), size_t(1));

            datumvec.SetType(Datum::DatumType::Vector);
            Assert::AreEqual(datumvec.Size(), size_t(0));
            glm::vec4 originalVector(1.0f, 2.0f, 3.0f, 4.0f);
            datumvec.PushBack(originalVector);
            Assert::AreEqual(datumvec.GetType(), Datum::DatumType::Vector);
            Assert::ExpectException<std::invalid_argument>([&] { datumvec.SetType(Datum::DatumType::Integer); });
            Assert::AreEqual(datumvec.Size(), size_t(1));

            datummat.SetType(Datum::DatumType::Matrix);
            Assert::AreEqual(datummat.Size(), size_t(0));
            glm::mat4 originalMatrix(1.0f);
            datummat.PushBack(originalMatrix);
            Assert::AreEqual(datummat.GetType(), Datum::DatumType::Matrix);
            Assert::ExpectException<std::invalid_argument>([&] { datummat.SetType(Datum::DatumType::Integer); });
            Assert::AreEqual(datummat.Size(), size_t(1));

            datumstr.SetType(Datum::DatumType::String);
            Assert::AreEqual(datumstr.Size(), size_t(0));
            datumstr.PushBack("Hello");
            Assert::AreEqual(datumstr.GetType(), Datum::DatumType::String);
            Assert::ExpectException<std::invalid_argument>([&] { datumstr.SetType(Datum::DatumType::Integer); });
            Assert::AreEqual(datumstr.Size(), size_t(1));
        }


        // Test method for GetType function
        TEST_METHOD(GetType)
        {
            // Create a Datum object for each type
            Datum datumint, datumfloat, datummat, datumstr, datumvec;

            // Ensure the default type is Unknown for each Datum
            Assert::AreEqual(datumint.GetType(), Datum::DatumType::Unknown);
            Assert::AreEqual(datumfloat.GetType(), Datum::DatumType::Unknown);
            Assert::AreEqual(datumvec.GetType(), Datum::DatumType::Unknown);
            Assert::AreEqual(datummat.GetType(), Datum::DatumType::Unknown);
            Assert::AreEqual(datumstr.GetType(), Datum::DatumType::Unknown);

            // Now set the type
            datumint.SetType(Datum::DatumType::Integer);
            datumfloat.SetType(Datum::DatumType::Float);
            datumstr.SetType(Datum::DatumType::String);
            datummat.SetType(Datum::DatumType::Matrix);
            datumvec.SetType(Datum::DatumType::Vector);

            // Add an element and ensure the type is correctly detected for each Datum
            datumint.PushBack(42);
            datumfloat.PushBack(42.5f);
            glm::vec4 originalVector(1.0f, 2.0f, 3.0f, 4.0f);
            datumvec.PushBack(originalVector);
            glm::mat4 originalMatrix(1.0f);
            datummat.PushBack(originalMatrix);
            datumstr.PushBack("Hello");

            Assert::AreEqual(datumint.GetType(), Datum::DatumType::Integer);
            Assert::AreEqual(datumfloat.GetType(), Datum::DatumType::Float);
            Assert::AreEqual(datumvec.GetType(), Datum::DatumType::Vector);
            Assert::AreEqual(datummat.GetType(), Datum::DatumType::Matrix);
            Assert::AreEqual(datumstr.GetType(), Datum::DatumType::String);
        }

        TEST_METHOD(InferandAddItem)
        {
            // Create datum objects of all types
            Datum datumint, datumfloat, datumstr, datummat, datumvec;

            // Make sure they are of unknown type before adding any value
            Assert::AreEqual(datumint.GetType(), Datum::DatumType::Unknown);
            Assert::AreEqual(datumfloat.GetType(), Datum::DatumType::Unknown);
            Assert::AreEqual(datumstr.GetType(), Datum::DatumType::Unknown);
            Assert::AreEqual(datumvec.GetType(), Datum::DatumType::Unknown);
            Assert::AreEqual(datummat.GetType(), Datum::DatumType::Unknown);

            // Add integer and check whether type changes to integer and value is stored
            datumint.AddItem(42);
            Assert::AreEqual(datumint.GetType(), Datum::DatumType::Integer);
            Assert::AreEqual(datumint.GetInt(0), 42);

            // Do the same for all types
            datumfloat.AddItem(42.5f);
            Assert::AreEqual(datumfloat.GetType(), Datum::DatumType::Float);
            Assert::AreEqual(datumfloat.GetFloat(0), 42.5f);

            datumstr.AddItem("Hello");
            Assert::AreEqual(datumstr.GetType(), Datum::DatumType::String);
            Assert::IsTrue(datumstr.GetString(0) == "Hello");

            glm::vec4 originalVector(1.0f, 2.0f, 3.0f, 4.0f);
            datumvec.AddItem(originalVector);
            Assert::AreEqual(datumvec.GetType(), Datum::DatumType::Vector);
            Assert::AreEqual(datumvec.GetVector(0), originalVector);

            glm::mat4 originalMatrix(1.0f);
            datummat.AddItem(originalMatrix);
            Assert::AreEqual(datummat.GetType(), Datum::DatumType::Matrix);
            Assert::AreEqual(datummat.GetMatrix(0), originalMatrix);
            
        }


        // Test method for AddItem function
        TEST_METHOD(AddItem)
        {
            // Create a Datum object for each type
            Datum datumint, datumfloat, datummat, datumstr, datumvec;

            // Check if each Datum is empty
            Assert::AreEqual(datumint.Size(), size_t(0));
            Assert::AreEqual(datumfloat.Size(), size_t(0));
            Assert::AreEqual(datumvec.Size(), size_t(0));
            Assert::AreEqual(datummat.Size(), size_t(0));
            Assert::AreEqual(datumstr.Size(), size_t(0));

            //Set the type and add an item for each type, expect successful addition and correct type
            datumint.SetType(Datum::DatumType::Integer);
            datumfloat.SetType(Datum::DatumType::Float);
            datummat.SetType(Datum::DatumType::Matrix);
            datumvec.SetType(Datum::DatumType::Vector);
            datumstr.SetType(Datum::DatumType::String);

            datumint.AddItem(42);
            datumfloat.AddItem(42.0f);
            glm::vec4 originalVector(1.0f, 2.0f, 3.0f, 4.0f);
            datumvec.AddItem(originalVector);
            glm::mat4 originalMatrix(1.0f);
            datummat.AddItem(originalMatrix);
            datumstr.AddItem("Hello");

            Assert::AreEqual(datumint.Size(), size_t(1));
            Assert::AreEqual(datumint.GetInt(0), 42);

            Assert::AreEqual(datumfloat.Size(), size_t(1));
            Assert::AreEqual(datumfloat.GetFloat(0), 42.0f);

            Assert::AreEqual(datumvec.Size(), size_t(1));
            Assert::IsTrue(datumvec.GetVector(0) == originalVector);

            Assert::AreEqual(datummat.Size(), size_t(1));
            Assert::IsTrue(datummat.GetMatrix(0) == originalMatrix);

            Assert::AreEqual(datumstr.Size(), size_t(1));
            Assert::AreEqual(datumstr.GetString(0), std::string("Hello"));

            // Add another item for each type, expect successful addition
            datumint.AddItem(23);
            datumfloat.AddItem(23.0f);
            datumvec.AddItem(originalVector);
            datummat.AddItem(originalMatrix);
            datumstr.AddItem("World");

            Assert::AreEqual(datumint.Size(), size_t(2));
            Assert::AreEqual(datumint.GetInt(1), 23);

            Assert::AreEqual(datumfloat.Size(), size_t(2));
            Assert::AreEqual(datumfloat.GetFloat(1), 23.0f);

            Assert::AreEqual(datumvec.Size(), size_t(2));
            Assert::IsTrue(datumvec.GetVector(1) == originalVector);

            Assert::AreEqual(datummat.Size(), size_t(2));
            Assert::IsTrue(datummat.GetMatrix(1) == originalMatrix);

            Assert::AreEqual(datumstr.Size(), size_t(2));
            Assert::AreEqual(datumstr.GetString(1), std::string("World"));
        }


        // Test method for RemoveItem function
        TEST_METHOD(RemoveItem)
        {
            // Create a Datum object for all types
            Datum datumint, datumfloat, datumvec, datumstr, datummat;

            // For integer
            datumint.SetType(Datum::DatumType::Integer);
            // Attempt to remove an item, expect an exception
            Assert::ExpectException<std::out_of_range>([&] { datumint.RemoveItem(0); });
            Assert::AreEqual(datumint.Size(), size_t(0));

            // Add items
            datumint.PushBack(42);
            datumint.PushBack(23);

            // Remove an item, expect the size to decrease and the correct item to be removed
            datumint.RemoveItem(1);
            Assert::AreEqual(datumint.Size(), size_t(1));
            Assert::AreEqual(datumint.GetInt(0), 42);

            // Remove the remaining item, expect an empty Datum
            datumint.RemoveItem(0);
            Assert::AreEqual(datumint.Size(), size_t(0));

            // For float
            datumfloat.SetType(Datum::DatumType::Float);
            // Attempt to remove an item, expect an exception
            Assert::ExpectException<std::out_of_range>([&] { datumfloat.RemoveItem(0); });
            Assert::AreEqual(datumfloat.Size(), size_t(0));

            // Add items
            datumfloat.PushBack(42.5f);
            datumfloat.PushBack(23.5f);

            // Remove an item, expect the size to decrease and the correct item to be removed
            datumfloat.RemoveItem(1);
            Assert::AreEqual(datumfloat.Size(), size_t(1));
            Assert::AreEqual(datumfloat.GetFloat(0), 42.5f);

            // Remove the remaining item, expect an empty Datum
            datumfloat.RemoveItem(0);
            Assert::AreEqual(datumfloat.Size(), size_t(0));

            // For string
            datumstr.SetType(Datum::DatumType::String);
            // Attempt to remove an item, expect an exception
            Assert::ExpectException<std::out_of_range>([&] { datumstr.RemoveItem(0); });
            Assert::AreEqual(datumstr.Size(), size_t(0));

            // Add items
            datumstr.PushBack("Hello");
            datumstr.PushBack("World");

            // Remove an item, expect the size to decrease and the correct item to be removed
            datumstr.RemoveItem(1);
            Assert::AreEqual(datumstr.Size(), size_t(1));
            Assert::IsTrue(datumstr.GetString(0) == "Hello");

            // Remove the remaining item, expect an empty Datum
            datumstr.RemoveItem(0);
            Assert::AreEqual(datumstr.Size(), size_t(0));

            // For vec
            datumvec.SetType(Datum::DatumType::Vector);
            // Attempt to remove an item, expect an exception
            Assert::ExpectException<std::out_of_range>([&] { datumvec.RemoveItem(0); });
            Assert::AreEqual(datumvec.Size(), size_t(0));

            // Add items
            glm::vec4 originalVector(1.0f, 2.0f, 3.0f, 4.0f);
            glm::vec4 secondlVector(1.1f, 2.1f, 3.1f, 4.1f);
            datumvec.PushBack(originalVector);
            datumvec.PushBack(secondlVector);

            // Remove an item, expect the size to decrease and the correct item to be removed
            datumvec.RemoveItem(1);
            Assert::AreEqual(datumvec.Size(), size_t(1));
            Assert::IsTrue(datumvec.GetVector(0) == originalVector);

            // Remove the remaining item, expect an empty Datum
            datumvec.RemoveItem(0);
            Assert::AreEqual(datumvec.Size(), size_t(0));

            // For matrix
            datummat.SetType(Datum::DatumType::Matrix);
            // Attempt to remove an item, expect an exception
            Assert::ExpectException<std::out_of_range>([&] { datummat.RemoveItem(0); });
            Assert::AreEqual(datummat.Size(), size_t(0));

            // Add items
            glm::mat4 originalMatrix(1.0f);
            glm::mat4 secondMatrix(1.0f);
            datummat.PushBack(originalMatrix);
            datummat.PushBack(secondMatrix);

            // Remove an item, expect the size to decrease and the correct item to be removed
            datummat.RemoveItem(1);
            Assert::AreEqual(datummat.Size(), size_t(1));
            Assert::IsTrue(datummat.GetMatrix(0) == originalMatrix);

            // Remove the remaining item, expect an empty Datum
            datummat.RemoveItem(0);
            Assert::AreEqual(datummat.Size(), size_t(0));

        }

        // Test method for Clear function
        TEST_METHOD(Clear)
        {
            // Create a Datum object for each type and add an item
            Datum datumint, datumfloat, datummat, datumstr, datumvec;

            datumint.SetType(Datum::DatumType::Integer);
            datumfloat.SetType(Datum::DatumType::Float);
            datumstr.SetType(Datum::DatumType::String);
            datummat.SetType(Datum::DatumType::Matrix);
            datumvec.SetType(Datum::DatumType::Vector);

            datumint.PushBack(42);
            datumfloat.PushBack(42.0f);
            glm::vec4 originalVector(1.0f, 2.0f, 3.0f, 4.0f);
            datumvec.PushBack(originalVector);
            glm::mat4 originalMatrix(1.0f);
            datummat.PushBack(originalMatrix);
            datumstr.PushBack("Hello");

            datumint.PushBack(43);
            datumfloat.PushBack(43.0f);
            glm::vec4 secondVector(1.1f, 2.1f, 3.1f, 4.1f);
            datumvec.PushBack(secondVector);
            glm::mat4 secondMatrix(1.1f);
            datummat.PushBack(secondMatrix);
            datumstr.PushBack("HelloHello");

            // Clear each Datum, expect an empty Datum with unknown type
            datumint.Clear();
            Assert::AreEqual(datumint.Size(), size_t(0));
            Assert::AreEqual(datumint.GetType(), Datum::DatumType::Unknown);

            datumfloat.Clear();
            Assert::AreEqual(datumfloat.Size(), size_t(0));
            Assert::AreEqual(datumfloat.GetType(), Datum::DatumType::Unknown);

            datumvec.Clear();
            Assert::AreEqual(datumvec.Size(), size_t(0));
            Assert::AreEqual(datumvec.GetType(), Datum::DatumType::Unknown);

            datummat.Clear();
            Assert::AreEqual(datummat.Size(), size_t(0));
            Assert::AreEqual(datummat.GetType(), Datum::DatumType::Unknown);

            datumstr.Clear();
            Assert::AreEqual(datumstr.Size(), size_t(0));
            Assert::AreEqual(datumstr.GetType(), Datum::DatumType::Unknown);
        }


        // Test method for GetInt function
        TEST_METHOD(GetInt)
        {
            // Create a Datum object with type integer and add an integer
            Datum datum;
            datum.SetType(Datum::DatumType::Integer);

            // Expect an exception when trying to access element which is not there
            Assert::ExpectException<std::out_of_range>([&] { datum.GetInt(0); });
            
            // Add item
            datum.AddItem(42);

            // Get the valid element, expect the correct value
            Assert::AreEqual(datum.GetInt(0), 42);
        }

        // Test method for GetFloat function
        TEST_METHOD(GetFloat)
        {
            // Create a Datum object with type Float and add an item
            Datum datum;
            datum.SetType(Datum::DatumType::Float);

            // Expect an exception when trying to access element which is not there
            Assert::ExpectException<std::out_of_range>([&] { datum.GetFloat(0); });

            // Add item
            datum.AddItem(42.0f);

            // Get the valid element, expect the correct value
            Assert::AreEqual(datum.GetFloat(0), 42.0f);
        }

        // Test method for GetVector function
        TEST_METHOD(GetVector)
        {
            // Create a Datum object with type Vector and add a glm::vec4
            Datum datum;
            datum.SetType(Datum::DatumType::Vector);

            // Expect an exception when trying to access element which is not there
            Assert::ExpectException<std::out_of_range>([&] { datum.GetVector(0); });

            // Add item
            datum.AddItem(glm::vec4(1.0f, 2.0f, 3.0f, 4.0f));

            // Get the valid element, expect the correct value
            Assert::AreEqual(datum.GetVector(0), glm::vec4(1.0f, 2.0f, 3.0f, 4.0f));
        }

        // Test method for GetMatrix function
        TEST_METHOD(GetMatrix)
        {
            // Create a Datum object with type Matrix and add a glm::mat4
            Datum datum;
            datum.SetType(Datum::DatumType::Matrix);

            // Expect an exception when trying to access element which is not there
            Assert::ExpectException<std::out_of_range>([&] { datum.GetMatrix(0); });

            // Add item
            datum.AddItem(glm::mat4(1.0f));

            // Get the valid element, expect the correct value
            Assert::AreEqual(datum.GetMatrix(0), glm::mat4(1.0f));
        }

        // Test method for GetString function
        TEST_METHOD(GetString)
        {
            // Create a Datum object with type String and add a string
            Datum datum;
            datum.SetType(Datum::DatumType::String);

            // Expect an exception when trying to access element which is not there
            Assert::ExpectException<std::out_of_range>([&] { datum.GetString(0); });

            // Add item
            datum.AddItem("Hello");

            // Get the valid element, expect the correct value
            Assert::AreEqual(datum.GetString(0), std::string("Hello"));
        }

        // Test method for Size function
        TEST_METHOD(Size)
        {
            // Create a Datum object for each type
            Datum datumint, datumfloat, datummat, datumstr, datumvec;

            datumint.SetType(Datum::DatumType::Integer);
            datumfloat.SetType(Datum::DatumType::Float);
            datummat.SetType(Datum::DatumType::Matrix);
            datumstr.SetType(Datum::DatumType::String);
            datumvec.SetType(Datum::DatumType::Vector);

            // Ensure the size is initially zero for each Datum
            Assert::AreEqual(datumint.Size(), size_t(0));
            Assert::AreEqual(datumfloat.Size(), size_t(0));
            Assert::AreEqual(datumvec.Size(), size_t(0));
            Assert::AreEqual(datummat.Size(), size_t(0));
            Assert::AreEqual(datumstr.Size(), size_t(0));

            // Add an item for each type, expect the size to increase
            
            datumint.AddItem(42);
            datumfloat.AddItem(42.0f);
            glm::vec4 originalvector(1.0f, 2.0f, 3.0f, 4.0f);
            datumvec.AddItem(originalvector);
            glm::mat4 originalmatrix(1.0f);
            datummat.AddItem(originalmatrix);
            datumstr.AddItem("hello");

            Assert::AreEqual(datumint.Size(), size_t(1));
            Assert::AreEqual(datumfloat.Size(), size_t(1));
            Assert::AreEqual(datumvec.Size(), size_t(1));
            Assert::AreEqual(datummat.Size(), size_t(1));
            Assert::AreEqual(datumstr.Size(), size_t(1));

            // Add another item for each type, expect the size to increase
            datumint.AddItem(23);
            datumfloat.AddItem(23.0f);
            datumvec.AddItem(originalvector);
            datummat.AddItem(originalmatrix);
            datumstr.AddItem("World");

            Assert::AreEqual(datumint.Size(), size_t(2));
            Assert::AreEqual(datumfloat.Size(), size_t(2));
            Assert::AreEqual(datumvec.Size(), size_t(2));
            Assert::AreEqual(datummat.Size(), size_t(2));
            Assert::AreEqual(datumstr.Size(), size_t(2));
        }


        // Test method for PushBack function
        TEST_METHOD(PushBack)
        {
            // Create a Datum object for each type
            Datum datumint, datumfloat, datummat, datumstr, datumvec;

            // Set the type to Integer and push an item, expect successful addition
            datumint.SetType(Datum::DatumType::Integer);
            const int& l = 42;
            datumint.PushBack(l);
            Assert::AreEqual(datumint.Size(), size_t(1));
            Assert::AreEqual(datumint.GetInt(0), 42);

            // Set the type to Float and push a float, expect successful addition
            datumfloat.SetType(Datum::DatumType::Float);
            datumfloat.PushBack(42.0f);
            Assert::AreEqual(datumfloat.Size(), size_t(1));
            Assert::AreEqual(datumfloat.GetFloat(0), 42.0f);

            // Set the type to Vector and push a vector, expect successful addition
            datumvec.SetType(Datum::DatumType::Vector);
            glm::vec4 originalVector(1.0f, 2.0f, 3.0f, 4.0f);
            datumvec.PushBack(originalVector);
            Assert::AreEqual(datumvec.Size(), size_t(1));
            Assert::IsTrue(datumvec.GetVector(0) == originalVector);

            // Set the type to Matrix and push a matrix, expect successful addition
            datummat.SetType(Datum::DatumType::Matrix);
            glm::mat4 originalMatrix(1.0f);
            datummat.PushBack(originalMatrix);
            Assert::AreEqual(datummat.Size(), size_t(1));
            Assert::IsTrue(datummat.GetMatrix(0) == originalMatrix);

            // Set the type to String and push a string, expect successful addition
            datumstr.SetType(Datum::DatumType::String);
            datumstr.PushBack("Hello");
            Assert::AreEqual(datumstr.Size(), size_t(1));
            Assert::AreEqual(datumstr.GetString(0), std::string("Hello"));

            // Push another item for each type, expect successful addition
            datumint.PushBack(23);
            datumfloat.PushBack(23.0f);
            datumvec.PushBack(originalVector);
            datummat.PushBack(originalMatrix);
            datumstr.PushBack("World");

            Assert::AreEqual(datumint.Size(), size_t(2));
            Assert::AreEqual(datumfloat.Size(), size_t(2));
            Assert::AreEqual(datumvec.Size(), size_t(2));
            Assert::AreEqual(datummat.Size(), size_t(2));
            Assert::AreEqual(datumstr.Size(), size_t(2));
        }


        // Test method for PopBack function
        TEST_METHOD(PopBack)
        {
            // Create a Datum object for each type and add an item
            Datum datumint, datumfloat, datummat, datumstr, datumvec;
            datumint.SetType(Datum::DatumType::Integer);
            datumint.PushBack(42);

            datumfloat.SetType(Datum::DatumType::Float);
            datumfloat.PushBack(42.0f);

            datumvec.SetType(Datum::DatumType::Vector);
            glm::vec4 originalVector(1.0f, 2.0f, 3.0f, 4.0f);
            datumvec.PushBack(originalVector);

            datummat.SetType(Datum::DatumType::Matrix);
            glm::mat4 originalMatrix(1.0f);
            datummat.PushBack(originalMatrix);

            datumstr.SetType(Datum::DatumType::String);
            datumstr.PushBack("Hello");

            // Pop an item for each type, expect the size to decrease
            datumint.PopBack();
            Assert::AreEqual(datumint.Size(), size_t(0));

            datumfloat.PopBack();
            Assert::AreEqual(datumfloat.Size(), size_t(0));

            datumvec.PopBack();
            Assert::AreEqual(datumvec.Size(), size_t(0));

            datummat.PopBack();
            Assert::AreEqual(datummat.Size(), size_t(0));

            datumstr.PopBack();
            Assert::AreEqual(datumstr.Size(), size_t(0));

            // Attempt to pop from an empty Datum for each type, expect an exception
            Assert::ExpectException<std::out_of_range>([&] { datumint.PopBack(); });
            Assert::ExpectException<std::out_of_range>([&] { datumfloat.PopBack(); });
            Assert::ExpectException<std::out_of_range>([&] { datumvec.PopBack(); });
            Assert::ExpectException<std::out_of_range>([&] { datummat.PopBack(); });
            Assert::ExpectException<std::out_of_range>([&] { datumstr.PopBack(); });
        }


        // Test method for SetSize function
        TEST_METHOD(SetSize)
        {
            // Create a Datum object for each type
            Datum datumint, datumfloat, datummat, datumstr, datumvec;

            // Set the type to Integer and set the size to 3, expect the size to be updated and values initialized to zero
            datumint.SetType(Datum::DatumType::Integer);
            datumint.SetSize(3);
            Assert::AreEqual(datumint.Size(), size_t(3));
            Assert::AreEqual(datumint.GetInt(0), 0);
            Assert::AreEqual(datumint.GetInt(2), 0);

            // Set the type to Float and set the size to 3, expect the size to be updated and values initialized to zero
            datumfloat.SetType(Datum::DatumType::Float);
            datumfloat.SetSize(3);
            Assert::AreEqual(datumfloat.Size(), size_t(3));
            Assert::AreEqual(datumfloat.GetFloat(0), 0.0f);
            Assert::AreEqual(datumfloat.GetFloat(2), 0.0f);

            // Set the type to Vector and set the size to 3, expect the size to be updated and values initialized to zero vector
            datumvec.SetType(Datum::DatumType::Vector);
            datumvec.SetSize(3);
            Assert::AreEqual(datumvec.Size(), size_t(3));
            Assert::IsTrue(datumvec.GetVector(0) == glm::vec4(0.0f));
            Assert::IsTrue(datumvec.GetVector(2) == glm::vec4(0.0f));

            // Set the type to Matrix and set the size to 3, expect the size to be updated and values initialized to identity matrix
            datummat.SetType(Datum::DatumType::Matrix);
            datummat.SetSize(3);
            Assert::AreEqual(datummat.Size(), size_t(3));
            Assert::IsTrue(datummat.GetMatrix(0) == glm::mat4(0.0f));
            Assert::IsTrue(datummat.GetMatrix(2) == glm::mat4(0.0f));

            // Set the type to String and set the size to 3, expect the size to be updated and values initialized to empty string
            datumstr.SetType(Datum::DatumType::String);
            datumstr.SetSize(3);
            Assert::AreEqual(datumstr.Size(), size_t(3));
            Assert::AreEqual(datumstr.GetString(0), std::string());
            Assert::AreEqual(datumstr.GetString(2), std::string());

            // Set the size to 1, expect the size to be updated
            datumint.SetSize(1);
            datumfloat.SetSize(1);
            datumvec.SetSize(1);
            datummat.SetSize(1);
            datumstr.SetSize(1);

            Assert::AreEqual(datumint.Size(), size_t(1));
            Assert::AreEqual(datumfloat.Size(), size_t(1));
            Assert::AreEqual(datumvec.Size(), size_t(1));
            Assert::AreEqual(datummat.Size(), size_t(1));
            Assert::AreEqual(datumstr.Size(), size_t(1));
        }


        // Test method for Resize function
        TEST_METHOD(Resize)
        {
            // Create a Datum object for each type
            Datum datumint, datumfloat, datummat, datumstr, datumvec;

            // Set the type to Integer and resize to 3, expect the size to be updated and values initialized to zero
            datumint.SetType(Datum::DatumType::Integer);
            datumint.Resize(3);
            Assert::AreEqual(datumint.Size(), size_t(3));
            Assert::AreEqual(datumint.GetInt(0), 0);
            Assert::AreEqual(datumint.GetInt(2), 0);

            // Set the type to Float and resize to 3, expect the size to be updated and values initialized to zero
            datumfloat.SetType(Datum::DatumType::Float);
            datumfloat.Resize(3);
            Assert::AreEqual(datumfloat.Size(), size_t(3));
            Assert::AreEqual(datumfloat.GetFloat(0), 0.0f);
            Assert::AreEqual(datumfloat.GetFloat(2), 0.0f);

            // Set the type to Vector and resize to 3, expect the size to be updated and values initialized to zero vector
            datumvec.SetType(Datum::DatumType::Vector);
            datumvec.Resize(3);
            Assert::AreEqual(datumvec.Size(), size_t(3));
            Assert::IsTrue(datumvec.GetVector(0) == glm::vec4(0.0f));
            Assert::IsTrue(datumvec.GetVector(2) == glm::vec4(0.0f));

            // Set the type to Matrix and resize to 3, expect the size to be updated and values initialized to identity matrix
            datummat.SetType(Datum::DatumType::Matrix);
            datummat.Resize(3);
            Assert::AreEqual(datummat.Size(), size_t(3));
            Assert::IsTrue(datummat.GetMatrix(0) == glm::mat4(0.0f));
            Assert::IsTrue(datummat.GetMatrix(2) == glm::mat4(0.0f));

            // Set the type to String and resize to 3, expect the size to be updated and values initialized to empty string
            datumstr.SetType(Datum::DatumType::String);
            datumstr.Resize(3);
            Assert::AreEqual(datumstr.Size(), size_t(3));
            Assert::AreEqual(datumstr.GetString(0), std::string());
            Assert::AreEqual(datumstr.GetString(2), std::string());

            // Resize to 1, expect the size to be updated
            datumint.Resize(1);
            datumfloat.Resize(1);
            datumvec.Resize(1);
            datummat.Resize(1);
            datumstr.Resize(1);

            Assert::AreEqual(datumint.Size(), size_t(1));
            Assert::AreEqual(datumfloat.Size(), size_t(1));
            Assert::AreEqual(datumvec.Size(), size_t(1));
            Assert::AreEqual(datummat.Size(), size_t(1));
            Assert::AreEqual(datumstr.Size(), size_t(1));
        }

        TEST_METHOD(SetStorage)
        {
            // Create a datum for all types
            Datum datumint, datumfloat, datumstr, datumvec, datummat;

            // For int
            // Create an integer array
            int testArrayint[] = { 1,2,3,4 };

            // Check initial type is unknown
            Assert::AreEqual(datumint.GetType(), Datum::DatumType::Unknown);;

            // Set the storage and expect that the stored data is accurate, the type is set correctly and the storage size is set
            datumint.SetStorage(testArrayint, size_t(4));
            Assert::AreEqual(datumint.GetType(), Datum::DatumType::Integer);
            Assert::AreEqual(datumint.exSize(), size_t(4));

            //Do the same for float
            float testArrayfloat[] = { 1.1f, 2.2f, 3.3f, 4.4f };

            //Check initial type is unknown
            Assert::AreEqual(datumfloat.GetType(), Datum::DatumType::Unknown);

            //Set the storage and expect that the stored data is accurate, the type is set correctly and the storage size is set
            datumfloat.SetStorage(testArrayfloat, size_t(4));
            Assert::AreEqual(datumfloat.GetType(), Datum::DatumType::Float);
            Assert::AreEqual(datumfloat.exSize(), size_t(4));

            //Do the same for string
            std::string testArraystring[] = { "Hello", "I", "Am", "Manna"};

            //Check initial type is unknown
            Assert::AreEqual(datumstr.GetType(), Datum::DatumType::Unknown);

            //Set the storage and expect that the stored data is accurate, the type is set correctly and the storage size is set
            datumstr.SetStorage(testArraystring, size_t(4));
            Assert::AreEqual(datumstr.GetType(), Datum::DatumType::String);
            Assert::AreEqual(datumstr.exSize(), size_t(4));

            //Do the same for vec
            glm::vec4 vecArray[] = {
                glm::vec4(1.0f, 2.0f, 3.0f, 4.0f), // First element
                glm::vec4(5.0f, 6.0f, 7.0f, 8.0f), // Second element
                glm::vec4(9.0f, 10.0f, 11.0f, 12.0f) // Third element
            };
         
            //Check initial type is unknown
            Assert::AreEqual(datumvec.GetType(), Datum::DatumType::Unknown);

            //Set the storage and expect that the stored data is accurate, the type is set correctly and the storage size is set
            datumvec.SetStorage(vecArray, size_t(4));
            Assert::AreEqual(datumvec.GetType(), Datum::DatumType::Vector);
            Assert::AreEqual(datumvec.exSize(), size_t(4));

            glm::mat4 matArray[] = {
                glm::mat4(1.0f),
                glm::mat4(0.0f),
                glm::mat4(5.0f),
            };

            // Check initial type is unknown
            Assert::AreEqual(datummat.GetType(), Datum::DatumType::Unknown);

            // Set the storage and expect that the stored data is accurate, the type is set correctly, and the storage size is set
            datummat.SetStorage(matArray, size_t(4));
            Assert::AreEqual(datummat.GetType(), Datum::DatumType::Matrix);
            Assert::AreEqual(datummat.exSize(), size_t(4));  
        }

        TEST_METHOD(InvalidTypeSetSize)
        {
            Datum datum;
            Assert::ExpectException<std::invalid_argument>([&] { datum.SetSize(3); });
        }

        TEST_METHOD(InvalidTypeResize)
        {
            Datum datum;
            Assert::ExpectException<std::invalid_argument>([&] { datum.Resize(3); });
        }

        TEST_METHOD(MixedTypePushBack)
        {
            Datum datum;
            datum.SetType(Datum::DatumType::Integer);
            datum.PushBack(42);

            // Attempt to push a float into an integer Datum
            Assert::ExpectException<std::invalid_argument>([&] { datum.PushBack(42.0f); });
        }

        TEST_METHOD(InvalidIndexGet)
        {
            Datum datum;
            datum.SetType(Datum::DatumType::Integer);
            Assert::ExpectException<std::out_of_range>([&] { datum.GetInt(0); });
        }

        TEST_METHOD(InvalidTypeValidation)
        {
            Datum datum;
            datum.SetType(Datum::DatumType::Integer);

            // Attempt to get a float from an integer Datum
            Assert::ExpectException<std::invalid_argument>([&] { datum.GetFloat(0); });
        }

        TEST_METHOD(UnknownTypeValidation)
        {
            Datum datum;

            // Check if the created datum in unknown type
            Assert::AreEqual(datum.GetType(), Datum::DatumType::Unknown);
        }

        TEST_METHOD(InvalidIndexPopBack)
        {
            Datum datum;
            Assert::ExpectException<std::out_of_range>([&] { datum.PopBack(); });
        }

        TEST_METHOD(InvalidIndexRemoveItem)
        {
            Datum datum;
            Assert::ExpectException<std::invalid_argument>([&] { datum.RemoveItem(42); });
        }

        TEST_METHOD(InvalidIndexGetVector)
        {
            Datum datum;
            datum.SetType(Datum::DatumType::Vector);
            Assert::ExpectException<std::out_of_range>([&] { datum.GetVector(0); });
        }

        TEST_METHOD(InvalidIndexGetMatrix)
        {
            Datum datum;
            datum.SetType(Datum::DatumType::Matrix);
            Assert::ExpectException<std::out_of_range>([&] { datum.GetMatrix(0); });
        }

        TEST_METHOD(InvalidIndexGetString)
        {
            Datum datum;
            datum.SetType(Datum::DatumType::String);
            Assert::ExpectException<std::out_of_range>([&] { datum.GetString(0); });
        }
       
        private:
            inline static _CrtMemState _startMemState;
    };
}

namespace ScopeTest
{
    TEST_CLASS(ScopeTest)
    {
    public:
        TEST_METHOD_INITIALIZE(Initialize)
        {
#if defined(DEBUG) || defined(_DEBUG)
            _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF);
            _CrtMemCheckpoint(&_startMemState);
#endif
        }

        TEST_METHOD_CLEANUP(Cleanup)
        {
#if defined(DEBUG) || defined(_DEBUG)
            _CrtMemState endMemState, diffMemState;
            _CrtMemCheckpoint(&endMemState);
            if (_CrtMemDifference(&diffMemState, &_startMemState, &endMemState))
            {
                _CrtMemDumpStatistics(&diffMemState);
                Assert::Fail(L"Memory Leaks!");
            }
#endif
        }

        TEST_METHOD(Constructor)
        {
            Scope scope;
            Assert::IsTrue(scope.GetParent() == nullptr);
        }

        TEST_METHOD(CopyConstructor)
        {
            Scope scope;
            Assert::IsTrue(scope.GetParent() == nullptr);

            // Copy the scope using the copy constructor
            Scope copiedScope(scope);

            // Ensure that the copied scope has a nullptr parent as well
            Assert::IsTrue(copiedScope.GetParent() == nullptr);
        }

        TEST_METHOD(CopyAssignmentOperator)
        {
            // Create a source Scope with some data
            Scope sourceScope;
            sourceScope.Append("Integer").AddItem(42);
            sourceScope.Append("Float").AddItem(3.14f);
            sourceScope.Append("String").AddItem("Hello");

            // Create a destination Scope and assign the source Scope
            Scope destinationScope;
            destinationScope = sourceScope;

            // Check if the data in the destination Scope matches the source Scope
            Assert::IsTrue(42 == destinationScope["Integer"].GetInt(0));
            Assert::IsTrue(3.14f == destinationScope["Float"].GetFloat(0));
            Assert::IsTrue("Hello" == destinationScope["String"].GetString(0));
            
        }

        TEST_METHOD(MoveConstructor)
        {
            Scope scope;
            Assert::IsTrue(scope.GetParent() == nullptr);

            // Create a new scope and move-construct from it
            Scope newScope;
            Scope movedScope(std::move(newScope));

            // Ensure that the moved scope has a nullptr parent as well
            Assert::IsTrue(movedScope.GetParent() == nullptr);
        }

        TEST_METHOD(MoveAssignmentOperator)
        {
            Scope scope;
            Assert::IsTrue(scope.GetParent() == nullptr);

            // Add an attribute to the original scope
            scope.Append("Attribute1");

            // Create a new scope and add an attribute to it
            Scope newScope;
            newScope.Append("Attribute2");

            // Move assign from newScope to scope
            scope = std::move(newScope);

            // Ensure that scope has a nullptr parent
            Assert::IsTrue(scope.GetParent() == nullptr);

            // Ensure that the attribute in scope matches the attribute originally in newScope
            Assert::IsTrue(scope["Attribute2"] == Datum());
        }

        TEST_METHOD(Find)
        {
            Scope scope;
            scope.Append("Integer").AddItem(42);

            Datum* foundDatum = scope.Find("Integer");
            Assert::IsNotNull(foundDatum);
            Assert::AreEqual(42, foundDatum->GetInt(0));
        }

        TEST_METHOD(Append)
        {
            Scope scope;

            Datum& appendedDatum = scope.Append("Integer");
            Assert::IsNotNull(&appendedDatum);
            Assert::AreEqual(Datum::DatumType::Unknown, appendedDatum.GetType());

        }

        TEST_METHOD(AppendScope)
        {
            Scope scope;

            const Scope& appendedScope = scope.AppendScope("NestedScope");
            Assert::IsNotNull(&appendedScope);
            Assert::AreEqual(Datum::DatumType::Table, scope["NestedScope"].GetType());
        }

        TEST_METHOD(Adopt)
        {
            // Create the root scope
            Scope rootScope;

            // Create child scopes
            Scope childScope1;
            Scope childScope2;

            // Adopt childScope1 under the name "Child1" in rootScope
            rootScope.Adopt(childScope1, "Child1");

            // Adopt childScope2 under the name "Child2" in childScope1
            childScope1.Adopt(childScope2, "Child2");

            // Verify the parent-child relationship
            Scope* parentPtr1 = childScope1.GetParent();
            Assert::IsTrue(parentPtr1 != nullptr && parentPtr1 == &rootScope);
            Scope* parentPtr2 = childScope2.GetParent();
            Assert::IsTrue(parentPtr2 != nullptr && parentPtr2 == &childScope1);

            // Find the child scope Datum in the parent
            Datum* childScopeDatum1 = rootScope.Find("Child1");
            Assert::IsNotNull(childScopeDatum1);
            Datum* childScopeDatum2 = childScope1.Find("Child2");
            Assert::IsNotNull(childScopeDatum2);
        }

        TEST_METHOD(EqualityOperator)
        {
            // Test equality for two empty scopes
            Scope emptyScope1;
            Scope emptyScope2;
            Assert::IsTrue(emptyScope1 == emptyScope2);

            // Create two scopes with the same data
            Scope scope1;
            scope1.Append("Int").AddItem(42);
            scope1.Append("Float").AddItem(3.14f);

            Scope scope2;
            scope2.Append("Int").AddItem(42);
            scope2.Append("Float").AddItem(3.14f);

            // Test equality for two scopes with the same data
            Assert::IsTrue(scope1 == scope2);

            // Modify one of the scopes to make them different
            scope2.Append("String").AddItem("Hello");

            // Test inequality for two scopes with different data
            Assert::IsFalse(scope1 == scope2);
        }

        TEST_METHOD(InequalityOperator)
        {
            // Test inequality for two empty scopes
            Scope emptyScope1;
            Scope emptyScope2;
            Assert::IsFalse(emptyScope1 != emptyScope2);

            // Create two scopes with the same data
            Scope scope1;
            scope1.Append("Int").AddItem(42);
            scope1.Append("Float").AddItem(3.14f);

            Scope scope2;
            scope2.Append("Int").AddItem(42);
            scope2.Append("Float").AddItem(3.14f);

            // Test inequality for two scopes with the same data
            Assert::IsFalse(scope1 != scope2);

            // Modify one of the scopes to make them different
            scope2.Append("String").AddItem("Hello");

            // Test inequality for two scopes with different data
            Assert::IsTrue(scope1 != scope2);
        }

        TEST_METHOD(FindContainedScope)
        {
            // Create a Scope object
            Scope rootScope;

            // Add child scopes using AppendScope
            const Scope& child1 = rootScope.AppendScope("child1");
            const Scope& child2 = rootScope.AppendScope("child2");
            const Scope& child3 = rootScope.AppendScope("child3");

            // Find the Datum containing child1 scope within the root scope
            std::size_t index;
            Datum* foundDatum = rootScope.FindContainedScope(const_cast<Scope*>(&child1), index);

            // Assert that the found Datum is not null
            Assert::IsNotNull(foundDatum);

            // Assert that the index matches the expected index of child1 scope
            Assert::AreEqual(std::size_t(0), index);
        }
    
        TEST_METHOD(GetParent)
        {
            Scope parentScope;
            Scope childScope;

            // Adopt the child by the parent
            parentScope.Adopt(childScope, "ChildScope");

            // Verify that GetParent returns the correct parent
            Scope* retrievedParent = childScope.GetParent();
            Assert::IsNotNull(retrievedParent);
            Assert::IsTrue(&parentScope == retrievedParent);
        }

        TEST_METHOD(IsAncestorOf)
        {
            Scope rootScope;
            Scope childScope1;
            Scope childScope2;

            rootScope.Adopt(childScope1, "Child1");
            childScope1.Adopt(childScope2, "Child2");

            // Test: rootScope is an ancestor of childScope2
            Assert::IsTrue(rootScope.IsAncestorOf(childScope2));

            // Test: childScope1 is an ancestor of childScope2
            Assert::IsTrue(childScope1.IsAncestorOf(childScope2));

            // Test: childScope2 is not an ancestor of rootScope
            Assert::IsFalse(childScope2.IsAncestorOf(rootScope));

            // Test: childScope1 is not an ancestor of itself
            Assert::IsFalse(childScope1.IsAncestorOf(childScope1));
        }

        TEST_METHOD(IsDescendentOf)
        {
            // Create ancestor and descendant Scope instances
            Scope ancestorScope;
            Scope descendantScope;

            // Adopt the descendant by the ancestor
            ancestorScope.Adopt(descendantScope, "DescendantScope");

            // Verify that IsDescendantOf returns true for the descendant
            bool isDescendant = descendantScope.IsDescendantOf(ancestorScope);
            Assert::IsTrue(isDescendant);

            // Verify that IsDescendantOf returns false for unrelated scopes
            Scope unrelatedScope;
            isDescendant = unrelatedScope.IsDescendantOf(ancestorScope);
            Assert::IsFalse(isDescendant);
        }

        TEST_METHOD(BracketOperatorForString)
        {
            // Create a Scope instance
            Scope scope;

            // Use the operator[] to add data to the scope
            scope["Integer"].AddItem(42);

            // Verify that the data was added successfully
            Assert::IsTrue(scope.Find("Integer") != nullptr);

            // Access the Datum associated with "Integer"
            Datum& integerDatum = scope["Integer"];

            Assert::IsTrue(integerDatum.GetType() == Datum::DatumType::Integer);

            // Verify the data using Datum's functions
            Assert::IsTrue(integerDatum.GetInt(0) == 42);

            // Add more data using the operator[]
            scope["Float"].AddItem(3.14f);

            // Verify the additional data
            Assert::IsTrue(scope.Find("Float") != nullptr);

            // Access the Datum associated with "Float"
            Datum& floatDatum = scope["Float"];

            Assert::IsTrue(floatDatum.GetType() == Datum::DatumType::Float);

            // Verify the additional data using Datum's functions
            Assert::IsTrue(floatDatum.GetFloat(0) == 3.14f);
        }

        TEST_METHOD(BracketOperatorIndex)
        {
            // Create a Scope instance
            Scope scope;

            // Use the operator[] to add data to the scope
            scope["Integer"].AddItem(42);

            // Access the Datum associated with "Integer" using the operator[]
            Datum& integerDatum = scope["Integer"];

            // Add more data using the operator[]
            scope["Float"].AddItem(3.14f);

            // Access the Datum associated with "Float" using the operator[]
            Datum& floatDatum = scope["Float"];

            // Use the operator[] to access Datum by index
            Datum& accessedDatum = scope[0];

            // Verify that the accessedDatum is the same as integerDatum
            Assert::IsTrue(&accessedDatum == &integerDatum);

            // Use the operator[] to access the second Datum by index
            Datum& secondAccessedDatum = scope[1];

            // Verify that the secondAccessedDatum is the same as floatDatum
            Assert::IsTrue(&secondAccessedDatum == &floatDatum);

            // Try to access an out-of-bounds index
            Assert::ExpectException<std::out_of_range>([&]
                {
                    Datum& outOfBoundsDatum = scope[2];
                });
        }

        TEST_METHOD(Clear)
        {
            // Create a Scope instance
            Scope scope;

            // Add some data to the scope
            scope.Append("Integer").AddItem(42);
            scope.Append("Float").AddItem(3.14f);
            scope.Append("String").AddItem("Hello");

            // Ensure the data is present before clearing
            Assert::IsTrue(1 == scope.Find("Integer")->Size());
            Assert::IsTrue(1 == scope.Find("Float")->Size());
            Assert::IsTrue(1 == scope.Find("String")->Size());

            // Clear the scope
            scope.Clear();

            // ensure the data is cleared after calling clear
            Assert::IsTrue(0 == scope["Integer"].Size());
            Assert::IsTrue(0 == scope["Float"].Size());
            Assert::IsTrue(0 == scope["String"].Size());
        }

        TEST_METHOD(OrphanChildren)
        {
            // Create a parent scope
            Scope parentScope;

            // Add some data to the parent scope
            parentScope.Append("Integer").AddItem(42);
            parentScope.Append("Float").AddItem(3.14f);
            parentScope.Append("String").AddItem("Hello");

            // Create a child scope
            Scope childScope;

            // Add some data to the child scope
            childScope.Append("ChildInt").AddItem(10);
            childScope.Append("ChildFloat").AddItem(2.5f);
            childScope.Append("ChildString").AddItem("World");

            // Adopt the child scope by the parent
            parentScope.Adopt(childScope, "ChildScope");

            // Ensure the parent scope has the correct data before OrphanChildren
            Assert::IsTrue(42 == parentScope.Find("Integer")->GetInt(0));
            Assert::IsTrue(3.14f == parentScope.Find("Float")->GetFloat(0));
            Assert::IsTrue("Hello" == parentScope.Find("String")->GetString(0));

            // Orphan the child scope
            parentScope.OrphanChildren(childScope);

            // Ensure the parent scope is cleared after OrphanChildren
            Assert::IsTrue(0 == parentScope["Integer"].Size());
            Assert::IsTrue(0 == parentScope["Float"].Size());
            Assert::IsTrue(0 == parentScope["String"].Size());

            // Ensure the child scope is cleared after OrphanChildren
            Assert::IsTrue(0 == parentScope["ChildScope"].Size());
        }

        
        TEST_METHOD(RecursiveClear)
        {
            // Create a parent scope
            Scope parentScope;

            // Add some data to the parent scope
            parentScope.Append("Integer").AddItem(42);
            parentScope.Append("Float").AddItem(3.14f);
            parentScope.Append("String").AddItem("Hello");

            // Create a child scope
            Scope childScope;

            // Add some data to the child scope
            childScope.Append("ChildInt").AddItem(10);
            childScope.Append("ChildFloat").AddItem(2.5f);
            childScope.Append("ChildString").AddItem("World");

            // Adopt the child scope by the parent
            parentScope.Adopt(childScope, "ChildScope");

            // Ensure the parent scope has the correct data before RecursiveClear
            Assert::IsTrue(42 == parentScope.Find("Integer")->GetInt(0));
            Assert::IsTrue(3.14f ==  parentScope.Find("Float")->GetFloat(0));
            Assert::IsTrue("Hello" == parentScope.Find("String")->GetString(0));

            // Call RecursiveClear on the parent scope
            parentScope.RecursiveClear(parentScope);

            // Ensure the parent scope is cleared after RecursiveClear
            Assert::IsTrue(0 == parentScope["Integer"].Size());
            Assert::IsTrue(0 == parentScope["Float"].Size());
            Assert::IsTrue(0 == parentScope["String"].Size());

            // Ensure the child scope is cleared after RecursiveClear
            Assert::IsTrue(0 == parentScope["ChildScope"].Size());
        }

        TEST_METHOD(Search)
        {
            Scope scope;
            Datum& datum = scope.Append("Yee");
            datum.AddItem(10);

            Scope* foundScope = nullptr;
            Datum* foundDatum = scope.Search("Yee", &foundScope);

            Assert::IsNotNull(foundDatum);
            Assert::AreEqual(10, foundDatum->GetInt(0));
        }

    private:
        inline static _CrtMemState _startMemState;
    };

}

namespace RTTITest
{
    TEST_CLASS(RTTITest)
    {
    public:
        TEST_METHOD_INITIALIZE(Initialize)
        {
#if defined(DEBUG) || defined(_DEBUG)
            _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF);
            _CrtMemCheckpoint(&_startMemState);
#endif
        }

        TEST_METHOD_CLEANUP(Cleanup)
        {
#if defined(DEBUG) || defined(_DEBUG)
            _CrtMemState endMemState, diffMemState;
            _CrtMemCheckpoint(&endMemState);
            if (_CrtMemDifference(&diffMemState, &_startMemState, &endMemState))
            {
                _CrtMemDumpStatistics(&diffMemState);
                Assert::Fail(L"Memory Leaks!");
            }
#endif
        }
        
        TEST_METHOD(RTTI_Test)
        {
            Foo f;
            Assert::IsTrue(f.Is(f.TypeIdClass()));
            Empty e;
            EmptyChild ec;
            Assert::IsTrue(ec.Is(e.TypeIdClass()));
            Assert::IsTrue(ec.As<Empty>());
            const EmptyChild ec1;
            Assert::IsTrue(ec1.As<Empty>());
        }
    private:
        inline static _CrtMemState _startMemState;
    };

}

namespace AttributedTest
{
    TEST_CLASS(AttributedTest)
    {
    public:
        TEST_METHOD_INITIALIZE(Initialize)
        {
#if defined(DEBUG) || defined(_DEBUG)
            _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF);
            _CrtMemCheckpoint(&_startMemState);
#endif
            TypeManager::Instance();
            TypeManager::instance->AddSignature(AttributedFoo::TypeIdClass(), AttributedFoo::Signatures());
            TypeManager::instance->AddSignature(AttributedBar::TypeIdClass(), AttributedBar::CombinedSigs());
        }

        TEST_METHOD_CLEANUP(Cleanup)
        {
            TypeManager::instance->cleanup();
#if defined(DEBUG) || defined(_DEBUG)
            _CrtMemState endMemState, diffMemState;
            _CrtMemCheckpoint(&endMemState);
            if (_CrtMemDifference(&diffMemState, &_startMemState, &endMemState))
            {
                _CrtMemDumpStatistics(&diffMemState);
                Assert::Fail(L"Memory Leaks!");
            }
#endif
        }


        TEST_METHOD(Constructor)
        {
            AttributedFoo foo;
            AttributedBar bar;

            Assert::IsTrue(foo.IsPrescribedAttribute("externalInteger"));
            Assert::IsTrue(foo.externalInteger == 150);
            
            foo.AppendAuxiliaryAttribute("Kills").AddItem(10);
            foo.AppendAuxiliaryAttribute("Deaths").AddItem(5);

            Assert::IsTrue(foo.IsAuxiliaryAttribute("Kills"));
            Assert::IsTrue(foo["Kills"].GetInt(0) == 10);
            Assert::IsTrue(foo.IsAuxiliaryAttribute("Deaths"));
            Assert::IsTrue(foo["Deaths"].GetInt(0) == 5);

            // Check if the 'this' attribute contains the correct pointer value
            Datum* fooAtt = foo.Find("this");
            Datum* barAtt = bar.Find("this");

            Assert::IsNotNull(fooAtt);
            Assert::AreEqual(Datum::DatumType::Pointer, fooAtt->GetType());

            Assert::IsNotNull(barAtt);
            Assert::AreEqual(Datum::DatumType::Pointer, barAtt->GetType());
        }

        TEST_METHOD(CopyConstructor)
        {
            AttributedFoo original;
            original.AppendAuxiliaryAttribute("Kills").AddItem(20);
            original.AppendAuxiliaryAttribute("Deaths").AddItem(15);
            original.AppendAuxiliaryAttribute("Assists").AddItem(11);

            // Copy the attributes from original to copy
            AttributedFoo copy(original);

            // Check if attributes were copied correctly
            Assert::AreEqual(copy["Kills"].GetInt(0), 20);
            Assert::AreEqual(copy["Deaths"].GetInt(0), 15);
            Assert::AreEqual(copy["Assists"].GetInt(0), 11);
            Assert::IsNull(copy.Find("Health"));
            Assert::IsNull(copy.Find("Armor"));

            //AttributedBar
            AttributedBar bar;
            bar.AppendAuxiliaryAttribute("NewKills").AddItem(30);
            bar.AppendAuxiliaryAttribute("NewDeaths").AddItem(25);
            bar.AppendAuxiliaryAttribute("NewAssists").AddItem(10);

            AttributedBar copyBar(bar);
            Assert::AreEqual(copyBar["NewKills"].GetInt(0), 30);
            Assert::AreEqual(copyBar["NewDeaths"].GetInt(0), 25);
            Assert::AreEqual(copyBar["NewAssists"].GetInt(0), 10);
        }

        //TEST_METHOD(MoveConstructor)
        //{
        //    // Create an original Attributed object
        //    AttributedFoo original;
        //    original.AppendAuxiliaryAttribute("PhysicalPower");
        //    original.AppendAuxiliaryAttribute("Movement").AddItem(40);
        //    original.AppendAuxiliaryAttribute("DPS").AddItem(6);

        //    Assert::IsTrue(original.Find("PhysicalPower") != nullptr);

        //    // Create a new Attributed object using move constructor
        //    AttributedFoo newAtt(std::move(original));

        //    Assert::IsTrue(newAtt.IsPrescribedAttribute("externalInteger"));
        //    Assert::IsTrue(newAtt.IsAuxiliaryAttribute("PhysicalPower"));

        //    // Check if attributes were moved correctly
        //    Assert::IsTrue(original.Find("PhysicalPower") == nullptr);
        //    Assert::AreEqual(newAtt["PhysicalPower"].GetInt(0), 50);
        //    Assert::IsTrue(newAtt.Find("Movement") != nullptr);
        //    Assert::AreEqual(newAtt["Movement"].GetInt(0), 40);
        //    Assert::IsTrue(newAtt.Find("DPS") != nullptr);
        //    Assert::AreEqual(newAtt["DPS"].GetInt(0), 6);
        //}

        TEST_METHOD(CopyAssignment)
        {
            // Create an original Attributed object
            AttributedFoo original;
            original.AppendAuxiliaryAttribute("Kills").AddItem(25);
            original.AppendAuxiliaryAttribute("Deaths").AddItem(10);
            original.AppendAuxiliaryAttribute("Assists").AddItem(5);

            // Create a copy Attributed object
            AttributedFoo copy;
            copy.AppendAuxiliaryAttribute("KD").AddItem(1);
            copy.AppendAuxiliaryAttribute("HS").AddItem(35);
            copy.AppendAuxiliaryAttribute("Health").AddItem(50);

            // Copy the attributes from original to copy
            copy = original;

            // Check if attributes were copied correctly
            Assert::AreEqual(copy["Kills"].GetInt(0), 25);
            Assert::AreEqual(copy["Deaths"].GetInt(0), 10);
            Assert::AreEqual(copy["Assists"].GetInt(0), 5);
            Assert::AreEqual(copy["Health"].GetInt(0), 50);
            Assert::AreEqual(copy["KD"].GetInt(0), 1);
            Assert::AreEqual(copy["HS"].GetInt(0), 35);

            AttributedBar bar;
            bar.AppendAuxiliaryAttribute("Please").AddItem(5);
            bar.AppendAuxiliaryAttribute("Help").AddItem(10);
            bar.AppendAuxiliaryAttribute("Me").AddItem(15);

            AttributedBar copyBar;
            copy.AppendAuxiliaryAttribute("I").AddItem(5);
            copy.AppendAuxiliaryAttribute("Need").AddItem(40);
            copy.AppendAuxiliaryAttribute("Support").AddItem(200);

            copyBar = bar;

            Assert::AreEqual(copyBar["Please"].GetInt(0), 5);
            Assert::AreEqual(copyBar["Help"].GetInt(0), 10);
            Assert::AreEqual(copyBar["Me"].GetInt(0), 15);
        }

        TEST_METHOD(MoveAssignment)
        {
            // Create an original Attributed object
            AttributedFoo foo;
            foo.AppendAuxiliaryAttribute("Kills").AddItem(20);
            foo.AppendAuxiliaryAttribute("Deaths").AddItem(10);
            foo.AppendAuxiliaryAttribute("Assists").AddItem(5);

            Assert::IsTrue(foo["Kills"].GetInt(0) == 20);
            Assert::IsTrue(foo.Find("Kills") != nullptr);
            Assert::IsTrue(foo["Deaths"].GetInt(0) == 10);
            Assert::IsTrue(foo.Find("Deaths") != nullptr);
            Assert::IsTrue(foo["Assists"].GetInt(0) == 5);
            Assert::IsTrue(foo.Find("Assists") != nullptr);

            // Create a new Attributed object using move assignment operator
            AttributedFoo newMove;
            newMove = std::move(foo);

            Assert::IsTrue(newMove.IsPrescribedAttribute("externalInteger"));

            // Check if attributes were moved correctly
            Assert::IsTrue(newMove.Find("Kills") != nullptr);
            Assert::AreEqual(newMove["Kills"].GetInt(0), 20);
            Assert::IsTrue(newMove.Find("Deaths") != nullptr);
            Assert::AreEqual(newMove["Deaths"].GetInt(0), 10);
            Assert::IsTrue(newMove.Find("Assists") != nullptr);
            Assert::AreEqual(newMove["Assists"].GetInt(0), 5);

        }

        TEST_METHOD(IsAttribute)
        {
            // Create an Attributed object
            AttributedFoo foo;

            // Add auxiliary attributes to the object
            foo.AppendAuxiliaryAttribute("Kills").AddItem(25);
            foo.AppendAuxiliaryAttribute("Deaths").AddItem(5);

            // Check if IsAttribute method correctly identifies attributes
            Assert::IsTrue(foo.IsAttribute("Kills"));
            Assert::IsTrue(foo.IsAttribute("Deaths"));
            Assert::AreEqual(foo["Kills"].GetInt(0), 25);
            Assert::AreEqual(foo["Deaths"].GetInt(0), 5);
        }

        TEST_METHOD(IsAuxiliary)
        {
            // Create an Attributed object
            AttributedFoo foo;

            // Add auxiliary attributes to the object
            foo.AppendAuxiliaryAttribute("Kills");
            foo.AppendAuxiliaryAttribute("Deaths");

            Assert::AreEqual(foo.Find("Kills")->GetType(), Datum::DatumType::Unknown);
            Assert::IsTrue(foo.Find("Deaths") != nullptr);

            foo.Find("Kills")->AddItem(5);
            Assert::AreEqual(foo.Find("Kills")->GetInt(0), 5);

            // Check if IsAuxiliaryAttribute method correctly identifies auxiliary attributes
            Assert::IsTrue(foo.IsAuxiliaryAttribute("Kills"));
            Assert::IsTrue(foo.IsAuxiliaryAttribute("Deaths"));
            Assert::IsFalse(foo.IsPrescribedAttribute("Kills"));
            Assert::IsFalse(foo.IsPrescribedAttribute("Deaths"));

            AttributedBar bar;

            Assert::IsFalse(bar.IsPrescribedAttribute("Kills"));
            Assert::IsFalse(bar.IsAuxiliaryAttribute("Deaths"));

            bar.AppendAuxiliaryAttribute("Deaths");
            bar.Find("Deaths")->AddItem(5);
            Assert::AreEqual(bar.Find("Deaths")->GetInt(0), 5);
        }

        TEST_METHOD(IsPrescribed)
        {
            AttributedFoo foo;
            AttributedBar bar;

            Assert::IsTrue(foo.IsPrescribedAttribute("externalInteger"));
            Assert::IsTrue(foo.IsPrescribedAttribute("externalFloat"));
            Assert::IsTrue(foo.IsPrescribedAttribute("externalString"));
            Assert::IsTrue(foo.IsPrescribedAttribute("externalVector"));
            Assert::IsTrue(foo.IsPrescribedAttribute("externalMatrix"));
            Assert::IsTrue(foo.IsPrescribedAttribute("externalPointer"));

            Assert::IsTrue(bar.IsPrescribedAttribute("Strength"));
            Assert::IsTrue(bar.IsPrescribedAttribute("Luck"));
            Assert::IsTrue(bar.IsPrescribedAttribute("Intelligence"));
            Assert::IsTrue(bar.IsPrescribedAttribute("Vitality"));
            Assert::IsTrue(bar.IsPrescribedAttribute("Dexterity"));

        }

        /*TEST_METHOD(Two_way_bind)
        {
            AttributedBar Bar;

            Bar.externalInteger = 50;
            Assert::AreEqual(Bar["externalInteger"].GetInt(0), Bar.externalInteger);
            Bar.externalInteger = 80;
            Assert::AreEqual(Bar["externalInteger"].GetInt(0), Bar.externalInteger);
            Bar["externalInteger"].AddItem(5);
            Assert::AreEqual(Bar["externalInteger"].GetInt(0), Bar.externalInteger);

            AttributedFoo copyBar(Bar);

            Assert::AreEqual(copyBar.externalInteger, Bar.externalInteger);
            Assert::AreEqual(copyBar["externalInteger"].GetInt(0), Bar["externalInteger"].GetInt(0));
            copyBar.externalInteger = 5;
            Assert::AreEqual(copyBar["externalInteger"].GetInt(0), copyBar.externalInteger);
            copyBar["externalInteger"].AddItem(10);
            Assert::AreEqual(copyBar["externalInteger"].GetInt(0), copyBar.externalInteger);
        }*/

        private:
            inline static _CrtMemState _startMemState;
    };

}

namespace JSONTest
{
    TEST_CLASS(JSONTest)
    {
    public:
        TEST_METHOD_INITIALIZE(Initialize)
        {
#if defined(DEBUG) || defined(_DEBUG)
            _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF);
            _CrtMemCheckpoint(&_startMemState);
#endif
        }

        TEST_METHOD_CLEANUP(Cleanup)
        {
#if defined(DEBUG) || defined(_DEBUG)
            _CrtMemState endMemState, diffMemState;
            _CrtMemCheckpoint(&endMemState);
            if (_CrtMemDifference(&diffMemState, &_startMemState, &endMemState))
            {
                _CrtMemDumpStatistics(&diffMemState);
                Assert::Fail(L"Memory Leaks!");
            }
#endif
        }

        TEST_METHOD(NestedObject)
        {
            // Create a non Json format 
            std::string notJson = R"(
            This is not a JSON string.
            It contains plain text without any JSON structure.
            There are no key-value pairs, arrays, or objects.
         )";

            // Create Json format for testing 
            std::string nested = R"(
        {
            "int":10,
            "obj":{
            "int":1,
            "obj":{
                "int":10,
                "str":"xyz"
            },
            "str":"xyz"
            },
            "obj2":{
            "int":1,
            "obj":{
                "int":10,
                "str":"xyz"
            },
            "str":"xyz"
            }, 
            "str":"xyz"
        }
        )";

            // Create a wrapper for testing
            TestParseHandler::Wrapper wrapper;

            // Create a ParseCoordinator object with the testing wrapper
            ParseCoordinator parser(&wrapper);

            // Create test parse handlers
            TestParseHandler handler;
            TestParseHandler handler2;

            // Ensure exception is thrown when trying to remove a non-existent helper
            Assert::ExpectException<std::out_of_range>([&] { parser.RemoveHelper(handler); });

            // Initialize and add the first handler
            handler.Initialize();
            parser.AddHelper(handler);

            // Deserialize the JSON object and ensure deserialization was successful
            bool deserialized = parser.DeserializeObject(nested);
            bool notdeserialized = parser.DeserializeObject(notJson);

            // Clean up the first handler
            handler.Cleanup();

            // Assert that deserialization was successful and that handler initialization and cleanup were called
            Assert::IsTrue(deserialized);
            Assert::IsTrue(handler.initializeCalled);
            Assert::IsTrue(handler.cleanupCalled);
            
            // Assert that the non Json was not deserialized
            Assert::IsFalse(notdeserialized);

            // Assert that the start and end handler counts match the expected value
            Assert::IsTrue(14 == handler.startCount);
            Assert::IsTrue(14 == handler.endCount);

            // Assert that the maximum depth of the wrapper matches the expected value
            Assert::IsTrue(2 == wrapper.maxDepth);
        }

        TEST_METHOD(IntParseTest)
        {
            // JSON strings representing objects with integer data type
            std::string intobj = R"({"int":10})";

            // Create a wrapper for testing
            IntegerHandler::Wrapper wrapper;

            // Create a ParseCoordinator object with the testing wrapper
            ParseCoordinator parser(&wrapper);

            // Create a test parse handler
            IntegerHandler handler;

            // Initialize the handler and add it to the parser
            handler.Initialize();
            parser.AddHelper(handler);

            // Deserialize the JSON object with integer data
            bool deserialized = parser.DeserializeObject(intobj);

            // Clean up the handler
            handler.Cleanup();

            // Assert that deserialization was successful and the integer value was correctly stored in the wrapper
            Assert::IsTrue(deserialized);
        }

        TEST_METHOD(FileReading)
        {
            // JSON file to deserialize
            std::string file = "Test.json.txt";

            // Non JSON file
            std::string file2 = "NotJson.txt";

            // Create a wrapper for testing
            IntegerHandler::Wrapper wrapper;

            // Create a ParseCoordinator object with the testing wrapper
            ParseCoordinator parser(&wrapper);

            // Create a test parse handler
            IntegerHandler handler;

            // Initialize the handler and add it to the parser
            handler.Initialize();
            parser.AddHelper(handler);

            // Deserialize the JSON object from the file
            bool deserialized = parser.DeserializeObjectFromFile(file);

            // Clean up the handler
            handler.Cleanup();

            // Assert that deserialization was successful and the integer value was correctly stored in the wrapper
            Assert::IsTrue(deserialized);

            // Assert that the non JSON file cannot be deserialized
            Assert::IsFalse(parser.DeserializeObjectFromFile(file2));
        }

        TEST_METHOD(TableHandlerTest)
        {
            std::string sopeJson = R"({
                "int": 10,
                "float": 10.5,
                "string": "Yeee",
                "vector": [1.0, 2.0, 3.0, 4.0],
                "matrix": [
                    [1.0, 0.0, 0.0, 0.0],
                    [0.0, 1.0, 0.0, 0.0],
                    [0.0, 0.0, 1.0, 0.0],
                    [0.0, 0.0, 0.0, 1.0]
                ]
            })";

            // Create a Scope object for testing
            Scope scope;

            // Create a wrapper for the Scope object
            TableHandler::Wrapper wrapper(&scope);

            // Create a ParseCoordinator object with the testing wrapper
            ParseCoordinator parser(&wrapper);

            // Create a TableHandler object
            TableHandler handler;

            // Initialize the handler and add it to the parser
            handler.Initialize();
            parser.AddHelper(handler);

            // Deserialize the JSON object using the ParseCoordinator
            bool deserialized = parser.DeserializeObject(sopeJson);

            // Clean up the handler
            handler.Cleanup();

            // Assert that deserialization was successful and the wrapper points to the correct scope
            Assert::IsTrue(deserialized);
            Assert::IsTrue(wrapper.GetCurrentScope() == &scope);
        }

        //TEST_METHOD(ScopeHandling)
        //{
        //    {
        //        std::string json_input = R"(
	       // {
        //        "int1": 42,
        //        "float1": 3.14,
        //        "string1": "Yee",
        //        "vector": [0.1, 0.2, 0.3, 0.4],
        //        "matrix": [
        //            [1.1, 1.2, 1.3, 1.4],
        //            [2.1, 2.2, 3.3, 2.4],
        //            [3.1, 3.2, 3.3, 3.4],
        //            [4.1, 4.2, 4.3, 4.4]
        //            ],
        //        "obj1": 
        //        {
        //            "int2": 24,
        //            "obj2": 
        //            {
        //                "int3": 424,
        //                "string2": "Yee2"
        //            },
        //            "string3": "Yee3"
        //        },
        //        "obj3": 
        //        {
        //            "int4": 4242,
        //            "obj4": 
        //            {
        //                "int5": 42424,
        //                "string4": "Yee4"
        //            },
        //            "string5": "Yee5"
        //        },
        //        "string6": "Yee6"
        //     }
        //     )";

        //        Scope scope;
        //        TableHandler::Wrapper wrapper(&scope);
        //        ParseCoordinator parser(&wrapper);

        //        Assert::AreEqual(&scope, wrapper.GetRoot());

        //        IntegerHandler handlerInt;
        //        TableHandler handlerScope;
        //        FloatHandler handlerFloat;
        //        StringHandler handlerString;
        //        VectorHandler handlerVec;
        //        MatrixHandler handlerMat;


        //        parser.AddHelper(handlerScope);
        //        parser.AddHelper(handlerInt);
        //        parser.AddHelper(handlerFloat);
        //        parser.AddHelper(handlerVec);
        //        parser.AddHelper(handlerString);
        //        parser.AddHelper(handlerMat);

        //        bool deserialized = parser.DeserializeObject(json_input);

        //        Assert::IsTrue(deserialized);

        //        Assert::IsTrue(42 == scope.Find("int1")->GetInt(0));
        //        Assert::IsTrue(3.14 == scope.Find("float1")->GetFloat(0));
        //        Assert::IsTrue("Yee" == scope.Find("string1")->GetString(0));
        //        glm::mat4 expectedMat4 = {
        //        {1.1f, 1.2f, 1.3f, 0.0f},
        //        {0.4f, 1.0f, 0.5f, 0.0f},
        //        {0.6f, 0.7f, 1.0f, 0.0f},
        //        {0.8f, 0.9f, 0.2f, 1.0f}
        //        };

        //        //check contents of the first nested object
        //        auto obj1 = scope.Find("obj1")->GetScope(0);
        //        Assert::IsTrue(24 == obj1.Find("int2")->GetInt(0));
        //        Assert::IsTrue("Yee3" == obj1.Find("string3")->GetString(0));
        //        Assert::IsTrue("Yee6" == scope.Find("string6")->GetString(0)); 

        //        //check contents of the object in obj1
        //        auto obj2 = obj1.Find("obj2")->GetScope(0);
        //        Assert::IsTrue(424 == obj2.Find("int3")->GetInt(0));
        //        Assert::IsTrue("Yee2" == obj2.Find("string2")->GetString(0));

        //        //pop out of obj1 and 2 back into the root
        //        auto obj3 = scope.Find("obj3")->GetScope(0);
        //        Assert::IsTrue(4242 == obj3.Find("int4")->GetInt(0));
        //        Assert::IsTrue("Yee5" == obj3.Find("string5")->GetString(0));

        //        //go into obj3 and check contents
        //        auto obj4 = obj3.Find("obj4")->GetScope(0);

        //        Assert::IsFalse(42424 == obj4.Find("int5")->GetInt(0));
        //        Assert::IsTrue("Yee4" == obj4.Find("string4")->GetString(0));


        //    }
        //}
    private:
        inline static _CrtMemState _startMemState;
    };
}

namespace FactoryTest
{
    TEST_CLASS(FactoryTest)
    {
    public:
        TEST_METHOD_INITIALIZE(Initialize)
        {
#if defined(DEBUG) || defined(_DEBUG)
            _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF);
            _CrtMemCheckpoint(&_startMemState);

            TypeManager::Instance();
            TypeManager::instance->AddSignature(AttributedFoo::TypeIdClass(), AttributedFoo::Signatures());
            TypeManager::instance->AddSignature(AttributedBar::TypeIdClass(), AttributedBar::CombinedSigs());
#endif
        }

        TEST_METHOD_CLEANUP(Cleanup)
        {
            TypeManager::instance->cleanup();
            FactoryManager<Scope>::Clear();
#if defined(DEBUG) || defined(_DEBUG)
            _CrtMemState endMemState, diffMemState;
            _CrtMemCheckpoint(&endMemState);
            if (_CrtMemDifference(&diffMemState, &_startMemState, &endMemState))
            {
                _CrtMemDumpStatistics(&diffMemState);
                Assert::Fail(L"Memory Leaks!");
            }
#endif
        }

        TEST_METHOD(MakeFactory)
        {
            FactoryManager<Scope>::Add(std::make_unique<AttributedFooFactory>());

            Factory<Scope>& newScope = FactoryManager<Scope>::Find("AttributedFoo");

            AttributedFoo* Foo1 = newScope.Create()->As<AttributedFoo>();

            AttributedFoo* Foo2 = FactoryManager<Scope>::Create("AttributedFoo")->As<AttributedFoo>();

            delete Foo1;
            delete Foo2;

        }

    private:
        inline static _CrtMemState _startMemState;
    };
}

namespace GameObjectTest
{
    TEST_CLASS(GameObjectTest)
    {
    public:
        TEST_METHOD_INITIALIZE(Initialize)
        {
#if defined(DEBUG) || defined(_DEBUG)
            _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF);
            _CrtMemCheckpoint(&_startMemState);

            TypeManager::Instance();
            TypeManager::instance->AddSignature(AttributedFoo::TypeIdClass(), AttributedFoo::Signatures());
            TypeManager::instance->AddSignature(AttributedBar::TypeIdClass(), AttributedBar::CombinedSigs());
            TypeManager::instance->AddSignature(GameObject::TypeIdClass(), GameObject::AllSigs());
#endif
        }

        TEST_METHOD_CLEANUP(Cleanup)
        {
            TypeManager::instance->cleanup();
            FactoryManager<Scope>::Clear();
#if defined(DEBUG) || defined(_DEBUG)
            _CrtMemState endMemState, diffMemState;
            _CrtMemCheckpoint(&endMemState);
            if (_CrtMemDifference(&diffMemState, &_startMemState, &endMemState))
            {
                _CrtMemDumpStatistics(&diffMemState);
                Assert::Fail(L"Memory Leaks!");
            }
#endif
        }

        //TEST_METHOD(AddChild)
        //{
        //    // Create a parent GameObject
        //    GameObject parentGameObject;

        //    // Create child and grandchild GameObjects
        //    GameObject* childGameObject = new GameObject();
        //    GameObject* grandChildGameObject = new GameObject();

        //    // Add child to parent GameObject
        //    parentGameObject.addChild(childGameObject);
        //    size_t index = 0;

        //    // Assert that the child is found in the parent's children
        //    Assert::IsTrue(parentGameObject.FindContainedScope(childGameObject, index) == parentGameObject.Find("GameObject"));

        //    // Add grandchild to child GameObject
        //    childGameObject->addChild(grandChildGameObject);

        //    // Assert that the grandchild is found in the child's children
        //    Assert::AreEqual(childGameObject->FindContainedScope(grandChildGameObject, index), childGameObject->Find("GameObject"));

        //    // Assert that the grandchild is not found in the parent's children
        //    Assert::AreNotEqual(childGameObject->FindContainedScope(grandChildGameObject, index), parentGameObject.Find("GameObject"));

        //    // Assert child and grandchild relationships
        //    Assert::AreEqual(parentGameObject.getChild(0), childGameObject);
        //    Assert::AreEqual(childGameObject->getChild(0), grandChildGameObject);

        //    // Clean up
        //    delete childGameObject;
        //    delete grandChildGameObject;
        //}


        //TEST_METHOD(Update)
        //{
        //    // Create a parent GameObject
        //    GameObject Game;

        //    // Create child GameObjects
        //    GameObject* gameObj1 = new GameObject();
        //    GameObject* gameObj2 = new GameObject();
        //    GameObject* gameObj3 = new GameObject();

        //    // Add children to parent
        //    Game.addChild(gameObj1);
        //    Game.addChild(gameObj2);
        //    Game.addChild(gameObj3);

        //    // Call Update on parent GameObject
        //    Game.Update(100);

        //    // Clean up
        //    delete gameObj1;
        //    delete gameObj2;
        //    delete gameObj3;
        //}

        //TEST_METHOD(RemoveChild)
        //{
        //    // Create a parent GameObject
        //    GameObject parentGameObject;

        //    // Create child GameObjects
        //    GameObject* child1 = new GameObject();
        //    GameObject* child2 = new GameObject();
        //    GameObject* child3 = new GameObject();

        //    // Add children to parent
        //    parentGameObject.addChild(child1);
        //    parentGameObject.addChild(child2);
        //    parentGameObject.addChild(child3);

        //    // Assert initial order of children
        //    Assert::IsTrue(parentGameObject["GameObject"].GetScope(0)->As<GameObject>() == child1);

        //    // Remove children and assert new order
        //    parentGameObject.removeChild(0);
        //    Assert::IsTrue(parentGameObject["GameObject"].GetScope(0)->As<GameObject>() == child2);
        //    parentGameObject.removeChild(0);
        //    Assert::IsTrue(parentGameObject["GameObject"].GetScope(0)->As<GameObject>() == child3);
        //    parentGameObject.removeChild(0);

        //    // Clean up
        //    delete child1;
        //    delete child2;
        //    delete child3;
        //}


    private:
        inline static _CrtMemState _startMemState;
    };
}









