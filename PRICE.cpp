#include "PRICE.h"

#include <cmath>
#include <iomanip>
#include <sstream>
#include <stdexcept>

PRICE::PRICE()
    : productName("Ne ukazano"),
    shopName("Ne ukazan"),
    cost(0.0) {
    std::cout << "PRICE: konstruktor bez parametrov\n";
}

PRICE::PRICE(
    const std::string& productName,
    const std::string& shopName,
    double cost
)
    : productName(productName),
    shopName(shopName),
    cost(0.0) {
    validateText(productName);
    validateText(shopName);
    setCost(cost);

    std::cout << "PRICE: konstruktor s parametrami\n";
}

PRICE::PRICE(const PRICE& other)
    : productName(other.productName),
    shopName(other.shopName),
    cost(other.cost) {
    std::cout << "PRICE: konstruktor kopirovaniya\n";
}

PRICE& PRICE::operator=(const PRICE& other) {
    if (this != &other) {
        productName = other.productName;
        shopName = other.shopName;
        cost = other.cost;
    }

    return *this;
}

PRICE::~PRICE() {
    std::cout << "PRICE: destruktor\n";
}

void PRICE::validateText(const std::string& value) {
    if (value.find_first_not_of(" \t\r\n")
        == std::string::npos) {
        throw std::invalid_argument(
            "Nazvanie ne mozhet byt pustym."
        );
    }

    if (value.find_first_of("\r\n") != std::string::npos) {
        throw std::invalid_argument(
            "Nazvanie ne dolzhno soderzhat perevod stroki."
        );
    }
}

const std::string& PRICE::getProductName() const {
    return productName;
}

const std::string& PRICE::getShopName() const {
    return shopName;
}

double PRICE::getCost() const {
    return cost;
}

void PRICE::setProductName(const std::string& value) {
    validateText(value);
    productName = value;
}

void PRICE::setShopName(const std::string& value) {
    validateText(value);
    shopName = value;
}

void PRICE::setCost(double value) {
    if (!std::isfinite(value) || value < 0.0) {
        throw std::invalid_argument(
            "Tsena dolzhna byt konechnym chislom ne menshe nulya."
        );
    }

    cost = value;
}

std::istream& operator>>(std::istream& input, PRICE& item) {
    std::string productName;
    std::string shopName;
    std::string costLine;

    if (!std::getline(input, productName)
        || !std::getline(input, shopName)
        || !std::getline(input, costLine)) {
        throw std::runtime_error(
            "Ne udalos prochitat dannye tovara."
        );
    }

    std::istringstream parser(costLine);
    double cost;
    char extra;

    if (!(parser >> cost) || (parser >> extra)) {
        throw std::invalid_argument(
            "Nevernaya tsena. Primer: 125.50"
        );
    }

    // Iskhodnyi obekt menyaetsya posle proverki dannykh.
    PRICE temporary(productName, shopName, cost);
    item = temporary;

    return input;
}

std::ostream& operator<<(
    std::ostream& output,
    const PRICE& item
    ) {
    // Formatiruem tsenu otdelno, ne menyaya nastroiki output.
    std::ostringstream priceText;
    priceText << std::fixed << std::setprecision(2)
        << item.cost;

    output << "Tovar: " << item.productName << '\n';
    output << "Magazin: " << item.shopName << '\n';
    output << "Tsena: " << priceText.str() << " rub.\n";

    return output;
}