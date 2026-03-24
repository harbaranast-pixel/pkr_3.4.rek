#include "pch.h"
#include "CppUnitTest.h"
#include "../pkr_3.4rek/Source.cpp"


using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest34
{
	TEST_CLASS(UnitTest34)
	{
	public:

		TEST_METHOD(TestMethod1)
		{
			Elem* head = nullptr;
			append(head, 1);
			append(head, 2);
			append(head, 3);
			append(head, 4);

			bool result = SameElem(head);

			Assert::IsFalse(result, L"У списку (1, 2, 3, 4) немає дублікатів.");

			clearListCircular(head);
		}
		TEST_METHOD(TestSameElem_WithDuplicates)
		{
			Elem* head = nullptr;
			append(head, 1);
			append(head, 2);
			append(head, 3);
			append(head, 2);

			bool result = SameElem(head);

			Assert::IsTrue(result, L"У списку (1, 2, 3, 2) є дублікат числа 2.");

			clearListCircular(head);
		}
	};
}
