#include <iostream>
#include <string>
#include <vector>
#include "stock.cpp"

class Checkout {
private:
    std::vector<std::vector<std::string>>& cart;
    Stock& stock;
    std::vector<std::string> gamesBuying;

public:
    Checkout(std::vector<std::vector<std::string>>& c, Stock& s) : cart(c), stock(s) {
        for (const auto& item : cart) {
            gamesBuying.push_back(item[0]);
        }
    }

    void updateStock() {
        for (const auto& gameName : gamesBuying) {
            auto stockArray = stock.getStockArray();
            for (auto& game : stockArray) {
                if (game[0] == gameName) {
                    int currentStock = std::stoi(game[3]);
                    if (currentStock > 0) {
                        currentStock -= 1;
                        game[3] = std::to_string(currentStock);
                    }
                    break;
                }
            }
        }
    }

    void process() {
        double total = 0.0;
        std::cout << "Checkout:" << std::endl;
        for (const auto& item : cart) {
            double price = std::stod(item[1]);
            total += price;
            std::cout << item[0] << " - $" << item[1] << std::endl;
        }
        std::cout << "Total: $" << total << std::endl;

        // Print games being bought separated by commas
        std::cout << "Games being bought: ";
        for (size_t i = 0; i < gamesBuying.size(); ++i) {
            std::cout << gamesBuying[i];
            if (i < gamesBuying.size() - 1) {
                std::cout << ", ";
            }
        }
        std::cout << std::endl;

        updateStock();
        std::cout << "Payment processed. Thank you!" << std::endl;
        cart.clear();  // Clear cart after checkout
    }
};
