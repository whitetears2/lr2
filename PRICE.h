#pragma once

#include <iostream>
#include <string>

class PRICE {
private:
    std::string productName;
    std::string shopName;
    double cost;

    static void validateText(const std::string& value);

public:
    PRICE();

    PRICE(
        const std::string& productName,
        const std::string& shopName,
        double cost
    );

    PRICE(const PRICE& other);
    PRICE& operator=(const PRICE& other);
    ~PRICE();

    const std::string& getProductName() const;
    const std::string& getShopName() const;
    double getCost() const;

    void setProductName(const std::string& value);
    void setShopName(const std::string& value);
    void setCost(double value);

    friend std::istream& operator>>(
        std::istream& input,
        PRICE& item
        );

    friend std::ostream& operator<<(
        std::ostream& output,
        const PRICE& item
        );
};