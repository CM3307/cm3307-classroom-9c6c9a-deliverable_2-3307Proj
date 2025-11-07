#include <iostream>
#include <string>
#include "stock.cpp"

class AdminInterface {
private:
    Stock& stock;  // Reference to shared stock

public:
    AdminInterface(Stock& sharedStock) : stock(sharedStock) {}
    void checkStock() {
        std::cout << "Checking stock..." << std::endl;
        stock.loadStockArray();
        auto stockArray = stock.getStockArray();
        if (stockArray.empty()) {
            std::cout << "No games in stock." << std::endl;
            return;
        }
        std::cout << "Current Stock:" << std::endl;
        for (const auto& game : stockArray) {
            if (game.size() == 4) {
                std::cout << "Name: " << game[0] << ", Price: " << game[1] << ", Genre: " << game[2] << ", Stock: " << game[3] << std::endl;
            }
        }
    }

    void reStock() {
        std::cout << "Restocking...." << std::endl;
        stock.loadStockArray();
        stock.reStockAll();
        stock.writeFileStock();
    }

    void addNewStock() {
        std::cout << "Adding new stock..." << std::endl;
        std::string title, genre;
        double price;
        int stockValue;
        std::cout << "Enter game title: ";
        std::cin.ignore();
        std::getline(std::cin, title);
        std::cout << "Enter game price: ";
        std::cin >> price;
        std::cout << "Enter game genre: ";
        std::cin.ignore();
        std::getline(std::cin, genre);
        std::cout << "Enter stock value: ";
        std::cin >> stockValue;

        stock.loadStockArray();
        stock.addGameWithParams(title, price, genre, stockValue);
        stock.writeFileStock();
    }

    void displayMenu() {
        std::cout << "Admin Interface Menu:" << std::endl;
        std::cout << "1. Check Stock" << std::endl;
        std::cout << "2. Add New Stock" << std::endl;
        std::cout << "3. Restock" << std::endl;
        std::cout << "4. Exit to Main Menu" << std::endl;
        std::cout << "Enter your choice (1-4): ";
    }

    void handleChoice(int choice) {
        switch (choice) {
            case 1:
                checkStock();
                break;
            case 2:
                addNewStock();
                break;
            case 3:
                reStock();
                break;
            case 4:
                std::cout << "Exiting to main menu..." << std::endl;
                break;
            default:
                std::cout << "Invalid choice. Please try again." << std::endl;
        }
    }

    void run() {
        int choice;
        do {
            displayMenu();
            std::cin >> choice;
            handleChoice(choice);
        } while (choice != 4);
        
    }
};
