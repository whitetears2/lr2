#include "PRICE.h"

#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

// Чтение целого числа с проверкой всей строки.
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

// Перевод номера записи пользователя в индекс массива.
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

// Ввод товара через перегруженный оператор >>.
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

// Добавление товара на выбранную позицию.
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

// Удаление выбранного товара.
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

// Сортировка по названиям товаров.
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

// Поиск всех товаров с указанным названием.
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

// Чтение текста из файла.
// Предложения выводятся в обратном порядке.
void reverseFileSentences() {
    std::cout << "Imya ili put k tekstovomu failu: ";

    std::string path;

    if (!std::getline(std::cin, path)) {
        throw std::runtime_error("Vvod zavershen.");
    }

    std::ifstream file(path);

    if (!file) {
        throw std::runtime_error(
            "Ne udalos otkryt fail."
        );
    }

    // Читаем содержимое файла в строковый поток.
    std::stringstream text;
    text << file.rdbuf();

    if (file.bad() || text.bad()) {
        throw std::runtime_error(
            "Oshibka chteniya faila."
        );
    }

    std::string sentence;
    std::string result;

    // Каждое предложение добавляется в начало результата.
    auto saveSentence = [&]() {
        std::size_t first =
            sentence.find_first_not_of(" \t\r\n");

        if (first != std::string::npos) {
            std::size_t last =
                sentence.find_last_not_of(" \t\r\n");

            result =
                sentence.substr(first, last - first + 1)
                + "\n"
                + result;
        }

        sentence.clear();
        };

    char ch;

    while (text.get(ch)) {
        sentence += ch;

        // Границы предложений: точка, ! или ?.
        if (ch == '.' || ch == '!' || ch == '?') {
            // Сочетания "...", "?!" сохраняются вместе.
            while (text.peek() == '.'
                || text.peek() == '!'
                || text.peek() == '?') {
                sentence += static_cast<char>(text.get());
            }

            saveSentence();
        }
    }

    // Обрабатываем остаток текста без конечного знака.
    saveSentence();

    if (result.empty()) {
        std::cout
            << "Fail pust ili soderzhit tolko probely.\n";
    }
    else {
        std::cout
            << "Predlozheniya v obratnom poryadke:\n"
            << result;
    }
}

// Создание текстового файла через консоль.
void createTextFile() {
    std::cout
        << "Imya ili put k failu, naprimer text.txt: ";

    std::string path;

    if (!std::getline(std::cin, path)) {
        throw std::runtime_error("Vvod zavershen.");
    }

    if (path.find_first_not_of(" \t\r\n")
        == std::string::npos) {
        throw std::invalid_argument(
            "Imya faila ne mozhet byt pustym."
        );
    }

    std::cout
        << "Vvodite tekst. Mozhno neskolko strok.\n"
        << "Dlya zaversheniya vvedite /end "
        << "na otdelnoi stroke.\n";

    std::ostringstream text;
    std::string line;

    while (true) {
        if (!std::getline(std::cin, line)) {
            throw std::runtime_error("Vvod zavershen.");
        }

        if (line == "/end") {
            break;
        }

        text << line << '\n';
    }

    // Существующий файл с таким именем перезаписывается.
    std::ofstream file(path);

    if (!file) {
        throw std::runtime_error(
            "Ne udalos sozdat fail."
        );
    }

    file << text.str();
    file.close();

    if (!file) {
        throw std::runtime_error(
            "Oshibka zapisi faila."
        );
    }

    std::cout << "Fail sokhranen: " << path << '\n';
}

int main() {
    // Динамический массив без STL-контейнеров.
    // unique_ptr автоматически освобождает память.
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
            << "7. Predlozheniya iz faila "
            << "v obratnom poryadke\n"
            << "8. Sozdat tekstovyi fail\n"
            << "0. Vykhod\n";

        try {
            switch (readNumber("Vyberite deistvie: ")) {
            case 1:
                addItem(items, count);

                // Восстанавливаем алфавитный порядок.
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

            case 7:
                reverseFileSentences();
                break;

            case 8:
                createTextFile();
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