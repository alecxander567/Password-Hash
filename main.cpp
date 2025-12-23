#include <iostream>
#include <string>
#include <ctime>
#ifdef _WIN32
#include <windows.h>
#endif

std::string simpleHash(const std::string& input) {
    unsigned int hash = 0;
    for (char c : input) {
        hash = (hash * 31) + c;
    }
    std::string hexHash;
    for (int i = 7; i >= 0; --i) {
        int part = (hash >> (i * 4)) & 0xF;
        hexHash += (part < 10) ? ('0' + part) : ('A' + (part - 10));
    }
    return hexHash;
}

void printTitle() {
    const std::string colors[] = {
        "\033[31m", "\033[32m", "\033[33m",
        "\033[34m", "\033[35m", "\033[36m", "\033[37m"
    };

    std::srand(std::time(nullptr));
    std::string color = colors[std::rand() % 7];

    std::cout << color;
    std::cout << " _    _           _    __  __ \n";
    std::cout << "| |  | |         | |  |  \\/  |\n";
    std::cout << "| |__| | __ _ ___| | _| \\  / |\n";
    std::cout << "|  __  |/ _` / __| |/ / |\\/| |\n";
    std::cout << "| |  | | (_| \\__ \\   <| |  | |\n";
    std::cout << "|_|  |_|\\__,_|___/_|\\_\\_|  |_|\n\n";
    std::cout << "\033[0m";
}

int main() {
    #ifdef _WIN32
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD dwMode = 0;
        GetConsoleMode(hOut, &dwMode);
        dwMode |= 0x0004;
        SetConsoleMode(hOut, dwMode);
    #endif

    printTitle();

    std::string password;
    char choice;

    do {
        std::cout << "Enter your password: ";
        std::getline(std::cin, password);

        std::string hashedPassword = simpleHash(password);

        std::cout << "Your hashed password is: " << hashedPassword << "\n";

        std::cout << "\nDo you want to input another password? (y/n): ";
        std::cin >> choice;
        std::cin.ignore();
        std::cout << "\n";

    } while (choice == 'y' || choice == 'Y');

    std::cout << "Thank you for using HashMe!\n";

    return 0;
}
