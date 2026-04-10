#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>

using namespace std;

// constants
const float TAX_RATE = 0.05;



// structure to store
struct MenuItem {
    int itemNo;
    string name;
    float price;
};


MenuItem* menuList = nullptr;
int itemCount = 0;

// Function to get data from file menulist.txt
void getData() {
    ifstream menuFile("menulist.txt", ios::in);

    if (!menuFile) {
        cout << "Error: menulist.txt file not found or could not be opened.\n";
        exit(1);
    }


    string line;
    while (getline(menuFile, line)) {
        if (!line.empty()) {
            itemCount++;
        }
    }


    menuList = new MenuItem[itemCount];


    menuFile.clear();
    menuFile.seekg(0, ios::beg);

    int i = 0;
    while (menuFile >> menuList[i].itemNo) {
        menuFile.ignore();
        getline(menuFile, menuList[i].name, '\t');
        menuFile >> menuList[i].price;
        i++;
    }

    menuFile.close();
}


// Function to display the menu
void showMenu() {
    cout << "\n********Welcome to Meal Hut*********\n";
    cout << "      Breakfast Billing System\n";
    cout << "Item No     Menu Item               Price\n";
    cout << "-----------------------------------------\n";

    for (int i = 0; i < itemCount; i++) {  // Use itemCount instead of ITEM_COUNT
        cout << setw(6) << menuList[i].itemNo << "     "
             << left << setw(20) << menuList[i].name << "  $"
             << right << fixed << setprecision(2) << menuList[i].price << endl;
    }

    cout << "-----------------------------------------\n";
}




// Function to calculate and print the check
void printCheck(int selectedItems[], int quantities[], int count) {
    float subtotal = 0.0;

    ofstream receiptFile("customerBills.txt", ios::app);

    if (!receiptFile) {
        cout << "Error opening file for writing!\n";
        return;
    }


    receiptFile << "\n********** Your Bill **********\n";
    receiptFile << "Item No     Menu Item               Quantity    Price   Total\n";
    receiptFile << "------------------------------------------------------------\n";

    cout << "\n********** Your Bill **********\n";
    cout << "Item No     Menu Item               Quantity    Price   Total\n";
    cout << "------------------------------------------------------------\n";

    for (int i = 0; i < count; i++) {
        for (int j = 0; j < itemCount; j++) {  // repeat through the dynamically allocated menu list
            if (selectedItems[i] == menuList[j].itemNo) {
                float totalPrice = quantities[i] * menuList[j].price;

                // Write item details to the file
                receiptFile << setw(6) << menuList[j].itemNo << "     "
                            << left << setw(20) << menuList[j].name
                            << right << setw(8) << quantities[i]
                            << right << setw(9) << "$" << fixed << setprecision(2) << menuList[j].price
                            << right << setw(6) << "$" << fixed << setprecision(2) << totalPrice << endl;

                cout << setw(6) << menuList[j].itemNo << "     "
                     << left << setw(20) << menuList[j].name
                     << right << setw(8) << quantities[i]
                     << right << setw(9) << "$" << fixed << setprecision(2) << menuList[j].price
                     << right << setw(6) << "$" << fixed << setprecision(2) << totalPrice << endl;
                subtotal += totalPrice;
            }
        }
    }

   // tax and total amount
    float tax = subtotal * TAX_RATE;
    float total = subtotal + tax;

    receiptFile << "------------------------------------------------------------\n";
    receiptFile << "Subtotal                         $"
                << fixed << setprecision(2) << subtotal << endl;
    receiptFile << "Tax                              $"
                << fixed << setprecision(2) << tax << endl;
    receiptFile << "Total Amount                     $"
                << fixed << setprecision(2) << total << endl;

    cout << "-----------------------------------------\n";
    cout << "Subtotal                         $" << fixed << setprecision(2) << subtotal << endl;
    cout << "Tax                              $" << fixed << setprecision(2) << tax << endl;
    cout << "Total Amount                     $" << fixed << setprecision(2) << total << endl;


    receiptFile.close();
    cout << "\nYour bill has been saved successfully.\n";
}






