#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include "stock.cpp"

class SearchGame {
private:
    Stock& stock;  // Reference to the Stock class

public:
    SearchGame(Stock& s) : stock(s) {}

    // Method to search and display games in alphabetical order
    void searchAlpha() {
        auto stockArray = stock.getStockArray();
        if (stockArray.empty()) {
            std::cout << "No games in stock." << std::endl;
            return;
        }

        // Sort the games by name (assuming first element is name)
        std::sort(stockArray.begin(), stockArray.end(), [](const std::vector<std::string>& a, const std::vector<std::string>& b) {
            return a[0] < b[0];
        });

        std::cout << "Games in alphabetical order:" << std::endl;
        for (const auto& game : stockArray) {
            std::cout << "Name: " << game[0] << ", Price: " << game[1] << ", Genre: " << game[2] << ", Stock: " << game[3] << std::endl;
        }
    }

    // Method to search for a game by title
    void searchTitle() {
        std::string title;
        std::cout << "Enter the game title to search: ";
        std::cin.ignore();  // Clear input buffer
        std::getline(std::cin, title);

        auto stockArray = stock.getStockArray();
        bool found = false;
        for (const auto& game : stockArray) {
            if (game[0] == title) {
                std::cout << "Game found:" << std::endl;
                std::cout << "Name: " << game[0] << ", Price: " << game[1] << ", Genre: " << game[2] << ", Stock: " << game[3] << std::endl;
                found = true;
                break;
            }
        }
        if (!found) {
            std::cout << "Game not found." << std::endl;
        }
    }

    // Method to search games by genre
    void searchGenre() {
        std::cout << "Select a genre:" << std::endl;
        std::cout << "1. Platformer" << std::endl;
        std::cout << "2. Horror" << std::endl;
        std::cout << "3. Racing" << std::endl;
        std::cout << "4. Fighter" << std::endl;
        std::cout << "Enter your choice (1-4): ";

        int choice;
        std::cin >> choice;

        std::string selectedGenre;
        switch (choice) {
            case 1: selectedGenre = "Platformer"; break;
            case 2: selectedGenre = "Horror"; break;
            case 3: selectedGenre = "Racing"; break;
            case 4: selectedGenre = "Fighter"; break;
            default: std::cout << "Invalid choice." << std::endl; return;
        }

        auto stockArray = stock.getStockArray();
        bool found = false;
        std::cout << "Games in genre '" << selectedGenre << "':" << std::endl;
        for (const auto& game : stockArray) {
            if (game[2] == selectedGenre) {
                std::cout << "Name: " << game[0] << ", Price: " << game[1] << ", Genre: " << game[2] << ", Stock: " << game[3] << std::endl;
                found = true;
            }
        }
        if (!found) {
            std::cout << "No games found in this genre." << std::endl;
        }
    }
};
