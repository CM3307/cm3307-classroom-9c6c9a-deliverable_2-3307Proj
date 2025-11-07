#ifndef STOCK_H
#define STOCK_H

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include "game.cpp"

class Stock {
private:
    std::string findName;
    int findStock;
    std::string findGenre;
    double findPrice;
    std::vector<std::vector<std::string>> stockArray;  // 2D array where each row is a game with 4 string elements
    std::vector<std::vector<std::string>> mtA; //Empty array to clear the stockArray

public:
    // Constructor
    Stock() : findStock(0), findPrice(0.0) {}

    // Methods to set search criteria
    void setFindName(const std::string& name) { findName = name; }
    void setFindStock(int stock) { findStock = stock; }
    void setFindGenre(const std::string& genre) { findGenre = genre; }
    void setFindPrice(double price) { findPrice = price; }

    // Methods to get search criteria
    std::string getFindName() const { return findName; }
    int getFindStock() const { return findStock; }
    std::string getFindGenre() const { return findGenre; }
    double getFindPrice() const { return findPrice; }


    std::vector<std::vector<std::string>> getStockArray() const { return stockArray; }

    // Write the current stock array to a txt file
    void writeFileStock() {
        std::ofstream file("stock.txt", std::ios::trunc);  // Clear the file before writing
        if (!file.is_open()) {
            std::cout << "Error opening file for writing." << std::endl;
            return;
        }
        for (const auto& game : stockArray) {
            if (game.size() == 4) {
                file << game[0] << "," << game[1] << "," << game[2] << "," << game[3] << std::endl;
            }
        }
        file.close();
        std::cout << "Stock written to file." << std::endl;
    }

    // Load stock from txt file into stockArray
    void loadStockArray() {
        stockArray = mtA;
        std::ifstream file("stock.txt");
        if (!file.is_open()) {
            std::cout << "Error opening file for reading." << std::endl;
            return;
        }
        std::string line;
        while (std::getline(file, line)) {
            std::stringstream ss(line);
            std::vector<std::string> game;
            std::string token;
            while (std::getline(ss, token, ',')) {
                game.push_back(token);
            }
            if (game.size() == 4) {
                stockArray.push_back(game);
            }
        }
        file.close();
        std::cout << "Stock loaded from file." << std::endl;
    }

    // Alter stock by increasing it by a user-inputted amount for a specific game
    void alterStock() {
        std::string gameName;
        int increaseAmount;
        std::cout << "Enter the game name to alter stock: ";
        std::cin.ignore();
        std::getline(std::cin, gameName);
        std::cout << "Enter the amount to increase stock by: ";
        std::cin >> increaseAmount;

        for (auto& game : stockArray) {
            if (game[0] == gameName) {
                int currentStock = std::stoi(game[3]);
                currentStock += increaseAmount;
                game[3] = std::to_string(currentStock);
                std::cout << "Stock updated for " << gameName << "." << std::endl;
                writeFileStock();
                return;
            }
        }
        std::cout << "Game not found." << std::endl;
    }

    // Add a new game using GameBuilder
    void addGame() {
        std::string name, genre;
        double price;
        int stock;
        std::cout << "Enter game name: ";
        std::cin.ignore();
        std::getline(std::cin, name);
        std::cout << "Enter game price: ";
        std::cin >> price;
        std::cout << "Enter game genre: ";
        std::cin.ignore();
        std::getline(std::cin, genre);
        std::cout << "Enter game stock: ";
        std::cin >> stock;

        GameBuilder builder;
        auto gameArray = builder.setName(name).setPrice(price).setGenre(genre).setStock(stock).build();

        std::vector<std::string> gameStr;
        gameStr.push_back(std::get<std::string>(gameArray[0]));
        gameStr.push_back(std::to_string(std::get<double>(gameArray[1])));
        gameStr.push_back(std::get<std::string>(gameArray[2]));
        gameStr.push_back(std::to_string(std::get<int>(gameArray[3])));

        stockArray.push_back(gameStr);
        std::cout << "Game added to stock." << std::endl;
    }

    // Restock all games to 10
    void reStockAll() {
        for (auto& game : stockArray) {
            if (game.size() == 4) {
                game[3] = "10";
            }
        }
        std::cout << "All stocks restocked to 10." << std::endl;
    }

    // Add a new game with given parameters using GameBuilder
    void addGameWithParams(const std::string& name, double price, const std::string& genre, int stock) {
        GameBuilder builder;
        auto gameArray = builder.setName(name).setPrice(price).setGenre(genre).setStock(stock).build();

        std::vector<std::string> gameStr;
        gameStr.push_back(std::get<std::string>(gameArray[0]));
        gameStr.push_back(std::to_string(std::get<double>(gameArray[1])));
        gameStr.push_back(std::get<std::string>(gameArray[2]));
        gameStr.push_back(std::to_string(std::get<int>(gameArray[3])));

        stockArray.push_back(gameStr);
        std::cout << "Game added to stock." << std::endl;
    }
};

#endif
