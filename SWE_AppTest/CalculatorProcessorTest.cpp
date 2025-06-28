#include "pch.h"
#include "CppUnitTest.h"
#include "../SWE_App/CalculatorProcessor.h"
#include "../SWE_App/CalculatorProcessor.cpp"


static wxInitializer wxInit;

namespace Microsoft {
	namespace VisualStudio {
		namespace CppUnitTestFramework {
			template<> inline std::wstring ToString<wxString>(const wxString& v) { return v.ToStdWstring(); }
		}
	}
}

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace CalculatorProcessorTests
{

	TEST_CLASS(CalculatorProcessorTests)
	{
	public:

		CalculatorProcessor& TestThis = CalculatorProcessor::GetInstance();
		TEST_METHOD(SanityCheck)
		{
			Assert::AreEqual(true, true);
		}
		TEST_METHOD(Adition)
		{
			std::wstring expected = L"3";
			wxString test = "1 + 2";

			std::wstring result = TestThis.Calculate(test).ToStdWstring();

			Assert::AreEqual(expected, result);
		}

		TEST_METHOD(Subtraction)
		{
			std::wstring expected = L"3";
			wxString test = "5 - 2";

			std::wstring result = TestThis.Calculate(test).ToStdWstring();

			Assert::AreEqual(expected, result);
		}
		TEST_METHOD(Multiplication)
		{
			std::wstring expected = L"10";
			wxString test = "5 * 2";

			std::wstring result = TestThis.Calculate(test).ToStdWstring();

			Assert::AreEqual(expected, result);
		}
		TEST_METHOD(Division)
		{
			std::wstring expected = L"10";
			wxString test = "20 / 2";

			std::wstring result = TestThis.Calculate(test).ToStdWstring();

			Assert::AreEqual(expected, result);
		}
		TEST_METHOD(Modulus)
		{
			std::wstring expected = L"3";
			wxString test = "7 % 4";

			std::wstring result = TestThis.Calculate(test).ToStdWstring();

			Assert::AreEqual(expected, result);
		}
		TEST_METHOD(Parentheses)
		{
			std::wstring expected = L"20";
			wxString test = "( 2 + 3 ) * 4";

			std::wstring result = TestThis.Calculate(test).ToStdWstring();

			Assert::AreEqual(expected, result);
		}
		TEST_METHOD(ERRORTooFewOperands)
		{
			std::wstring expected = L"Error";
			wxString test = "+ 3";

			std::wstring result = TestThis.Calculate(test).ToStdWstring();

			Assert::AreEqual(expected, result);
		}
		TEST_METHOD(ERRORDivideByZero)
		{
			std::wstring expected = L"Error - divide by zero";
			wxString test = "5 / 0";

			std::wstring result = TestThis.Calculate(test).ToStdWstring();

			Assert::AreEqual(expected, result);
		}
		TEST_METHOD(OrderOfOperationgMbeforeAdd)
		{
			std::wstring expected = L"14";
			wxString test = "2 + 3 * 4";

			std::wstring result = TestThis.Calculate(test).ToStdWstring();

			Assert::AreEqual(expected, result);
		}

		TEST_METHOD(OrderOfOperationsLtoR)
		{
			std::wstring expected = L"4";
			wxString test = "8 / 4 * 2";

			std::wstring result = TestThis.Calculate(test).ToStdWstring();

			Assert::AreEqual(expected, result);
		}

	};
}