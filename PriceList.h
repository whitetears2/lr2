#pragma once

#include "PRICE.h"

class PriceList {
private:
    PRICE** items;
    int count;

    void checkIndex(int index) const;
    void clear() noexcept;
    void swap(PriceList& other) noexcept;

public:
    PriceList();
    explicit PriceList(const PRICE& item);
    PriceList(const PriceList& other);
    PriceList& operator=(const PriceList& other);
    ~PriceList();

    int getCount() const;
    const PRICE& get(int index) const;

    void insert(int index, const PRICE& item);
    void set(int index, const PRICE& item);
    void remove(int index);

    void showAll() const;
    void sortByName();
    void findByName(const std::string& name) const;
};