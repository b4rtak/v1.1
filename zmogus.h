/// @file zmogus.h
/// @brief Abstrakti bazinė klasė Zmogus.
#pragma once
#include <string>
#include <iostream>

using namespace std;

/// @brief Abstrakti klasė žmogui aprašyti (vardas ir pavardė).
/// Jos objekto sukurti negalima, nes spausdinti() yra grynai virtuali.
class Zmogus {
protected:
    string vardas_;
    string pavarde_;

public:
    Zmogus() {}
    Zmogus(const string& vardas, const string& pavarde) : vardas_(vardas), pavarde_(pavarde) {}
    virtual ~Zmogus() {}

    const string& vardas() const { return vardas_; }
    const string& pavarde() const { return pavarde_; }

    /// @brief Išveda duomenis į srautą (ekraną arba failą).
    virtual void spausdinti(ostream& out) const = 0;
};