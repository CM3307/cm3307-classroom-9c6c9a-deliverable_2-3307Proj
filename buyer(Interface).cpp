#include <iostream>
#include <string>
#include <vector>
#include "stock.cpp"
#include "searchGame.cpp"
#include "checkout.cpp"

class BuyerInterface {
private:
    Stock& stock;
    SearchGame searchGameObj;
    std::vector<std::vector<std::string>> cart;  // 2D array for cart, each game with stock = 1

public:
    BuyerInterface(Stock& s) : stock(s), searchGameObj(s) {}

    void displayMenu() {
        std::cout << "Buyer Interface Menu:" << std::endl;
        std::cout << "1. Search Game" << std::endl;
        std::cout << "2. Add to Cart" << std::endl;
        std::cout << "3. View Cart" << std::endl;
        std::cout << "4. Go to Checkout" << std::endl;
        std::cout << "5. Exit" << std::endl;
        std::cout << "Enter your choice: ";
    }

    void handleChoice(int choice) {
        switch (choice) {
            case 1:
                searchGame();
                break;
            case 2:
                addToCart();
                break;
            case 3:
                viewCart();
                break;
            case 4:
                goToCheckout();
                break;
            case 5:
                std::cout << "Exiting Buyer Interface." << std::endl;
                break;
            default:
                std::cout << "Invalid choice. Try again." << std::endl;
        }
    }

    void run() {
        int choice;
        do {
            displayMenu();
            std::cin >> choice;
            handleChoice(choice);
        } while (choice != 5);
    }

    void searchGame() {
        std::cout << "Search Options:" << std::endl;
        std::cout << "1. Alphabetical" << std::endl;
        std::cout << "2. By Title" << std::endl;
        std::cout << "3. By Genre" << std::endl;
        std::cout << "Enter choice: ";
        int searchChoice;
        std::cin >> searchChoice;
        switch (searchChoice) {
            case 1:
                searchGameObj.searchAlpha();
                break;
            case 2:
                searchGameObj.searchTitle();
                break;
            case 3:
                searchGameObj.searchGenre();
                break;
            default:
                std::cout << "Invalid choice." << std::endl;
        }
    }

    void addToCart() {
        std::string gameName;
        std::cout << "Enter game name to add to cart: ";
        std::cin.ignore();
        std::getline(std::cin, gameName);

        auto array = stock.getStockArray();
        for (const auto& g : array) {
            if (g[0] == gameName && std::stoi(g[3]) > 0) {
                std::vector<std::string> cartItem = {g[0], g[1], g[2], "1"};  // stock = 1
                cart.push_back(cartItem);
                std::cout << "Added to cart: " << g[0] << std::endl;
                return;
            }
        }
        std::cout << "Game not found or out of stock." << std::endl;
    }

    void viewCart() {
        std::cout << "Cart:" << std::endl;
        for (const auto& item : cart) {
            std::cout << item[0] << " " << item[1] << " " << item[2] << " " << item[3] << std::endl;
        }
    }

    void goToCheckout() {
        Checkout checkout(cart, stock);
        checkout.process();
    }
};
