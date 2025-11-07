#include <iostream>
#include <string>
#include "login.cpp"
#include "admin(Interface).cpp"
#include "buyer(Interface).cpp"
#include "stock.cpp"

class systemHome {
private:
    Login login;
    Stock stock;
    AdminInterface adminInterface;
    BuyerInterface buyerInterface;

public:
    systemHome() : adminInterface(stock), buyerInterface(stock) {
        stock.loadStockArray();
    }

    ~systemHome() {
        stock.writeFileStock();
    }

    void displayMenu() {
        std::cout << "Welcome to the System Home" << std::endl;
        std::cout << "Please choose an option:" << std::endl;
        std::cout << "1. Login as Admin" << std::endl;
        std::cout << "2. Login as Buyer" << std::endl;
        std::cout << "Enter your choice (1 or 2): ";
    }

    void handleChoice(int choice) {
        if (choice == 1) {
            if (login.adminLogin()) {
                adminInterface.run();
            }
        } else if (choice == 2) {
            if (login.buyerLogin()) {
                buyerInterface.run();
            }
        } else {
            std::cout << "Invalid choice. Please try again." << std::endl;
        }
    }
};

int main() {
    systemHome home;
    int choice;

    do {
        home.displayMenu();
        std::cin >> choice;
        home.handleChoice(choice);
    } while (choice != 1 && choice != 2);

    return 0;
}
