#include "pch.h"
#include "CppUnitTest.h"
#include "../3.7pkr/3.7pkr.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest37
{
    TEST_CLASS(UnitTest37)
    {
    public:

        TEST_METHOD(TestGetLength)
        {
            Node* head;
            InitList(head);

            AddToEnd(head, 10);
            AddToEnd(head, 20);
            AddToEnd(head, 30);

            int length = GetLength(head);

            Assert::AreEqual(3, length);

            DeleteList(head);
        }
    };
}