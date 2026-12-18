#include "pch.h"
#include "CppUnitTest.h"
#include "C:\Users\nanni\source\repos\function-calculator\lab2ustymenko.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTests
{
    // Тестування обчислення функції
    TEST_CLASS(calculate_Tests)
    {
    public:

        TEST_METHOD(calculate_getMinus4and2_5point5returned)
        {
            double expected = 5.5;
            double actual = calculate(-4, 2);

            Assert::AreEqual(expected, actual, 0.0001);
        }

        TEST_METHOD(calculate_getMinus3and2_34returned)
        {
            double expected = 34;
            double actual = calculate(-3, 2);

            Assert::AreEqual(expected, actual, 0.0001);
        }

        TEST_METHOD(calculate_get0and2_34returned)
        {
            double expected = 34;
            double actual = calculate(0, 2);

            Assert::AreEqual(expected, actual, 0.0001);
        }
    };

    // Тестування параметра n
    TEST_CLASS(checkValidParams_Tests)
    {
    public:

        TEST_METHOD(checkValidParams_get5_exceptionNotThrown)
        {
            try
            {
                checkValidParams(5);
            }
            catch (...)
            {
                Assert::Fail();
            }
        }

        TEST_METHOD(checkValidParams_get1_exceptionThrown)
        {
            Assert::ExpectException<std::invalid_argument>([]
                {
                    checkValidParams(1);
                });
        }

        TEST_METHOD(checkValidParams_get101_exceptionThrown)
        {
            Assert::ExpectException<std::invalid_argument>([]
                {
                    checkValidParams(101);
                });
        }

        TEST_METHOD(checkValidParams_get2point5_exceptionThrown)
        {
            Assert::ExpectException<std::invalid_argument>([]
                {
                    checkValidParams(2.5);
                });
        }
    };

    // Тестування правильності введення
    TEST_CLASS(checkValidInput_Tests)
    {
    public:

        TEST_METHOD(checkValidInput_get10_10returned)
        {
            double actual = checkValidInput("10");

            Assert::AreEqual(10.0, actual, 0.0001);
        }

        TEST_METHOD(checkValidInput_getABC_exceptionThrown)
        {
            Assert::ExpectException<std::invalid_argument>([]
                {
                    checkValidInput("abc");
                });
        }

        TEST_METHOD(checkValidInput_get5abc_exceptionThrown)
        {
            Assert::ExpectException<std::invalid_argument>([]
                {
                    checkValidInput("5abc");
                });
        }
    };

    // Тестування меж діапазону
    TEST_CLASS(checkRange_Tests)
    {
    public:

        TEST_METHOD(checkRange_get1and5_exceptionNotThrown)
        {
            try
            {
                checkRange(1, 5);
            }
            catch (...)
            {
                Assert::Fail();
            }
        }

        TEST_METHOD(checkRange_get5and1_exceptionThrown)
        {
            Assert::ExpectException<std::invalid_argument>([]
                {
                    checkRange(5, 1);
                });
        }
    };

    // Тестування кроку
    TEST_CLASS(checkStep_Tests)
    {
    public:

        TEST_METHOD(checkStep_get0and10and2_5returned)
        {
            int actual = checkStep(0, 10, 2);

            Assert::AreEqual(5, actual);
        }

        TEST_METHOD(checkStep_getZero_exceptionThrown)
        {
            Assert::ExpectException<std::invalid_argument>([]
                {
                    checkStep(0, 10, 0);
                });
        }

        TEST_METHOD(checkStep_getNegative_exceptionThrown)
        {
            Assert::ExpectException<std::invalid_argument>([]
                {
                    checkStep(0, 10, -1);
                });
        }

        TEST_METHOD(checkStep_tooManyRows_exceptionThrown)
        {
            Assert::ExpectException<std::invalid_argument>([]
                {
                    checkStep(0, 1000, 1);
                });
        }
    };
}