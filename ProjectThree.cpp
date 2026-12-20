#include <iostream>
#include <string>
#include <fstream>

using namespace std;

class ItemNode
{
public:
    ItemNode(string name, int amount);
    void InsertAfter(ItemNode *newItemNode);
    ItemNode *GetNext();
    string GetItemName();
    int GetItemQuantity();
    void IncreaseCount();

private:
    string itemName;
    int quantity;
    ItemNode *nextNodePtr;
};

ItemNode::ItemNode(string name, int amount)
{
    itemName = name;
    quantity = amount;
    nextNodePtr = nullptr;
}

void ItemNode::InsertAfter(ItemNode *newNode)
{
    nextNodePtr = newNode;
}

ItemNode *ItemNode::GetNext()
{
    return nextNodePtr;
}

string ItemNode::GetItemName()
{
    return itemName;
}
int ItemNode::GetItemQuantity()
{
    return quantity;
}

void ItemNode::IncreaseCount()
{
    quantity += 1;
}

ItemNode *MenuOptionHelper(ifstream &listFile)
{
    ItemNode *head = nullptr; // the list starts empty so we point to nothing
    string item;
    listFile.clear();
    listFile.seekg(0);

    // Iterates through the file until it reaches the end
    while (listFile >> item)
    {

        bool found = false;       // Is the item found in the existing nodes
        ItemNode *current = head; // Current starts with null pointer then will point to next nodes

        // While the current node is not nullpointer / the list is NOT empty
        while (current != nullptr)
        {
            // If the current node's getItem is the same as the file item
            if (current->GetItemName() == item)
            {
                found = true;
                break;
            }
            // Moves current to the next node
            current = current->GetNext();
        }

        // If the item was found in the list of nodes increase the quanity associated with node
        if (found)
        {
            current->IncreaseCount();
        }
        // If the item was not found, the node with the name of the current item was not found
        // A new node with the associated name should be created
        else
        {
            // New item node for new item, there is at the start one count (as it's found in the list one time at first)
            ItemNode *newNode = new ItemNode(item, 1);

            // Head will point to the first created object the first node
            if (head == nullptr)
            {
                // If the list is empty, this is the first node to be added. Head will not be nullpointer for next item in the file
                head = newNode;
            }
            else
            {
                // Start at the front of the list last will eventually contain the last item
                ItemNode *last = head;

                // Iterate though until last does not have a sucessor node / next node
                while (last->GetNext() != nullptr)
                {
                    // Go to the next node as long as it has a next node. Does not run once we reach end of the nodes
                    last = last->GetNext();
                }
                // Once reaching the end of the nodes, insert a new node "newNode" and have last point to that. Sets nextNodePtr to new node to connect it
                last->InsertAfter(newNode);
            }
        }
    }
    return head;
}

void MenuOptionTwo(ifstream &listFile)
{
    ItemNode *head = MenuOptionHelper(listFile);

    // Section to go through the list of ItemNodes
    ItemNode *currNode = head;
    while (currNode != nullptr)
    {
        cout << currNode->GetItemName() << " " << currNode->GetItemQuantity() << endl;
        currNode = currNode->GetNext();
    }
}

void MenuOptionThree(ifstream &listFile)
{
    ItemNode *head = MenuOptionHelper(listFile);
    ItemNode *currNode = head;
    while (currNode != nullptr)
    {
        cout << currNode->GetItemName() << " ";
        for (int index = 0; index < currNode->GetItemQuantity(); index++)
        {
            cout << "*";
        }
        cout << endl;
        currNode = currNode->GetNext();
    }
}

// This is the functionality code for the first menu option
void MenuOptionOne(ifstream &listFile)
{
    string itemSelection = "";
    string item = "";
    int frequency = 0;
    listFile.clear();  // Clears errors saying it has reached the end (if menu option 1 selected multiple times)
    listFile.seekg(0); // Returns to the start of the file
    cout << "Enter the item: " << endl;
    cin >> itemSelection;

    getline(listFile, item);
    while (!listFile.fail())
    {
        if (item == itemSelection)
        {
            frequency += 1;
        }
        getline(listFile, item);
    }
    cout << "That item is found " << frequency << " times." << endl;
}

int backFileCreation(ifstream &listFile)
{
    ofstream outFS; // Output file stream

    // Open file
    outFS.open("frequency.dat");
    if (!outFS.is_open())
    {
        cout << "Could not create and open frequency.dat" << endl;
        return 1;
    }

    ItemNode *head = MenuOptionHelper(listFile);

    ItemNode *currNode = head;
    while (currNode != nullptr)
    {
        outFS << currNode->GetItemName() << " " << currNode->GetItemQuantity() << endl;
        currNode = currNode->GetNext();
    }

    return 0;
}

int main()
{
    // Opens the file. Error if can't open file
    ifstream listFile;
    listFile.open("CS210_Project_Three_Input_File.txt");

    int fileCreationInt = backFileCreation(listFile);
    if (fileCreationInt == 1)
    {
        return 1;
    }
    // Declares values needed for program
    string itemSelection = "";
    int menuOption = 0;

    // First checks the file is opened, if not display it can't be opened
    if (!listFile.is_open())
    {
        cout << "Could not open CS210_Project_Three_Input_File.txt." << endl;
    }
    // The file is open.
    else
    {
        // Menu options go to 4, 4 is the only condition to quit the program.
        while (menuOption != 4)
        {
            // Displays menu options
            cout << endl
                 << "MENU OPTIONS" << endl;
            cout << "1. Search frequency of item" << endl;
            cout << "2. Print purchase list" << endl;
            cout << "3. Print frequency list histogram" << endl;
            cout << "4. Exit program." << endl;

            // get selection for menuoption
            cin >> menuOption;

            // If statements for menu options. Lets the user know the program will quit when selecting 4
            if (menuOption == 1)
            {
                MenuOptionOne(listFile);
            }
            else if (menuOption == 2)
            {
                MenuOptionTwo(listFile);
            }
            else if (menuOption == 3)
            {
                MenuOptionThree(listFile);
            }
            else if (menuOption == 4)
            {
                cout << "Exiting program." << endl;
            }
        }
    }

    // Closes file at end of program, no data leak.
    listFile.close();
    return 0;
}