#ifndef GAMEBUILDER_H
#define GAMEBUILDER_H

#include <iostream>
#include <string>
#include <vector>
#include <variant>

class GameBuilder {
private:
    std::string gameName;
    double gamePrice;
    std::string gameGenre;
    int gameStock;

public:
    GameBuilder& setName(const std::string& name) {
        gameName = name;
        return *this;
    }

    GameBuilder& setPrice(double price) {
        gamePrice = price;
        return *this;
    }

    GameBuilder& setGenre(const std::string& genre) {
        gameGenre = genre;
        return *this;
    }

    GameBuilder& setStock(int stock) {
        gameStock = stock;
        return *this;
    }

    std::vector<std::variant<std::string, double, int>> build() {
        std::vector<std::variant<std::string, double, int>> gameArray;
        gameArray.push_back(gameName);
        gameArray.push_back(gamePrice);
        gameArray.push_back(gameGenre);
        gameArray.push_back(gameStock);
        return gameArray;
    }

    // Method to display the game array for testing purposes
    void displayGame(const std::vector<std::variant<std::string, double, int>>& gameArray) {
        std::cout << "Game Name: " << std::get<std::string>(gameArray[0]) << std::endl;
        std::cout << "Game Price: " << std::get<double>(gameArray[1]) << std::endl;
        std::cout << "Game Genre: " << std::get<std::string>(gameArray[2]) << std::endl;
        std::cout << "Game Stock: " << std::get<int>(gameArray[3]) << std::endl;
    }
};

#endif
