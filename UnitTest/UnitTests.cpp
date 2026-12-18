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
    // Допоміжний клас для імітації введення та виведення
    class ConsoleTest
    {
    public:
        std::istringstream input;
        std::ostringstream output;

        std::streambuf* oldInput;
        std::streambuf* oldOutput;

        int oldLanguage;

        ConsoleTest(const std::string& data)
            : input(data)
        {
            oldLanguage = language;
            language = 2;

            oldInput = std::cin.rdbuf(input.rdbuf());
            oldOutput = std::cout.rdbuf(output.rdbuf());
        }

        ~ConsoleTest()
        {
            std::cin.rdbuf(oldInput);
            std::cout.rdbuf(oldOutput);

            language = oldLanguage;
        }
    };

    // Перевірка вибору повідомлення
    TEST_CLASS(message_Tests)
    {
    public:

        TEST_METHOD(message_getLanguage2_EnglishReturned)
        {
            ConsoleTest console("");

            std::string actual = message("UA", "EN");

            Assert::IsTrue(actual == "EN");
        }

        TEST_METHOD(message_getLanguage1_UkrainianReturned)
        {
            ConsoleTest console("");

            language = 1;

            std::string actual = message("UA", "EN");

            Assert::IsTrue(actual == "UA");
        }
    };

    // Перевірка заголовка
    TEST_CLASS(showTitle_Tests)
    {
    public:

        TEST_METHOD(showTitle_getTitle_TitleDisplayed)
        {
            ConsoleTest console("");

            showTitle("UA", "WELCOME");

            Assert::IsTrue(
                console.output.str().find("WELCOME")
                != std::string::npos);
        }
    };

    // Перевірка формули
    TEST_CLASS(showFormula_Tests)
    {
    public:

        TEST_METHOD(showFormula_noArguments_FormulaDisplayed)
        {
            ConsoleTest console("");

            showFormula();

            Assert::IsTrue(
                console.output.str().find("SUM")
                != std::string::npos);

            Assert::IsTrue(
                console.output.str().find("PROD")
                != std::string::npos);
        }
    };

    // Перевірка довідки
    TEST_CLASS(showHelp_Tests)
    {
    public:

        TEST_METHOD(showHelp_noArguments_HelpDisplayed)
        {
            ConsoleTest console("");

            showHelp();

            Assert::IsTrue(
                console.output.str().find("HELP AND CONSTRAINTS")
                != std::string::npos);
        }
    };

    // Перевірка головного меню
    TEST_CLASS(showMenu_Tests)
    {
    public:

        TEST_METHOD(showMenu_get1_1returned)
        {
            ConsoleTest console("1\n");

            int actual = showMenu();

            Assert::AreEqual(1, actual);
        }

        TEST_METHOD(showMenu_get0_0returned)
        {
            ConsoleTest console("0\n");

            int actual = showMenu();

            Assert::AreEqual(0, actual);
        }
    };

    // Перевірка вибору мови
    TEST_CLASS(chooseLanguage_Tests)
    {
    public:

        TEST_METHOD(chooseLanguage_get1_UkrainianSelected)
        {
            ConsoleTest console("1\n");

            chooseLanguage();

            Assert::AreEqual(1, language);
        }
    };

    // Перевірка введення числа
    TEST_CLASS(readNumber_Tests)
    {
    public:

        TEST_METHOD(readNumber_get15_15returned)
        {
            ConsoleTest console("15\n");

            double actual = readNumber("Enter number: ");

            Assert::AreEqual(15.0, actual, 0.0001);
        }

        TEST_METHOD(readNumber_getABCand5_5returned)
        {
            ConsoleTest console("abc\n5\n");

            double actual = readNumber("Enter number: ");

            Assert::AreEqual(5.0, actual, 0.0001);
        }
    };

    // Перевірка введення рядка
    TEST_CLASS(readLine_Tests)
    {
    public:

        TEST_METHOD(readLine_getHello_HelloReturned)
        {
            ConsoleTest console("Hello\n");

            std::string actual = readLine();

            Assert::IsTrue(actual == "Hello");
        }
    };

    // Перевірка введення параметрів
    TEST_CLASS(readInput_Tests)
    {
    public:

        TEST_METHOD(readInput_getValidData_CorrectValues)
        {
            ConsoleTest console("-4\n-2\n1\n2\n");

            double startX, endX, step;
            int n;

            readInput(startX, endX, step, n);

            Assert::AreEqual(-4.0, startX, 0.0001);
            Assert::AreEqual(-2.0, endX, 0.0001);
            Assert::AreEqual(1.0, step, 0.0001);
            Assert::AreEqual(2, n);
        }
    };

    // Перевірка таблиці результатів
    TEST_CLASS(printTable_Tests)
    {
    public:

        TEST_METHOD(printTable_getValidData_ResultsDisplayed)
        {
            ConsoleTest console("");

            printTable(-4, -2, 1, 2);

            Assert::IsTrue(
                console.output.str().find("5.5")
                != std::string::npos);

            Assert::IsTrue(
                console.output.str().find("34")
                != std::string::npos);
        }
    };

    // Перевірка натискання Enter
    TEST_CLASS(waitForEnter_Tests)
    {
    public:

        TEST_METHOD(waitForEnter_getEnter_MessageDisplayed)
        {
            ConsoleTest console("\n");

            waitForEnter();

            Assert::IsTrue(
                console.output.str().find("Press Enter")
                != std::string::npos);
        }
    };


}
