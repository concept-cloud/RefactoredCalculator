#include "pch.h"
#include "CppUnitTest.h"
#include "../SWE_App/CalculatorProcessor.h"
#include "../SWE_App/CalculatorProcessor.cpp"


static wxInitializer wxInit;

namespace Microsoft {
	namespace VisualStudio {
		namespace CppUnitTestFramework {
			template<> inline std::wstring ToString<wxString>(const wxString& v) { return v.ToStdWstring(); }
		} // with correct wxWidgets installed I was able to take all the casting out of the methods below and this method worked.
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
		TEST_METHOD(Addition)
		{
			wxString expected = "3";
			wxString test = "1 + 2";
			wxString result = TestThis.Calculate(test);
			Assert::AreEqual(expected, result);
		}

		TEST_METHOD(Subtraction)
		{
			wxString expected = "3";
			wxString test = "5 - 2";
			wxString result = TestThis.Calculate(test);
			Assert::AreEqual(expected, result);
		}
		TEST_METHOD(Multiplication)
		{
			wxString expected = "10";
			wxString test = "5 * 2";
			wxString result = TestThis.Calculate(test);
			Assert::AreEqual(expected, result);
		}
		TEST_METHOD(Division)
		{
			wxString expected = "10";
			wxString test = "20 / 2";
			wxString result = TestThis.Calculate(test);
			Assert::AreEqual(expected, result);
		}
		TEST_METHOD(Modulus)
		{
			wxString expected = "3";
			wxString test = "7 % 4";
			wxString result = TestThis.Calculate(test);
			Assert::AreEqual(expected, result);
		}
		TEST_METHOD(Parentheses)
		{
			wxString expected = "20";
			wxString test = "( 2 + 3 ) * 4";
			wxString result = TestThis.Calculate(test);
			Assert::AreEqual(expected, result);
		}
		TEST_METHOD(ERRORTooFewOperands)
		{
			wxString expected = "Error";
			wxString test = "+ 3";
			wxString result = TestThis.Calculate(test);
			Assert::AreEqual(expected, result);
		}
		TEST_METHOD(ERRORDivideByZero)
		{
			wxString expected = "Error - divide by zero";
			wxString test = "5 / 0";
			wxString result = TestThis.Calculate(test);
			Assert::AreEqual(expected, result);
		}
		TEST_METHOD(OrderOfOperationgMbeforeAdd)
		{
			wxString expected = "14";
			wxString test = "2 + 3 * 4";
			wxString result = TestThis.Calculate(test);
			Assert::AreEqual(expected, result);
		}

		TEST_METHOD(OrderOfOperationsLtoR)
		{
			wxString expected = "4";
			wxString test = "8 / 4 * 2";
			wxString result = TestThis.Calculate(test);
			Assert::AreEqual(expected, result);
		}

	};
}