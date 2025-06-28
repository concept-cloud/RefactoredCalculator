#include "pch.h"
#include "CppUnitTest.h"
#include "../SWE_App/CalculatorProcessor.h"
#include <wx/init.h>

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
        TEST_METHOD(Addition)
        {
            auto& cpu = CalculatorProcessor::GetInstance();

            wxString expr = "1 + 2";
            wxString expected = "3";
            wxString actual = cpu.Calculate(expr);

            Assert::AreEqual(expected, actual);
        }
    };
}
