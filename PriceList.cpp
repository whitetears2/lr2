#include "PriceList.h"

#include <limits>
#include <stdexcept>
#include <utility>

PriceList::PriceList()
    : items(nullptr), count(0) {
    std::cout << "PriceList: konstruktor bez parametrov\n";
}

PriceList::PriceList(const PRICE& item)
    : items(nullptr), count(0) {
    insert(0, item);

    std::cout << "PriceList: konstruktor s parametrami\n";
}

PriceList::PriceList(const PriceList& other)
    : items(nullptr), count(0) {
    try {
        for (int i = 0; i < other.count; ++i) {
            insert(count, *other.items[i]);
        }
    }
    catch (...) {
        clear();
        throw;
    }

    std::cout << "PriceList: konstruktor kopirovaniya\n";
}

PriceList& PriceList::operator=(const PriceList& other) {
    if (this != &other) {
        PriceList copy(other);
        swap(copy);
    }

    return *this;
}

PriceList::~PriceList() {
    clear();

    std::cout << "PriceList: destruktor\n";
}

void PriceList::swap(PriceList& other) noexcept {
    std::swap(items, other.items);
    std::swap(count, other.count);
}

void PriceList::clear() noexcept {
    for (int i = 0; i < count; ++i) {
        delete items[i];
    }

    delete[] items;

    items = nullptr;
    count = 0;
}

void PriceList::checkIndex(int index) const {
    if (index < 0 || index >= count) {
        throw std::out_of_range(
            "Tovara s takim nomerom net."
        );
    }
}

int PriceList::getCount() const {
    return count;
}

const PRICE& PriceList::get(int index) const {
    checkIndex(index);
    return *items[index];
}

void PriceList::insert(int index, const PRICE& item) {
    if (index < 0 || index > count) {
        throw std::out_of_range(
            "Nevernaya pozitsiya dlya dobavleniya."
        );
    }

    if (count == (std::numeric_limits<int>::max)()) {
        throw std::overflow_error(
            "Dostignuto maksimalnoe kolichestvo tovarov."
        );
    }

    // Sozdaem novyi massiv ukazateley.
    PRICE** newItems =
        new PRICE * [static_cast<std::size_t>(count) + 1];

    // Obekty ne kopiruem: perenosim ukazateli.
    for (int i = 0; i < index; ++i) {
        newItems[i] = items[i];
    }

    for (int i = index; i < count; ++i) {
        newItems[i + 1] = items[i];
    }

    // Novyi tovar khranitsya kak nezavisimaya kopiya.
    try {
        newItems[index] = new PRICE(item);
    }
    catch (...) {
        delete[] newItems;
        throw;
    }

    delete[] items;

    items = newItems;
    ++count;
}

void PriceList::set(int index, const PRICE& item) {
    checkIndex(index);

    // Snachala sozdaem kopiyu, potom zamenyaem original.
    PRICE* replacement = new PRICE(item);

    delete items[index];
    items[index] = replacement;
}

void PriceList::remove(int index) {
    checkIndex(index);

    delete items[index];

    for (int i = index; i < count - 1; ++i) {
        items[i] = items[i + 1];
    }

    --count;

    if (count == 0) {
        delete[] items;
        items = nullptr;
    }
    else {
        items[count] = nullptr;
    }
}

void PriceList::showAll() const {
    if (count == 0) {
        std::cout << "Spisok tovarov pust.\n";
        return;
    }

    for (int i = 0; i < count; ++i) {
        std::cout << "\nTovar No " << i + 1 << '\n';
        std::cout << *items[i];
    }
}

void PriceList::sortByName() {
    // Stabilnaya sortirovka vstavkami.
    // Menyaem tolko ukazateli na tovary.
    for (int i = 1; i < count; ++i) {
        PRICE* current = items[i];
        int j = i;

        while (
            j > 0
            && items[j - 1]->getProductName()
    > current->getProductName()
            ) {
            items[j] = items[j - 1];
            --j;
        }

        items[j] = current;
    }
}

void PriceList::findByName(const std::string& name) const {
    if (name.find_first_not_of(" \t\r\n")
        == std::string::npos) {
        throw std::invalid_argument(
            "Nazvanie dlya poiska ne mozhet byt pustym."
        );
    }

    bool found = false;

    for (int i = 0; i < count; ++i) {
        if (items[i]->getProductName() == name) {
            std::cout << "\nTovar No " << i + 1 << '\n';
            std::cout << *items[i];

            found = true;
        }
    }

    if (!found) {
        std::cout << "Tovary s takim nazvaniem ne naydeny.\n";
    }
}