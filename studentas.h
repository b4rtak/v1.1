/// @file studentas.h
/// @brief Klasė Studentas ir funkcijos darbui su studentais.
#pragma once
#include <string>
#include <vector>
#include <list>
#include <random>
#include <algorithm>
#include <iostream>
#include "zmogus.h"

using namespace std;

/// @brief Studentas, išvestinis iš Zmogus.
/// Saugo namų darbų ir egzamino rezultatus, galutinį balą skaičiuoja pagal vidurkį ir medianą.
class Studentas : public Zmogus {
private:
    vector<int> nd_;
    int egzaminas_;
    double galVid_;
    double galMed_;
    void skaiciuoti();

public:
    Studentas();
    /// @brief Sukuria studentą ir iškart apskaičiuoja galutinius balus.
    Studentas(const string& vardas, const string& pavarde, const vector<int>& nd, int egzaminas);
    Studentas(const Studentas& kitas);
    Studentas& operator=(const Studentas& kitas);
    ~Studentas();

    void spausdinti(ostream& out) const override;

    const vector<int>& nd() const { return nd_; }
    int egzaminas() const { return egzaminas_; }
    double galVid() const { return galVid_; }
    double galMed() const { return galMed_; }

    /// @brief Nuskaito eilutę "vardas pavarde nd1 ... ndN egzaminas".
    friend istream& operator>>(istream& in, Studentas& s);
    /// @brief Išveda pavardę, vardą ir galutinius balus.
    friend ostream& operator<<(ostream& out, const Studentas& s);
};

double vidurkis(const vector<int>& v);
double mediana(vector<int> v);
Studentas ivestiStudenta(bool generuoti, mt19937& gen);
void rusiuoti(vector<Studentas>& studentai, int kriterijus);
void rusiuoti(list<Studentas>& studentai, int kriterijus);
/// @brief Grąžina true, jei galutinis balas >= 5.
bool kietiakas(const Studentas& s);

/// @brief 1 strategija: visi studentai kopijuojami į du naujus konteinerius.
template <typename Konteineris>
void strategija1(const Konteineris& studentai, Konteineris& vargsiukai, Konteineris& kietiakiai) {
    for (const auto& s : studentai) {
        if (s.galVid() < 5.0) vargsiukai.push_back(s);
        else kietiakiai.push_back(s);
    }
}

/// @brief 2 strategija: vargšiukai perkeliami į naują konteinerį ir trinami iš pradinio.
template <typename Konteineris>
void strategija2(Konteineris& studentai, Konteineris& vargsiukai) {
    auto it = studentai.begin();
    while (it != studentai.end()) {
        if (it->galVid() < 5.0) {
            vargsiukai.push_back(*it);
            it = studentai.erase(it);
        } else {
            ++it;
        }
    }
}

/// @brief 3 strategija: partition, tada vargšiukai nukopijuojami ir ištrinami iš galo.
template <typename Konteineris>
void strategija3(Konteineris& studentai, Konteineris& vargsiukai) {
    auto riba = partition(studentai.begin(), studentai.end(), kietiakas);
    vargsiukai.assign(riba, studentai.end());
    studentai.erase(riba, studentai.end());
}