#include <iostream>
#include <fstream>
#include <limits>
#include "studentas.h"
#include "failai.h"

using namespace std;

int pasirinktiKriteriju()
{
    int k;
    cout << "Rusiuoti pagal: 1 - pavarde, 2 - varda, 3 - galutini bala: ";
    cin >> k;
    return k;
}

template <typename Konteineris>
void meniu(Konteineris &studentai, mt19937 &gen)
{
    int kiekiai[] = {1000, 10000, 100000, 1000000, 10000000};
    while (true)
    {
        cout << "\n1 - Ivesti studenta ranka\n2 - Generuoti pazymius atsitiktinai\n"
             << "3 - Rodyti rezultatus\n4 - Skaityti is failo\n"
             << "5 - Sugeneruoti 5 failus\n6 - Testuoti sparta (vector ir list)\n"
             << "7 - Struct ir class tyrimas (vector, 3 strategija)\n8 - Rule of three demonstracija\n9 - Abstrakti klase Zmogus\n0 - Baigti\nPasirinkimas: ";
        int pas;
        if (!(cin >> pas))
        {
            if (cin.eof())
                break;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Iveskite skaiciu!\n";
            continue;
        }
        if (pas == 0)
            break;
        if (pas == 1 || pas == 2)
        {
            studentai.push_back(ivestiStudenta(pas == 2, gen));
            cout << studentai.back() << "\n";
        }
        else if (pas == 3)
        {
            rusiuoti(studentai, pasirinktiKriteriju());
            if (studentai.size() <= 50)
                spausdinti(studentai, cout);
            else
            {
                ofstream f("rezultatai.txt");
                spausdinti(studentai, f);
                cout << "Studentu daug, rezultatai irasyti i rezultatai.txt\n";
            }
        }
        else if (pas == 4)
        {
            string failas;
            cout << "Failo pavadinimas: ";
            cin >> failas;
            if (skaitytiFaila(failas, studentai))
                cout << "Is viso studentu: " << studentai.size() << "\n";
        }
        else if (pas == 5)
        {
            for (int kiekis : kiekiai)
                generuotiFaila("gen" + to_string(kiekis) + ".txt", kiekis, gen);
        }
        else if (pas == 6)
        {
            int k = pasirinktiKriteriju();
            int strat;
            cout << "Strategija (1, 2 arba 3): ";
            cin >> strat;
            for (int kiekis : kiekiai)
            {
                string failas = "gen" + to_string(kiekis) + ".txt";
                cout << "\n=== VECTOR, " << strat << " strategija ===";
                if (strat == 2 && kiekis > 100000)
                    cout << "\n"
                         << failas << ": praleista, per letai (vector::erase)\n";
                else
                    testas<vector<Studentas>>(failas, k, strat);
                cout << "\n=== LIST, " << strat << " strategija ===";
                testas<list<Studentas>>(failas, k, strat);
            }
        }
        else if (pas == 7)
        {
            testas<vector<Studentas>>("gen100000.txt", 1, 3);
            testas<vector<Studentas>>("gen1000000.txt", 1, 3);
        }
        else if (pas == 8)
        {
            Studentas a;
            istringstream ss("Jonas Jonaitis 8 9 10 7");
            ss >> a;        // ivestis per operator>>
            Studentas b(a); // kopijavimo konstruktorius
            Studentas c;
            c = a; // priskyrimo operatorius
            cout << "a: " << a << "  adresas " << &a << "\n";
            cout << "b: " << b << "  adresas " << &b << "\n";
            cout << "c: " << c << "  adresas " << &c << "\n";
            cout << "Bloko pabaigoje a, b ir c sunaikinami destruktoriumi\n";
        }
        else if (pas == 9)
        {
            // Zmogus z;   // KLAIDA: negalima sukurti abstrakcios klases objekto
            Studentas s;
            istringstream ss("Ona Onaite 10 9 8 9");
            ss >> s;
            Zmogus &zm = s;      // Zmogaus nuoroda i Studenta
            zm.spausdinti(cout); // kvieciamas Studentas::spausdinti
            cout << "\nZmogus yra abstrakti klase, jos objekto sukurti negalima\n";
        }
        else
            cout << "Tokio pasirinkimo nera!\n";
    }
}

int main()
{
    mt19937 gen(random_device{}());
    int kont;
    cout << "Konteineris: 1 - vector, 2 - list: ";
    cin >> kont;
    if (kont == 2)
    {
        list<Studentas> studentai;
        meniu(studentai, gen);
    }
    else
    {
        vector<Studentas> studentai;
        meniu(studentai, gen);
    }
    return 0;
}