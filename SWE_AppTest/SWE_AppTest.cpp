
#include "pch.h"
#include "CppUnitTest.h"


using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace SWEAppTest
{
	TEST_CLASS(SWEAppTest)
	{
	public:
		
		TEST_METHOD(SanityCheck)
		{
			Assert::AreEqual(true, true);
		}
	};
}
