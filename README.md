# Studentų balų skaičiuoklė

Objektinio programavimo užduotis. Programa skaičiuoja studentų galutinį balą (0.4 * ND + 0.6 * egzaminas, ND skaičiuojamas vidurkiu ir mediana), dalina studentus į vargšiukus (balas < 5) ir kietiakus (balas >= 5), generuoja testinius failus ir matuoja greitį su std::vector ir std::list.

## Diegimas

Reikia g++ kompiliatoriaus (Mac'e tinka clang, kuris ateina su Xcode Command Line Tools) ir make.

    git clone https://github.com/b4rtak/v1.1.git
    cd v1.1
    git switch v1.1
    make
    ./programa

make sukompiliuoja programą pagal Makefile. Komanda make clean ištrina sukompiliuotą programą ir rezultatų failus. Optimizavimo lygį galima pakeisti, pvz. make clean && make OPT=-O3 (numatytasis yra -O2).

Windows'e, jei make neįdiegtas, galima kompiliuoti tiesiogiai:

    g++ -O2 main.cpp studentas.cpp failai.cpp -o programa
    .\programa


    Unit testų paleidimas:
```bash
make test
```

Dokumentacijos sugeneravimas (reikia įdiegto Doxygen):
```bash
make doc
```
Sugeneruota dokumentacija yra aplanke `doxygen/html`, ją galima atsidaryti per `doxygen/html/index.html`.

## Naudojimas

Paleidus programą reikia pasirinkti konteinerį: 1 - vector, 2 - list. Tada atsiranda meniu:

1 - įvesti studentą ranka (ND vedami po vieną, baigiama tuščia eilute). Įvedus parodomas studento adresas atmintyje.

2 - įvesti vardą ir pavardę, o pažymiai sugeneruojami atsitiktinai.

3 - parodyti rezultatus. Galima rinktis rūšiavimą pagal pavardę, vardą arba balą. Jei studentų daugiau nei 50, rezultatai įrašomi į rezultatai.txt.

4 - nuskaityti studentus iš failo (pvz. kursiokai.txt). Failo pirma eilutė yra antraštė, toliau vardas, pavardė, ND pažymiai ir paskutinis skaičius yra egzaminas.

5 - sugeneruoti 5 testinius failus: gen1000.txt, gen10000.txt, gen100000.txt, gen1000000.txt ir gen10000000.txt.

6 - greičio testas. Reikia pasirinkti rūšiavimo kriterijų ir dalijimo strategiją (1, 2 arba 3). Testuojami abu konteineriai su visais 5 failais, kiekvienas failas 3 kartus. Prieš tai failai turi būti sugeneruoti per 5 punktą. Vargšiukai įrašomi į vargsiukai.txt, kietiakai į kietiakiai.txt.

7 - struct ir class tyrimas: vector, 3 strategija, failai gen100000.txt ir gen1000000.txt.

8 – Rule of three demonstracija (kopijavimo konstruktorius, priskyrimo operatorius, destruktorius)

9 – Abstrakčios klasės Zmogus demonstracija

0 - baigti.

## Failai

studentas.h ir studentas.cpp - studento struktūra, balų skaičiavimas, įvedimas, rūšiavimas ir dalijimo strategijos.

failai.h ir failai.cpp - failų skaitymas, rašymas, generavimas ir greičio testas.

main.cpp - meniu.

Makefile - kompiliavimas su make.




## Versijos

### v.pradinė

Pirmoji versija. Studento duomenys saugomi struktūroje, ND skaičius nežinomas iš anksto (baigiama tuščia eilute). Galutinis balas skaičiuojamas vidurkiu ir mediana. Pažymius galima generuoti atsitiktinai, yra meniu.

### v.pradinė.1

Pridėtas duomenų nuskaitymas iš failo kursiokai.txt.

### v0.1

Studentai rūšiuojami pagal pavardę, stulpeliai išlygiuoti. Kai studentų daug, rezultatai rašomi į failą. Pridėtas įvesties tikrinimas (raidės vietoj skaičių). Programa atidaro dėstytojo pateiktus testavimo failus.

### v0.2

Kodas išskaidytas į .h ir .cpp failus. Programa generuoja 5 failus, dalina studentus į vargšiukus ir kietiakus, išveda juos į du failus ir matuoja kiekvieno etapo laiką. Rūšiavimo kriterijų pasirenka vartotojas.

Testuota su AMD Ryzen 5 3600X, 16 GB RAM, SSD. Laikai sekundėmis, 3 testų vidurkis, rūšiuota pagal pavardę:

| Įrašų | Nuskaitymas | Dalijimas | Rūšiavimas | Išvedimas | Iš viso |
|---|---|---|---|---|---|
| 1 000 | 0.005 | 0.000 | 0.0003 | 0.004 | 0.010 |
| 10 000 | 0.047 | 0.001 | 0.003 | 0.015 | 0.066 |
| 100 000 | 0.469 | 0.007 | 0.035 | 0.167 | 0.678 |
| 1 000 000 | 4.672 | 0.101 | 0.533 | 1.467 | 6.774 |
| 10 000 000 | 47.073 | 0.842 | 6.967 | 14.828 | 69.710 |

Daugiausiai laiko užima nuskaitymas. Padidinus įrašų 10 kartų, laikas irgi išauga maždaug 10 kartų.

### v0.3

Programa veikia su std::vector ir std::list. Funkcijos padarytos šablonais (template), kad tas pats kodas tiktų abiem konteineriams. Įvedant ranka parodomas studento adresas atmintyje.

Testuota su MacBook Air M4, 16 GB RAM, SSD. Su 10 000 000 įrašų:

| Etapas | vector | list |
|---|---|---|
| Nuskaitymas | 11.938 | 11.899 |
| Dalijimas | 0.171 | 0.325 |
| Rūšiavimas | 1.092 | 0.769 |
| Išvedimas | 2.541 | 2.545 |
| Iš viso | 15.742 | 15.538 |

Dalijimas greitesnis su vector, nes jo elementai atmintyje yra vienas šalia kito. Rūšiavimas greitesnis su list, nes perkeliamos tik rodyklės, o ne patys objektai. Bendras laikas beveik vienodas.

![Adresai](img/adresai.png)

### v1.0

Realizuotos 3 studentų dalijimo strategijos abiem konteineriams, pridėtas Makefile, sutvarkyta repozitorija. Failų generavimas pagreitintas (eilutė surenkama į vieną string ir įrašoma vienu kartu), failai uždaromi prieš matuojant laiką. Strategijų tyrimas aprašytas žemiau.

## v1.0 dalijimo strategijų tyrimas

1 strategija: studentai kopijuojami į du naujus konteinerius (vargšiukai ir kietiakai), o pradinis lieka. Taip kiekvienas studentas atmintyje yra du kartus, todėl ši strategija neefektyvi atminties atžvilgiu.

2 strategija: naudojamas tik vienas naujas konteineris. Vargšiukas nukopijuojamas į jį ir ištrinamas iš pradinio su erase, todėl pradiniame lieka tik kietiakai.

3 strategija: ta pati 2 strategija, tik su std::partition. partition vienu perėjimu perkelia kietiakus į priekį, o vargšiukus į galą. Tada vargšiukai nukopijuojami su assign ir ištrinami vienu erase nuo ribos iki galo. Iš pasiūlytų algoritmų pasirinkau partition, nes jis viską padaro per vieną perėjimą, o tvarka nesvarbi, nes po to vis tiek rūšiuojama. Būtų galima naudoti ir remove_copy_if su remove_if, bet tada konteineris pereinamas du kartus.

Testuota su MacBook Air M4, 16 GB RAM, SSD, macOS Tahoe 26.6.2. Testuota su anksčiau sugeneruotais failais, kiekvienas failas 3 kartus, laikai yra vidurkis sekundėmis. Rūšiuota pagal pavardę.

### v1.1

Struktūra Studentas pakeista klase. Duomenys (vardas, pavardė, ND, egzaminas ir galutiniai balai) dabar yra private, todėl nuskaityti jų iš išorės pakeisti negalima, galima tik perskaityti per getterius (vardas(), pavarde(), galVid() ir t.t.). Studentas sukuriamas konstruktoriumi, kuris iš karto apskaičiuoja galutinius balus, todėl objektas niekada nebūna neužpildytas. Visa studento sąsaja yra vienoje klasėje studentas.h faile.

Klasėje realizuoti: numatytasis konstruktorius, konstruktorius su parametrais, kopijavimo konstruktorius, kopijavimo priskyrimo operatorius ir destruktorius.

Rezultatų išvedimas į failą pagreitintas: vietoj daug << su setw kiekviena eilutė suformuojama su snprintf ir įrašoma vienu kartu.

Ši versija yra naujoje repozitorijoje. Ji sukurta iš senosios, kad išliktų visa git istorija iki v1.0:

    git clone --mirror https://github.com/b4rtak/v0.1.git kopija.git
    cd kopija.git
    git remote set-url origin https://github.com/b4rtak/v1.1.git
    git push --mirror

### Dalijimo į dvi grupes laikas

| Įrašų | 1 str. vector | 1 str. list | 2 str. vector | 2 str. list | 3 str. vector | 3 str. list |
|---|---|---|---|---|---|---|
| 1 000 | 0.000086 | 0.000031 | 0.000499 | 0.000170 | 0.000015 | 0.000159 |
| 10 000 | 0.000161 | 0.000133 | 0.047164 | 0.000134 | 0.000079 | 0.000140 |
| 100 000 | 0.001185 | 0.001527 | 5.119750 | 0.001226 | 0.000611 | 0.001417 |
| 1 000 000 | 0.017665 | 0.018717 | - | 0.012102 | 0.007082 | 0.014314 |
| 10 000 000 | 0.222063 | 0.243093 | - | 0.127996 | 0.083838 | 0.158706 |

2 strategijos su vector 1 000 000 ir 10 000 000 įrašų netestavau, nes jau su 100 000 įrašų tai truko apie 5 sekundes, o su milijonu būtų trukę valandas.

### Bendras programos laikas

| Įrašų | 1 str. vector | 1 str. list | 2 str. vector | 2 str. list | 3 str. vector | 3 str. list |
|---|---|---|---|---|---|---|
| 1 000 | 0.0054 | 0.0032 | 0.0232 | 0.0019 | 0.0050 | 0.0032 |
| 10 000 | 0.0191 | 0.0141 | 0.0616 | 0.0142 | 0.0182 | 0.0145 |
| 100 000 | 0.1422 | 0.1457 | 5.2666 | 0.1505 | 0.1453 | 0.1445 |
| 1 000 000 | 1.5087 | 1.5382 | - | 1.4861 | 1.5373 | 1.5189 |
| 10 000 000 | 15.7065 | 15.6414 | - | 15.1507 | 15.9576 | 15.6052 |

### Išvados

Su vector greičiausia yra 3 strategija. Su 10 000 000 įrašų ji padalina per 0.084 s, o 1 strategija per 0.222 s, tai yra apie 2.6 karto greičiau.

2 strategija su vector yra labai lėta. Kiekvienas erase iš vektoriaus vidurio paslenka visus toliau esančius elementus, todėl padidinus įrašų 10 kartų laikas išauga apie 100 kartų (10 000 įrašų - 0.047 s, 100 000 - 5.1 s).

Su list greičiausia yra 2 strategija. Sąraše erase tik perjungia rodykles tarp gretimų elementų, todėl trynimas greitas. Su 10 000 000 įrašų ji padalina per 0.128 s, kai 1 strategija per 0.243 s. 3 strategija su list lėtesnė už 2, nes partition sąraše keičia vietomis pačius studentų objektus.

Bendras programos laikas beveik nepriklauso nuo strategijos, nes apie 75% laiko užima failo nuskaitymas. Dalijimas yra mažiausia programos dalis, bet būtent ten strategijos ir konteinerio pasirinkimas labiausiai keičia rezultatą.


### Testų nuotraukos

1 strategija:

![1 strategija a](img/strategija1-a.png)

![1 strategija b](img/strategija1-b.png)

2 strategija:

![2 strategija a](img/strategija2-a.png)

![2 strategija b](img/strategija2-b.png)

3 strategija:

![3 strategija a](img/strategija3-a.png)

![3 strategija b](img/strategija3-b.png)


## v1.1 struct ir class palyginimas

Lyginama v1.0 (struct) ir v1.1 (class) programa: vector konteineris, 3 strategija (greičiausia), rūšiavimas pagal pavardę, failai su 100 000 ir 1 000 000 įrašų. Abiem versijoms naudoti tie patys failai, kiekvienas testas kartotas 3 kartus, lentelėse vidurkis sekundėmis. Kompiliuota su -O2.

Testuota su MacBook Air M4, 16 GB RAM, SSD.

### 1 000 000 įrašų

| Etapas | struct | class |
|---|---|---|
| Nuskaitymas | 1.1567 | 1.2046 |
| Dalijimas | 0.0072 | 0.0244 |
| Rūšiavimas | 0.1222 | 0.2635 |
| Išvedimas | 0.2452 | 0.1877 |
| Iš viso | 1.5313 | 1.6801 |

### 100 000 įrašų

| Etapas | struct | class |
|---|---|---|
| Nuskaitymas | 0.1212 | 0.1253 |
| Dalijimas | 0.0006 | 0.0020 |
| Rūšiavimas | 0.0108 | 0.0220 |
| Išvedimas | 0.0237 | 0.0202 |
| Iš viso | 0.1563 | 0.1696 |

Klasės versija apie 10% lėtesnė. Labiausiai skiriasi dalijimas (apie 3.4 karto lėčiau) ir rūšiavimas (apie 2.2 karto lėčiau). Abiejuose etapuose studentai keičiami vietomis (partition ir sort). Kai klasėje parašomas savo kopijavimo konstruktorius, priskyrimas ir destruktorius, kompiliatorius nebesukuria perkėlimo (move) konstruktoriaus ir priskyrimo, todėl objektai ne perkeliami, o kopijuojami. Be to, klasė saugo ND pažymius, nes jų keisti negalima, o struct versija juos ištrindavo, todėl kopijuoti reikia daugiau duomenų.

Išvedimas klasės versijoje greitesnis, nes eilutė formuojama su snprintf ir įrašoma vienu kartu.


## Optimizavimo flag'ų tyrimas

Abi versijos sukompiliuotos su -O1, -O2 ir -O3. Laikas yra visos programos laikas (Iš viso), 3 testų vidurkis sekundėmis. Dydis yra sukompiliuoto programos failo dydis baitais.

| Versija | Flag'as | 100 000 įrašų | 1 000 000 įrašų | Failo dydis (B) |
|---|---|---|---|---|
| struct | -O1 | 0.1571 | 1.5354 | 85 992 |
| struct | -O2 | 0.1563 | 1.5313 | 85 752 |
| struct | -O3 | 0.1552 | 1.5430 | 85 320 |
| class | -O1 | 0.1720 | 1.6907 | 86 584 |
| class | -O2 | 0.1696 | 1.6801 | 86 440 |
| class | -O3 | 0.1715 | 1.6959 | 85 704 |

Optimizavimo lygis beveik neturi įtakos greičiui, skirtumai mažesni nei 1%, todėl jie panašūs į matavimo paklaidą. Daugiausiai laiko užima failo nuskaitymas, kur dirba standartinės bibliotekos funkcijos (getline, istringstream), kurios jau yra sukompiliuotos ir mūsų flag'as jų neoptimizuoja.

Failo dydis irgi beveik nesikeičia (skiriasi mažiau nei 1.5%). Su šiuo kompiliatoriumi (clang Mac'e) -O3 failas net šiek tiek mažesnis. Klasės versijos failas šiek tiek didesnis, nes joje daugiau funkcijų (konstruktoriai, priskyrimas, destruktorius, getteriai).

Abiem atvejais su visais flag'ais struct versija yra greitesnė už class versiją.


### Testų nuotraukos

class -O1:

![class -O1](img/class-01.png)

class -O2:

![class -O2](img/class-02.png)

class -O3:

![class -O3](img/class-03.png)

struct -O1:

![struct -O1](img/struct-01.png)

struct -O2:

![struct -O2](img/struct-02.png)

struct -O3:

![struct -O3](img/struct-03.png)


## v1.2

Šioje versijoje `Studentas` klasei realizavau visus „Rule of three“ metodus ir perdengiau įvesties (`>>`) bei išvesties (`<<`) operatorius.

### Rule of three

Klasėje yra visi trys metodai. Jei klasėje aprašytas bent vienas iš jų, reikia aprašyti ir kitus du.

| Metodas | Kada iškviečiamas | Ką daro |
|---|---|---|
| Kopijavimo konstruktorius `Studentas(const Studentas&)` | `Studentas b(a);` | Sukuria naują objektą, kuris yra `a` kopija |
| Priskyrimo operatorius `operator=` | `c = a;` | Nukopijuoja `a` duomenis į jau sukurtą `c`, patikrina, ar nekopijuojama į save (`this != &kitas`) |
| Destruktorius `~Studentas()` | Kai objektas sunaikinamas (pvz. baigiasi blokas) | Išvalo namų darbų vektorių |

Meniu punkte **8** sukuriamas studentas `a`, tada `b` (kopijavimo konstruktoriumi) ir `c` (priskyrimu). Visi trys turi tuos pačius duomenis, bet skirtingus adresus atmintyje, vadinasi, tai atskiros kopijos.

![Rule of three](img/v12-rule3.png)

### Įvesties operatorius `>>`

`operator>>` nuskaito vieną eilutę formatu:
```
Vardas Pavarde nd1 nd2 ... ndN egzaminas
```
Paskutinis skaičius visada yra egzaminas, o visi kiti yra namų darbai. Nuskaičius iš karto apskaičiuojami galutiniai balai.

Tas pats operatorius naudojamas visiems trims įvesties būdams:

| Įvesties būdas | Meniu | Kaip veikia |
|---|---|---|
| Rankinis | 1 | Vartotojas įveda visą eilutę, ji nuskaitoma su `cin >> s` |
| Automatinis | 2 | Įvedamas tik vardas ir pavardė, programa prideda atsitiktinius pažymius ir eilutę nuskaito su `istringstream >> s` |
| Iš failo | 4 | Failas skaitomas eilutė po eilutės su `while (in >> s)` |

### Išvesties operatorius `<<`

`operator<<` išveda studento pavardę, vardą ir galutinius balus (pagal vidurkį ir medianą) lygiais stulpeliais. Kadangi jis rašo į bet kokį `ostream`, ta pati funkcija tinka ir ekranui, ir failui:

| Išvesties būdas | Kada | Kaip veikia |
|---|---|---|
| Į ekraną | Meniu 3, kai studentų ≤ 50 | `cout << s` |
| Į failą | Meniu 3, kai studentų > 50, ir spartos testuose | `ofstream f; f << s` |

Įvestis ranka bei automatiškai ir išvestis į ekraną:

![Ekranas](img/v12-ekranas.png)

Įvestis iš failo ir išvestis į failą:

![Failas](img/v12-failas.png)

![Rezultatų failas](img/v12-rezultatai.png)◊


## v1.5

Šioje versijoje vietoj vienos `Studentas` klasės padariau dvi: bazinę abstrakčią klasę `Zmogus` ir iš jos išvestinę klasę `Studentas`.

### Klasės

| Klasė | Failas | Kas joje yra |
|---|---|---|
| `Zmogus` (bazinė, abstrakti) | `zmogus.h` | Vardas, pavardė (`protected`), jų getteriai, virtualus destruktorius ir grynai virtuali funkcija `spausdinti()` |
| `Studentas` (išvestinė) | `studentas.h`, `studentas.cpp` | Namų darbai, egzaminas, galutiniai balai, Rule of three metodai, `>>` ir `<<` operatoriai, `spausdinti()` realizacija |

```cpp
class Zmogus {
protected:
    string vardas_;
    string pavarde_;
public:
    ...
    virtual ~Zmogus() {}
    virtual void spausdinti(ostream& out) const = 0;
};

class Studentas : public Zmogus { ... };
```

### Kodėl Zmogus abstrakti

`Zmogus` klasėje yra grynai virtuali funkcija `spausdinti(...) = 0`. Kol klasėje yra bent viena tokia funkcija, jos objekto sukurti negalima. `Studentas` šią funkciją realizuoja (`override`), todėl studentų objektus kurti galima.

Jei `main.cpp` meniu 9 dalyje atkomentuojama eilutė `Zmogus z;`, programa nesikompiliuoja:

![Klaida](img/v15-klaida.png)

Meniu 9 sukuriamas studentas, o jis išvedamas per `Zmogus` nuorodą (`Zmogus& zm = s; zm.spausdinti(cout);`). Kadangi funkcija virtuali, iškviečiama `Studentas` versija:

![Meniu 9](img/v15-meniu9.png)

### Rule of three po paveldėjimo

| Metodas | Kas pasikeitė |
|---|---|
| Konstruktoriai | Vardas ir pavardė perduodami bazinei klasei: `Zmogus(vardas, pavarde)` |
| Kopijavimo konstruktorius | Zmogaus dalis nukopijuojama per `Zmogus(kitas)` |
| Priskyrimo operatorius | Zmogaus dalis priskiriama per `Zmogus::operator=(kitas)` |
| Destruktorius | Pirmiausia `~Studentas()`, tada automatiškai `~Zmogus()` |

### Programos veikimas

Programa veikia taip pat kaip v1.2: įvestis ranka, automatiškai ir iš failo, išvestis į ekraną ir į failą, visi meniu punktai išliko. Pasikeitė tik klasių struktūra.

![Veikimas](img/v15-veikia.png)




## v2.0

Galutinė versija. Pridėjau Doxygen dokumentaciją ir unit testus.

### Dokumentacija

Dokumentaciją sugeneravau su Doxygen. Klasėms `Zmogus` ir `Studentas` prirašiau komentarus su `///` ir `@brief`, o nustatymai yra faile `Doxyfile`. HTML dokumentacija įkelta į repozitoriją, į aplanką `doxygen/html`.

| Failas / aplankas | Paskirtis |
|---|---|
| `Doxyfile` | Doxygen nustatymai (projekto pavadinimas, kalba, kur dėti rezultatą) |
| `doxygen/html` | Sugeneruota HTML dokumentacija |
| `doxygen/html/index.html` | Dokumentacijos pradžios puslapis |

Studentas klasės puslapis su paveldėjimo diagrama:

![Doxygen](img/v20-doxygen.png)

### Unit testai

Testams naudojau **doctest** framework'ą. Jį sudaro vienas failas `doctest.h`, todėl nieko papildomai diegti nereikia. Testai yra faile `testai.cpp`, o paleidžiami su `make test`.

| Testas | Ką tikrina |
|---|---|
| Vidurkis | `vidurkis({8, 9, 10})` lygu 9, tuščio vektoriaus vidurkis lygus 0 |
| Mediana | Medianą nelyginiam ir lyginiam elementų skaičiui |
| Konstruktorius | Ar teisingai apskaičiuojamas galutinis balas (0.4 · 9 + 0.6 · 7 = 7.8) |
| Kopijavimo konstruktorius | Ar kopija turi tuos pačius duomenis, bet kitą adresą |
| Priskyrimo operatorius | Ar `c = a` nukopijuoja vardą ir ND |
| Operatorius `>>` | Ar teisingai nuskaito vardą, ND ir egzaminą iš eilutės |
| Operatorius `<<` | Ar išvestyje yra pavardė ir galutinis balas |
| Kietiakas ar vargšiukas | Ar teisingai atskiriami studentai pagal balą 5 |

Visi 8 testai (19 patikrinimų) praėjo:

![Testai](img/v20-testai.png)

Unit testai reikalingi tam, kad pakeitus kodą būtų galima greitai patikrinti, ar niekas nesugedo, neperžiūrint visos programos rankiniu būdu.