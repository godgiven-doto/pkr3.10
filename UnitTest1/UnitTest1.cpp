#include "pch.h"
#include "CppUnitTest.h"
#include "../pkr3.10/pkr3.10.cpp"


using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace TreeTests
{
    TEST_CLASS(LabTests)
    {
    public:
        TEST_METHOD(TestSearch)
        {
            Node* root = new Node(10);
            root->left = new Node(5);
            root->right = new Node(15);

            Assert::IsNotNull(findNode(root, 5));
            Assert::IsNull(findNode(root, 99));
        }

        TEST_METHOD(TestRebalancing)
        {
            Node* root = new Node(1);
            root->left = new Node(2);
            root->left->left = new Node(3); 

            root = rebalanceTree(root);

            Assert::IsNotNull(root);
            Assert::AreEqual(2, root->data); 
        }

        TEST_METHOD(TestInsert)
        {
            Node* root = nullptr;
            root = insertUnbalanced(root, 100);
            Assert::AreEqual(100, root->data);

            root = insertUnbalanced(root, 200);
            Assert::AreEqual(200, root->left->data);
        }
    };
}