int main() {

    getData();

    int selectedItems[50];
    int quantities[50];
    int count = 0;
    int choice;
    bool exitProgram = false;

    while (!exitProgram) {

        cout << "\n******** Welcome This Is Meal Hut ********\n";
        cout << "\n1. Show Menu\n";
        cout << "2. Print Bill\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;


        switch (choice) {
            case 1:
                showMenu(); // Show menu items


while (true) {
    int itemNo;
    cout << "Enter item number (or -1 to finish): ";
    string input;
    cin >> input;

    try {
        // converting input from string to integer
        itemNo = stoi(input);

        if (itemNo == -1) {

            char editChoice;
            cout << "Do you want to edit your order? (y/n): ";
            cin >> editChoice;

            if (editChoice == 'y' || editChoice == 'Y') {
                // for removing items or change quantity
                while (true) {
                    int modifyChoice;
                    cout << "\n1. Remove an item\n";
                    cout << "2. Change item quantity\n";
                    cout << "Enter your choice: ";
                    cin >> modifyChoice;

                    if (modifyChoice == 1) {
                        // remove an item
                        int itemToRemove;
                        cout << "Enter the item number to remove: ";
                        cin >> itemToRemove;

                        for (int i = 0; i < count; i++) {
                            if (selectedItems[i] == itemToRemove) {
                                // shift items left to fill the gap
                                for (int j = i; j < count - 1; j++) {
                                    selectedItems[j] = selectedItems[j + 1];
                                    quantities[j] = quantities[j + 1];
                                }
                                count--; // Reduce item count
                                cout << "Item removed successfully.\n";
                                break;
                            }
                        }
                    } else if (modifyChoice == 2) {
                        // change the quantity of an item
                        int itemToChange;
                        cout << "Enter the item number to change quantity: ";
                        cin >> itemToChange;

                        for (int i = 0; i < count; i++) {
                            if (selectedItems[i] == itemToChange) {
                                cout << "Enter new quantity for " << menuList[i].name << ": ";
                                cin >> quantities[i];
                                cout << "Quantity updated successfully.\n";
                                break;
                            }
                        }
                    } else {
                        cout << "Invalid choice. Try again.\n";
                    }

                    // ask if the user wants to edit again?
                    cout << "\nDo you want to edit again? (y/n): ";
                    char continueEditing;
                    cin >> continueEditing;
                    if (continueEditing == 'n' || continueEditing == 'N') {
                        break;
                    }
                }
            }
            break; // exit loop
        } else if (itemNo < -1) {
            cout << "Invalid input! Please enter a valid positive item number or -1 to finish.\n";
        } else {
            // Validate the selected item
            bool validItem = false;
            for (int i = 0; i < itemCount; i++) {
                if (menuList[i].itemNo == itemNo) {
                    selectedItems[count] = itemNo;
                    cout << "Enter quantity for " << menuList[i].name << ": ";
                    cin >> input;
                    try {
                        // converting input from string to integer
                        int quantity = stoi(input);
                        if (quantity <= 0) {
                            throw invalid_argument("Quantity must be a positive number.");
                        }
                        quantities[count] = quantity;
                        count++;
                        validItem = true;
                        break;
                    } catch (const invalid_argument&) {
                        cout << "Invalid quantity. Please enter a positive number.\n";
                    }
                    break;
                }
            }

            if (!validItem) {
                cout << "Invalid item number. Please select a valid item.\n";
            }
        }
    } catch (const invalid_argument&) {
        cout << "Invalid input! Please enter a valid item number.\n";
    }
}

                break;


            case 2:
                if (count > 0) {
                    printCheck(selectedItems, quantities, count);  // print the bill
                } else {
                    cout << "No items selected. Please select items first.\n";
                }
                break;

            case 3:
                cout << "Exiting the program...\n";
                exitProgram = true;
                break;

            default:
                cout << "Invalid choice! Please try again.\n";
        }
    }

    return 0;
}
