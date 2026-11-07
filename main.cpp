#include <iostream>
#include <exception>

#include "PRICE.h"

int main() {
    try {
        PRICE item;

        std::cout
            << "Vvedite tri stroki po ocheredi:\n"
            << "1. Nazvanie tovara\n"
            << "2. Nazvanie magazina\n"
            << "3. Tsena v rublyakh, naprimer 125.50\n\n";

        std::cin >> item;

        std::cout << "\nVvedennyi tovar:\n";
        std::cout << item;

        // Proveryaem kopirovanie v dinamicheskuyu pamyat.
        PRICE* copy = new PRICE(item);

        std::cout << "\nKopiya tovara:\n";
        std::cout << *copy;

        delete copy;
    }
    catch (const std::exception& error) {
        std::cout << "Oshibka: " << error.what() << '\n';
        return 1;
    }

    return 0;
}