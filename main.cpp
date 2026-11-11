#include "PRICE.h"

#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

// Чтение целого числа с проверкой всей введённой строки.
int readNumber(const std::string& prompt) {
    std::cout << prompt;

    std::string line;

    if (!std::getline(std::cin, line)) {
        throw std::runtime_error("Vvod zavershen.");
    }

    std::istringstream parser(line);
    int value;
    char extra;

    if (!(parser >> value) || (parser >> extra)) {
        throw std::invalid_argument(
            "Vvedite odno tseloe chislo."
        );
    }

    return value;
}

// Пользователь вводит номер от 1, массив использует индексы от 0.
// При добавлении доступна также позиция после последней записи.
int readIndex(int count, bool insertion = false) {
    if (!insertion && count == 0) {
        throw std::out_of_range("Spisok pust.");
    }

    int limit = insertion ? count + 1 : count;

    int number = readNumber(
        "Pozitsiya ot 1 do " + std::to_string(limit) + ": "
    );

    if (number < 1 || number > limit) {
        throw std::out_of_range(
            "Nevernyi nomer pozitsii."
        );
    }

    return number - 1;
}

// Ввод одного товара через перегруженный оператор >>.
PRICE readItem() {
    PRICE item;

    std::cout
        << "Vvedite tri stroki:\n"
        << "1. Nazvanie tovara\n"
        << "2. Nazvanie magazina\n"
        << "3. Tsena v rublyakh, naprimer 125.50\n";

    std::cin >> item;

    return item;
}

// Добавление на выбранную позицию с увеличением массива.
void addItem(std::unique_ptr<PRICE[]>& items, int& count) {
    int index = readIndex(count, true);
    PRICE item = readItem();

    auto updated = std::make_unique<PRICE[]>(count + 1);

    for (int i = 0; i < index; ++i) {
        updated[i] = items[i];
    }

    updated[index] = item;

    for (int i = index; i < count; ++i) {
        updated[i + 1] = items[i];
    }

    items = std::move(updated);
    ++count;

    std::cout << "Tovar dobavlen.\n";
}

// Удаление выбранного товара с уменьшением массива.
void removeItem(std::unique_ptr<PRICE[]>& items, int& count) {
    int index = readIndex(count);

    auto updated = std::make_unique<PRICE[]>(count - 1);

    for (int i = 0; i < index; ++i) {
        updated[i] = items[i];
    }

    for (int i = index + 1; i < count; ++i) {
        updated[i - 1] = items[i];
    }

    items = std::move(updated);
    --count;

    std::cout << "Tovar udalen.\n";
}

// Вывод всех товаров через перегруженный оператор <<.
void showItems(const PRICE* items, int count) {
    if (count == 0) {
        std::cout << "Spisok pust.\n";
        return;
    }

    for (int i = 0; i < count; ++i) {
        std::cout << "\nZapis " << i + 1 << ":\n";
        std::cout << items[i];
    }
}

// Сортировка по названиям товаров по возрастанию.
void sortItems(PRICE* items, int count) {
    for (int i = 0; i < count - 1; ++i) {
        for (int j = 0; j < count - i - 1; ++j) {
            if (items[j].getProductName()
        > items[j + 1].getProductName()) {
                std::swap(items[j], items[j + 1]);
            }
        }
    }
}

// Вывод всех товаров с введённым названием.
void findItems(const PRICE* items, int count) {
    std::cout << "Nazvanie tovara dlya poiska: ";

    std::string name;

    if (!std::getline(std::cin, name)) {
        throw std::runtime_error("Vvod zavershen.");
    }

    bool found = false;

    for (int i = 0; i < count; ++i) {
        if (items[i].getProductName() == name) {
            std::cout << "\nZapis " << i + 1 << ":\n";
            std::cout << items[i];

            found = true;
        }
    }

    if (!found) {
        std::cout << "Tovar ne naiden.\n";
    }
}

int main() {
    // unique_ptr управляет динамическим массивом.
    // Это не STL-контейнер. Память освобождается автоматически.
    std::unique_ptr<PRICE[]> items;
    int count = 0;

    while (true) {
        std::cout
            << "\n--- PRICE ---\n"
            << "1. Dobavit tovar na lyubuyu pozitsiyu\n"
            << "2. Pokazat vse tovary\n"
            << "3. Izmenit tovar\n"
            << "4. Udalit tovar\n"
            << "5. Sortirovat po nazvaniyu tovara\n"
            << "6. Naiti tovar po nazvaniyu\n"
            << "0. Vykhod\n";

        try {
            switch (readNumber("Vyberite deistvie: ")) {
            case 1:
                addItem(items, count);

                // После вставки восстанавливаем алфавитный порядок.
                sortItems(items.get(), count);
                break;

            case 2:
                showItems(items.get(), count);
                break;

            case 3: {
                int index = readIndex(count);

                // При ошибке ввода старая запись сохраняется.
                PRICE replacement = readItem();
                items[index] = replacement;

                sortItems(items.get(), count);

                std::cout << "Tovar izmenen.\n";
                break;
            }

            case 4:
                removeItem(items, count);
                break;

            case 5:
                sortItems(items.get(), count);
                std::cout << "Tovary otsortirovany.\n";
                break;

            case 6:
                findItems(items.get(), count);
                break;

            case 0:
                return 0;

            default:
                std::cout << "Takogo punkta menyu net.\n";
            }
        }
        catch (const std::exception& error) {
            std::cout << "Oshibka: " << error.what() << '\n';

            if (!std::cin) {
                return 0;
            }
        }
    }
}