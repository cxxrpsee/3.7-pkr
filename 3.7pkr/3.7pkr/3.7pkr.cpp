#include <iostream>
#include <fstream>
#include <windows.h>
using namespace std;

struct Node
{
    int data;
    Node* next;
};

void InitList(Node*& head)
{
    head = nullptr;
}

void AddToEnd(Node*& head, int value)
{
    Node* newNode = new Node;
    newNode->data = value;
    newNode->next = nullptr;

    if (head == nullptr)
    {
        head = newNode;
    }
    else
    {
        Node* temp = head;
        while (temp->next != nullptr)
        {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

void PrintList(Node* head)
{
    if (head == nullptr)
    {
        cout << "The list is empty." << endl;
        return;
    }

    Node* temp = head;
    while (temp != nullptr)
    {
        cout << temp->data << " ";
        temp = temp->next;
    }
    cout << endl;
}

void CreateListFromKeyboard(Node*& head, int n)
{
    int value;
    for (int i = 0; i < n; i++)
    {
        cout << "Enter element #" << i + 1 << ": ";
        cin >> value;
        AddToEnd(head, value);
    }
}

bool CreateListFromFile(Node*& head, const char* filename)
{
    ifstream fin(filename);

    if (!fin.is_open())
    {
        return false;
    }

    int value;
    while (fin >> value)
    {
        AddToEnd(head, value);
    }

    fin.close();
    return true;
}

Node* MergeAlternate(Node* head1, Node* head2)
{
    Node* result = nullptr;
    Node* p1 = head1;
    Node* p2 = head2;

    while (p1 != nullptr || p2 != nullptr)
    {
        if (p1 != nullptr)
        {
            AddToEnd(result, p1->data);
            p1 = p1->next;
        }

        if (p2 != nullptr)
        {
            AddToEnd(result, p2->data);
            p2 = p2->next;
        }
    }

    return result;
}

int GetLength(Node* head)
{
    int count = 0;
    Node* temp = head;

    while (temp != nullptr)
    {
        count++;
        temp = temp->next;
    }

    return count;
}

bool GetMiddleElement(Node* head, int& middleValue, int& middlePosition)
{
    int length = GetLength(head);

    if (length == 0)
    {
        return false;
    }

    middlePosition = length / 2 + 1;

    Node* temp = head;
    for (int i = 1; i < middlePosition; i++)
    {
        temp = temp->next;
    }

    middleValue = temp->data;
    return true;
}

void DeleteList(Node*& head)
{
    while (head != nullptr)
    {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    const char* file1 = "C:\\Users\\Артём\\source\\repos\\3.7pkr\\list1.txt";
    const char* file2 = "C:\\Users\\Артём\\source\\repos\\3.7pkr\\list2.txt";

    Node* list1;
    Node* list2;
    Node* result;

    InitList(list1);
    InitList(list2);
    InitList(result);

    int choice;
    cout << "How to read the lists?" << endl;
    cout << "1 - from keyboard" << endl;
    cout << "2 - from file" << endl;
    cout << "Your choice: ";
    cin >> choice;

    if (choice == 1)
    {
        int n1, n2;

        cout << "Enter the number of elements in the first list: ";
        cin >> n1;
        CreateListFromKeyboard(list1, n1);

        cout << "Enter the number of elements in the second list: ";
        cin >> n2;
        CreateListFromKeyboard(list2, n2);
    }
    else if (choice == 2)
    {
        if (!CreateListFromFile(list1, file1))
        {
            cout << "Failed to open file list1.txt" << endl;
            return 1;
        }

        if (!CreateListFromFile(list2, file2))
        {
            cout << "Failed to open file list2.txt" << endl;
            DeleteList(list1);
            return 1;
        }
    }
    else
    {
        cout << "Invalid choice." << endl;
        return 1;
    }

    cout << endl << "First list: ";
    PrintList(list1);

    cout << "Second list: ";
    PrintList(list2);

    result = MergeAlternate(list1, list2);

    cout << "Resulting list: ";
    PrintList(result);

    int length = GetLength(result);
    cout << "Length of the resulting list: " << length << endl;

    int middleValue;
    int middlePosition;

    if (GetMiddleElement(result, middleValue, middlePosition))
    {
        cout << "Middle element: " << middleValue << endl;
        cout << "Its position number: " << middlePosition << endl;
    }
    else
    {
        cout << "The list is empty, there is no middle element." << endl;
    }

    DeleteList(list1);
    DeleteList(list2);
    DeleteList(result);

    return 0;
}