#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "studentas.h"
#include <sstream>

TEST_CASE("Vidurkis") {
    CHECK(vidurkis({8, 9, 10}) == doctest::Approx(9.0));
    CHECK(vidurkis({}) == 0.0);
}

TEST_CASE("Mediana") {
    CHECK(mediana({7, 1, 9}) == 7.0);
    CHECK(mediana({4, 8, 2, 10}) == 6.0);
}

TEST_CASE("Konstruktorius apskaiciuoja galutini bala") {
    Studentas s("Jonas", "Jonaitis", {8, 9, 10}, 7);
    CHECK(s.vardas() == "Jonas");
    CHECK(s.galVid() == doctest::Approx(7.8));
    CHECK(s.galMed() == doctest::Approx(7.8));
}

TEST_CASE("Kopijavimo konstruktorius") {
    Studentas a("Ona", "Onaite", {10, 9}, 8);
    Studentas b(a);
    CHECK(b.pavarde() == "Onaite");
    CHECK(b.galVid() == a.galVid());
    CHECK(&a != &b);
}

TEST_CASE("Priskyrimo operatorius") {
    Studentas a("Ona", "Onaite", {10, 9}, 8);
    Studentas c;
    c = a;
    CHECK(c.vardas() == "Ona");
    CHECK(c.nd().size() == 2);
}

TEST_CASE("Ivesties operatorius >>") {
    Studentas s;
    istringstream in("Petras Petraitis 5 6 7 4");
    in >> s;
    CHECK(s.vardas() == "Petras");
    CHECK(s.nd().size() == 3);
    CHECK(s.egzaminas() == 4);
}

TEST_CASE("Isvesties operatorius <<") {
    Studentas s("Jonas", "Jonaitis", {8, 9, 10}, 7);
    ostringstream out;
    out << s;
    CHECK(out.str().find("Jonaitis") != string::npos);
    CHECK(out.str().find("7.80") != string::npos);
}

TEST_CASE("Kietiakas ar vargsiukas") {
    CHECK(kietiakas(Studentas("A", "A", {10}, 10)));
    CHECK_FALSE(kietiakas(Studentas("B", "B", {1}, 2)));
}