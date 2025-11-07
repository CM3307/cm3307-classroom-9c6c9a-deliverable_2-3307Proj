#include <iostream>
#include <string>

class Login {
private:
    std::string adminUsername = "Chris";
    std::string adminPassword = "12345";

    bool authenticateAdmin(const std::string& inputUsername, const std::string& inputPassword) {
        return adminUsername == inputUsername && adminPassword == inputPassword;
    }

public:
    bool adminLogin() {
        std::string inputUsername, inputPassword;
        std::cout << "Enter admin username: ";
        std::cin >> inputUsername;
        std::cout << "Enter admin password: ";
        std::cin >> inputPassword;

        if (authenticateAdmin(inputUsername, inputPassword)) {
            std::cout << "Login successful!" << std::endl;
            return true;
        } else {
            std::cout << "Invalid credentials!" << std::endl;
            return false;
        }
    }

    bool buyerLogin() {
        std::cout << "Logging in as Buyer..." << std::endl;
        return true;
    }
};
