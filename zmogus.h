#pragma once
#include <string>
#include <iostream>

using namespace std;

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

    virtual void spausdinti(ostream& out) const = 0;   // grynai virtuali - klase abstrakti
};