#include <iostream>
#include <string>
#include <fstream>

using namespace std;

class Account {
public:
    string current_username;

    void create_account() {
        string username, password;
        cout << "\n--- CREATE ACCOUNT ---\n";
        cout << "Enter new username: ";
        cin >> username;
        cout << "Enter new password: ";
        cin >> password;

        ofstream db("users_database.txt", ios::app);
        db << username << " " << password << "\n";
        db.close();

        string userFilename = username + ".txt";
        ofstream userFile(userFilename);
        userFile.close();

        cout << "> Account created successfully!\n";
    }

    bool sign_in() {
        string username, password;
        cout << "\n--- SIGN IN ---\n";
        cout << "Enter username: ";
        cin >> username;
        cout << "Enter password: ";
        cin >> password;

        ifstream db("users_database.txt");
        string dbUser, dbPass;
        bool isFound = false;

        while (db >> dbUser >> dbPass) {
            if (dbUser == username && dbPass == password) {
                isFound = true;
                current_username = username;
                break;
            }
        }
        db.close();

        if (isFound) {
            cout << "> Login successful!\n";
            return true;
        } else {
            cout << "> Invalid username or password.\n";
            return false;
        }
    }
};

int main() {
    Account userAcc;
    bool isLoggedIn = false;
    int initialChoice;

    cout << "=== WELCOME ===\n";
    cout << "1. Sign In\n";
    cout << "2. Create Account\n";
    cout << "Choice: ";
    cin >> initialChoice;

    if (initialChoice == 2) {
        userAcc.create_account();
        cout << "Please sign in to continue.\n";
        isLoggedIn = userAcc.sign_in();
    } else {
        isLoggedIn = userAcc.sign_in();
    }

    if (!isLoggedIn) {
        return 0; 
    }

    string cart_file = userAcc.current_username + "_cart.txt";
    int menuChoice = 1;

    while (menuChoice != 3) {
        if (menuChoice == 1) {
            cout << "\n--- FOOD MENU ---\n";
            ifstream menu_in("menu.txt");
            string foodName;
            int foodPrice;
            int itemNum = 1;
            
            while (menu_in >> foodName >> foodPrice) {
                cout << itemNum << ". " << foodName << " - Rs." << foodPrice << "\n";
                itemNum++;
            }
            menu_in.close();

            int selectedNum, quantity;
            cout << "\nEnter food item number: ";
            cin >> selectedNum;
            cout << "Enter quantity: ";
            cin >> quantity;

            menu_in.open("menu.txt");
            string selectedName;
            int selectedPrice = 0;
            itemNum = 1;

            while (menu_in >> foodName >> foodPrice) {
                if (itemNum == selectedNum) {
                    selectedName = foodName;
                    selectedPrice = foodPrice;
                    break;
                }
                itemNum++;
            }
            menu_in.close();

            ofstream cart_out(cart_file, ios::app);
            cart_out << selectedName << " " << selectedPrice << " " << quantity << "\n";
            cart_out.close();
            
            cout << "> Added " << quantity << " " << selectedName << "(s) to your cart!\n";
        }
        else if (menuChoice == 2) {
            cout << "\n--- YOUR CART ---\n";
            ifstream cart_in(cart_file);
            string cName;
            int cPrice, cQty;
            int grandTotal = 0;

            if (!cart_in.is_open()) {
                cout << "Your cart is empty.\n";
            } else {
                while (cart_in >> cName >> cPrice >> cQty) {
                    int totalCost = cPrice * cQty;
                    cout << "- " << cName << " x" << cQty << " (Rs." << totalCost << ")\n";
                    grandTotal += totalCost;
                }
                cart_in.close();
                cout << "-----------------------\n";
                cout << "Grand Total: Rs." << grandTotal << "\n";
            }
        }

        cout << "\n1. Add to cart\n2. View cart\n3. Finish\nChoice: ";
        cin >> menuChoice;
    }

    cout << "\n> Thank you for your order! It is being prepared.\n";
    
    ofstream delete_cart(cart_file, ios::trunc);
    delete_cart.close();
    
    cout << "> Temporary cart file has been cleared.\n";

    return 0;
}