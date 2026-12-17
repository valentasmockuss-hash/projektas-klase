## v2.0 – dokumentacija ir automatiniai testai

Pagrindas – pataisyta v1.5 versija su abstrakčia klase `Zmogus`
ir iš jos paveldinčia klase `Studentas`. Pridėta Doxygen dokumentacija
ir automatiniai klasės testai su `doctest`.

### Kompiliavimas ir naudojimas („Windows“)

Reikia C++17 palaikančio `g++`, CMake, MinGW Make ir Git.
Pirmą kartą konfigūruojant testus CMake atsisiunčia `doctest` 2.4.11.

```powershell
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel 2
.\build\studentai.exe
```

Darbo pavyzdys: meniu rinktis `4` (skaityti failą), tada `1` (`vector`)
ir įvesti `strategiju_testas.txt`. Rezultatus parodo `2`, o `0` uždaro programą.

Norint įdiegti programą į vietinį aplanką:

```powershell
cmake --install build --prefix diegimas
.\diegimas\bin\studentai.exe
```

### Testų rezultatai

```powershell
.\build\studentu_testai.exe
ctest --test-dir build --output-on-failure
```

| Patikrinimas | Kas tikrinama | Rezultatas |
|---|---|---|
| `doctest` | Konstruktoriai, kopijavimas, perkėlimas, įvestis, išvestis, virtualus spausdinimas ir naikinimas | 10/10 |
| `CTest` | Kopijavimo demonstracija, paveldėjimo demonstracija ir visas `doctest` rinkinys | 3/3 |

CTest skaičiuoja visą `doctest` rinkinį kaip vieną iš trijų paleidžiamų patikrinimų.

![v2.0 testų rezultatai](vaizdai/testai_v20.png)

### Doxygen dokumentacija

Atsisiuntus projektą, naršyklėje atidaryti `doxygen/html/index.html`.
Skiltyje **Classes** pateikti `Studentas`, `Zmogus` ir jų metodų aprašai.
Norint sugeneruoti dokumentaciją iš naujo, projekto aplanke paleisti `doxygen Doxyfile`.

![Studentas klasės dokumentacija](vaizdai/doxygen_v20.png)

STUDENTŲ PAŽYMIŲ APDOROJIMAS 1.2

VERSIJOS PAKEITIMAI

V1.2 realizuota Studentas klasės trijų metodų taisyklė ir perkrauti įvesties bei išvesties operatoriai.

Išlieka pažymių skaičiavimas, vector ir list konteineriai, failų generavimas, skirstymo strategijos ir spartos tyrimas.

TRIJŲ METODŲ TAISYKLĖ

| Metodas | Paskirtis | Panaudojimo pavyzdys |
|---|---|---|
| Kopijavimo konstruktorius | Sukuria naują objektą, nukopijuodamas kito objekto laukus. | `Studentas b(a);` |
| Kopijavimo priskyrimas | Nukopijuoja duomenis į jau egzistuojantį objektą. Patikrina priskyrimą sau pačiam. | `b = a;` |
| Destruktorius | Vykdomas naikinant objektą. String ir vector nariai savo atmintį atlaisvina automatiškai. | Objekto gyvavimo srities pabaigoje. |

Metodai deklaruoti studentas.h ir realizuoti studentas.cpp.

Kopijuojant ND vektorių sukuriama atskira pažymių saugykla. Vieno studento pakeitimas nepakeičia jo kopijų.

Išlaikytos ir numatytosios perkėlimo operacijos su noexcept.

ĮVESTIES IR IŠVESTIES OPERATORIAI:

| Operatorius | Paskirtis | Pavyzdys |
|---|---|---|
| `operator>>` | Perskaito vieną studento įrašą iš įvesties srauto. | `cin >> s;` arba `srautas >> s;` |
| `operator<<` | Išveda studento duomenis į išvesties srautą. | `cout << s;` arba `failas << s;` |

Abu operatoriai grąžina nuorodą į srautą.

Studento įrašo formatas:

```text
Vardas Pavarde ND1 ND2 ... Egzaminas
```

Pavyzdys:

```text
Jonas Jonaitis 2 4 6
```

Šiame įraše ND pažymiai yra 2 ir 4, egzaminas — 6.

Įvesties operatorius reikalauja vardo, pavardės, bent vieno ND pažymio ir egzamino. Pažymiai turi būti sveikieji skaičiai nuo 0 iki 10.

Netinkamai įvesčiai nustatomas failbit. Studento objektas pakeičiamas tik sėkmingai patikrinus visą įrašą.

Išvesties operatorius neprideda naujos eilutės: ją nurodo kvietėjas.

ĮVESTIES IR IŠVESTIES NAUDOJIMAS PROGRAMOJE

| Veiksmas | Realizacija |
|---|---|
| Rankinis įvedimas | 1 meniu punkte visa studento eilutė skaitoma naudojant `cin >> s`. Po netinkamos įvesties leidžiama kartoti. |
| Automatinis generavimas | 3 punkte sugeneruojami vieno studento pažymiai. 6 punkte sugeneruojamas studentų failas, įrašai išvedami su `failas << s`. |
| Skaitymas iš failo | 4 punkte perskaitoma antraštė, o duomenų eilutės apdorojamos naudojant `srautas >> s`. Tikrinamas ND skaičiaus atitikimas antraštei. |
| Išvedimas į ekraną | Įvestas studentas išvedamas naudojant `cout << s`. 2 punkte pateikiama galutinių balų lentelė. |
| Išvedimas į failą | Generuojami studentų įrašai naudoja `operator<<`. 5 punkte išsaugoma rezultatų lentelė, 7 punkte — suskirstytos grupės. |

Galutinių balų lentelės išvedamos atskiromis formatavimo funkcijomis. Operatorius << išveda studento pradinius duomenis.

KOMPILIAVIMAS IR PALEIDIMAS

Reikalingas C++17 palaikantis g++.

Pagrindinė programa:

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic v0.1_projektas.cpp funkcijos.cpp studentas.cpp -o studentai.exe
.\studentai.exe
```

Trijų metodų demonstracija:

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -DSTUDENTAS_DEMO demonstracija.cpp studentas.cpp -o studentas_demo.exe
.\studentas_demo.exe
```

STUDENTAS_DEMO parinktis įjungia destruktoriaus pranešimus. Pagrindinė programa kompiliuojama be šios parinkties.

CMAKE WINDOWS 

Reikalingi CMake, g++ ir mingw32-make.

```powershell
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
cmake --install build --prefix "$PWD/diegimas"
```

Paleidimas:

```powershell
.\diegimas\bin\studentai.exe
.\diegimas\bin\studentas_demo.exe
```

DEMONSTRACIJA IR PATIKROS

| Patikra | Tikėtinas rezultatas |
|---|---|
| Kopijavimo konstruktorius | Naujas objektas turi originalo duomenis. |
| Kopijavimo priskyrimas | Esamas objektas gauna originalo duomenis. |
| Originalo pakeitimas | Anksčiau sukurtos kopijos nepasikeičia. |
| ND saugyklų palyginimas | Dviejų kopijų ND vektorių duomenų adresai skiriasi. |
| Priskyrimas sau pačiam | Duomenys išlieka tokie patys. |
| Bloko pabaiga | Sunaikinami keturi studentai, išvedami keturi destruktoriaus pranešimai. |
| Įrašas `Jonas Jonaitis 2 4 11` | Atmetamas, nes egzaminas viršija 10. |
| Įrašas `Jonas Jonaitis 2 4 6` | Priimamas, galutinis balas pagal vidurkį ir medianą yra 4.80. |

Demonstracijoje objektai sunaikinami atvirkštine jų sukūrimo tvarka. Sėkmingos demonstracijos grąžinimo kodas — 0.

TRIJŲ METODŲ DEMONSTRACIJA

![Kopijavimo, priskyrimo ir destruktoriaus demonstracija](vaizdai/v12_demonstracija.png)

RANKINIO ĮVEDIMO TIKRINIMAS

![Netinkama ir teisinga studento įvestis](vaizdai/v12_ivestis.png)

BANDOMASIS FAILAS:

Failo strategiju_testas.txt turinys:

```text
Vardas Pavarde ND1 Egzaminas
Jonas Jonaitis 2 2
Ona Onaite 8 8
Petras Petraitis 5 5
```

Nuskaičius ir suskirsčius pagal vidurkį turi būti 1 vargšiukas ir 2 kietiakai. Lygiai 5 balus gavęs studentas priskiriamas kietiakams.




STUDENTU PAZYMIU APDOROJIMAS 1.1

KAS PAKEISTA 1.1

Ankstesnė `Studentas` struktūra pakeista klase.

Vardas, pavardė, namų darbai ir egzaminas laikomi privačiuose laukuose.
Duomenys perskaitomi per `getVardas()`, `getPavarde()`, `getNd()` ir `getEgzaminas()`.
Realizuotas numatytasis konstruktorius ir konstruktorius su duomenimis.
Kopijavimo, perkėlimo operacijos ir destruktorius apibrėžti naudojant `= default`.
`string` ir `vector` patys atlaisvina savo valdomą atmintį.
Įvedimas, generavimas ir failų skaitymas studentus sukuria per konstruktorių naudodami `emplace_back`.
Išliko `vector`, `list` ir ankstesnės skirstymo strategijos.


KOMPILIAVIMAS IR PALEIDIMAS

Reikalingas C++17 palaikantis g++

Projekto aplanke, windows powershell terminale:

g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic v0.1_projektas.cpp funkcijos.cpp -o studentai.exe
.\studentai.exe

Kompiliavimas ir įdiegimas su CMake:

powershell
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
cmake --install build --prefix "$PWD/diegimas"
.\diegimas\bin\studentai.exe

CMake būdu taip pat reikalingas mingw32-make

STRUCT IR KLASES SPARTOS PALYGINIMAS:

Tyrimo sąlygos:


Failų dydžiai: 100 000 ir 1 000 000 studentų.
Konteineris: `vector`.
Galutinis balas skaičiuojamas pagal namų darbų vidurkį.
Skirstymas: strategija `0`, naudojanti `std::partition`.
Strategija pasirinkta pagal ankstesnių `vector` skirstymo matavimų rezultatus.
Optimizavimo lygiai: `-O1`, `-O2`, `-O3`.
Kiekvienas derinys išbandytas tris kartus, prieš kiekvieną bandymą failas nuskaitomas iš naujo.
Lentelėse pateikiami trijų bandymų aritmetiniai vidurkiai sekundėmis.
Bendras laikas apima skaitymą, skirstymą ir abiejų grupių įrašymą į failus.

BENDRAS VYKDYMO LAIKAS:

| Studentų skaičius | Optimizavimas | Struct, s | Klasė, s |
|---:|:---:|---:|---:|
| 100 000 | O1 | 0.669423 | 0.743002 |
| 100 000 | O2 | 0.687331 | 1.062982 |
| 100 000 | O3 | 0.678838 | 0.719503 |
| 1 000 000 | O1 | 6.518759 | 6.618075 |
| 1 000 000 | O2 | 6.437180 | 7.065308 |
| 1 000 000 | O3 | 6.493816 | 6.498690 |

STUDENTU SKIRSTYMO LAIKAS:

| Studentų skaičius | Optimizavimas | Struct, s | Klasė, s |
|---:|:---:|---:|---:|
| 100 000 | O1 | 0.004655 | 0.006839 |
| 100 000 | O2 | 0.005768 | 0.009003 |
| 100 000 | O3 | 0.005311 | 0.007411 |
| 1 000 000 | O1 | 0.047669 | 0.049680 |
| 1 000 000 | O2 | 0.048369 | 0.054540 |
| 1 000 000 | O3 | 0.045392 | 0.049258 |

VYKDOMUJU FAILU DYDZIAI:

Dydžiai pateikti baitais

| Optimizavimas | Struct EXE, baitais | Klasės EXE, baitais |
|:---:|---:|---:|
| O1 | 282587 | 290851 |
| O2 | 261183 | 265590 |
| O3 | 290693 | 296115 |

IŠVADOS:

Šiuose bandymuose klasės versija buvo lėtesnė už struct versiją, tačiau skirtumas priklausė nuo optimizavimo lygio ir failo dydžio.

Su milijonu studentų ir O3 bendras vykdymo laikas beveik sutapo: struct versijos 6.493816s, klasės 6.498690s.

Klasės versija abiem failų dydžiams mažiausią bendrą laiką pasiekė su O3. Struct versijai su milijonu studentų greičiausias buvo O2.

O2 klasės bandymuose užfiksuotas ilgesnis skaitymas. 100 000 studentų skaitymas vidutiniškai truko 0.890679s, o struct versijoje — 0.528752s. 

Mažiausi EXE failai abiem realizacijoms gauti naudojant O2.

MATAVIMU FAILAI:

`matavimai_struct_O1.txt`
`matavimai_struct_O2.txt`
`matavimai_struct_O3.txt`
`matavimai_klase_O1.txt`
`matavimai_klase_O2.txt`
`matavimai_klase_O3.txt`
`dydziai_struct.txt`
`dydziai_klase.txt`

Struct matavimų versija: commit `baf413e`.
Klasės matavimų versija: commit `8f3f90f`.








STUDENTŲ GALUTINIO BALO SKAIČIAVIMAS

C++17 programa studentų pažymiams apdoroti, studentams suskirstyti į grupes ir skirtingų skirstymo strategijų spartai palyginti.

Galutinis balas= 0.4 * namų darbų rezultatas + 0.6 * egzamino pažymys.

ND rezultatas skaičiuojamas pagal vidurkį arba medianą.
Galtuinis balas <5.0: vargšiukai
Galutinis balas >=5.0: kietiakai




VERSIJOS

Pradinė: rankinis studentų įvedimas, atsitiktiniai pažymiai, vidurkis, mediana.

v0.1: Duomenų skaitymas iš failo, rikiavimas pagal vardą arba pavardę, rezultatų išsaugojimas.

v0.2: Kodas išskaidytas į failus, pridėtas failų generavimas, grupių skirstymas, spartos tyrimas.

v0.3: Pridėtas list konteineris, sulyginta sparta tarp vector ir list, studento adresas atminty.

v1.0: Trys skirstymo strategijos abiem konteineriams, pridėtas cmake.




PROJEKTO FAILAI

v0.1_projektas.cpp - pagrindinė funkcija ir programos meniu.

studentas.h - Studentas truktūra.

funkcijos.h - Funkcijų deklaracijos.

funkcijos.cpp - įvedimas, skaičiavimai, failai, strategijos, spartos tyrimas.

CMakeLists.txt - kompiliavimas ir įdiegimas

strategiju_testas.txt - skirstymo teisingumui patikrinti kodo rašymo metu.

matavimai.txt - ankstesnių versijų matavimų rezultatai.

matavimai_v10.txt - v1.0 bandymai ir trijų bandymų vidurkiai.



KOMPILIAVIMAS IR DIEGIMAS WINDOWS APPLINKOJE

CMake 3.16 arba naujesnis, C++17 palaikantis g++ ir mingw32-make.

Projekto aplanke vykdyti:

cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
cmake --install build --prefix "$PWD/diegimas"
.\diegimas\bin\studentai.exe



NAUDOJIMAS(meniu punktai)

1 - Įvesti studentą į vector arba list.
2 -  Parodyti vector studentų rezultatus, pasirinkti skaičiavimo ir rikiavimo būdą.
3 - Sugeneruoti vieno studento pažymius ir pridėti jį į vector.
4 - Nuskaityti failą į pasirinktą konteinerį, pakeičiant ankstesnį jo turinį.
5 - Išsaugoti vector rezultatus faile rezultatai.txt.
6 - Sugeneruoti pasirinkto dydžio studentų failą.
7 - Pasirinkti konteinerį ir strategiją, suskirstyti studentus ir išsaugoti grupes.
8 - Atlikti pasirinkto failo, konteinerio ir strategijos spartos tyrimą.'
0 -  Baigti programą.

Rankiniu būdu vedami pažymiai nuo 0 iki 10. Namų darbų įvedimą baigia tuščia eilutė, būtinas bent vienas pažymys.

Grupės rašomos į vargsiukai.txt ir kietiakai.txt. Ankstesnis rezultatų failų turinys perrašomas.



SKIRSTYMO STRATEGIJOS

0 - v0.3 būdas su partition, abi grupės laikomos pradiniame konteinery.
1 - studentai kopijuojami į du naujus to paties tipo konteinerius, pradinis konteineris išsaugomas.
2 - sukuriamas vargsiuku konteineris, pradiniame lieka kietiakai. Vector naudoja pakeitimą paskutiniu elementu ir pop_back, list naudoja erase.
3 - optimizuota antra strategija. Vector naudoja partition ir perkėlimą su make_move_iterator, list naudoja splice.

Po antros ar trečios strategijos pradiniame konteineryje lieka tik kietiakai. Norint pakartoti palyginimą su visais studentais, failą reikia nuskaityti iš naujo.

Spartos tyrime duomenys prieš kiekvieną bandymą automatiškai nuskaitomi iš naujo. Atliekami trys bandymai ir apskaičiuojami aritmetiniai vidurkiai.



v1.0 SPARTOS TYRIMAS

Galutinis balas skaičiuotas pagal namų darbų vidurkį.

Kiekvienam studentui sugeneruota 10 pažymių ir egzamino pažymys.

Abu konteineriai ir visos strategijos naudojo to paties dydžio failus.

Prieš kiekvieną bandymą failas nuskaityttas iš naujo.

Kiekvienas variantas išbandytas 3 kartus. Iš viso atlikta 120 bandymų su 5 failais.

Laikas matuotas su std::chrono::steady_clock. Generavimo laikas neįtrauktas.

Lentelėse pateikti trijų bandymū aritmetiniai vidkurkiai sekundėmis.



GRUPIŲ SKAIČIŲ PATIKRA

| Studentų | Vargšiukų | Kietiakų |
| ---: | ---: | ---: |
| 1000 | 430 | 570 |
| 10000 | 4102 | 5898 |
| 100000 | 41400 | 58600 |
| 1000000 | 413349 | 586651 |
| 10000000 | 4131970 | 5868030 |

(Lentelei spausti ctrl+shift+v)



VECTOR REZULTATAI

| Studentų | Strategija | Skaitymas, s | Skirstymas, s | Įrašymas, s | Bendras laikas, s |
| ---: | ---: | ---: | ---: | ---: | ---: |
| 1000 | 0 | 0.013994 | 0.000082 | 0.008066 | 0.022141 |
| 1000 | 1 | 0.008180 | 0.000344 | 0.007178 | 0.015702 |
| 1000 | 2 | 0.008287 | 0.000229 | 0.008583 | 0.017099 |
| 1000 | 3 | 0.008727 | 0.000126 | 0.007335 | 0.016188 |
| 10000 | 0 | 0.063154 | 0.000715 | 0.018725 | 0.082595 |
| 10000 | 1 | 0.063967 | 0.003041 | 0.018893 | 0.085901 |
| 10000 | 2 | 0.065642 | 0.002561 | 0.018639 | 0.086841 |
| 10000 | 3 | 0.062539 | 0.000718 | 0.017253 | 0.080510 |
| 100000 | 0 | 0.552135 | 0.005446 | 0.157043 | 0.714625 |
| 100000 | 1 | 0.547481 | 0.025098 | 0.154933 | 0.727511 |
| 100000 | 2 | 0.551783 | 0.016920 | 0.156047 | 0.724749 |
| 100000 | 3 | 0.567604 | 0.007251 | 0.161185 | 0.736040 |
| 1000000 | 0 | 6.095827 | 0.062523 | 1.877454 | 8.035804 |
| 1000000 | 1 | 5.801925 | 0.313313 | 1.941759 | 8.056998 |
| 1000000 | 2 | 5.806269 | 0.157126 | 1.768512 | 7.731907 |
| 1000000 | 3 | 5.853694 | 0.122993 | 1.827192 | 7.803880 |
| 10000000 | 0 | 54.329688 | 0.787249 | 16.420619 | 71.537556 |
| 10000000 | 1 | 52.251440 | 4.248384 | 17.365183 | 73.865008 |
| 10000000 | 2 | 51.766811 | 1.373284 | 15.999755 | 69.139850 |
| 10000000 | 3 | 51.757495 | 0.824579 | 15.298396 | 67.880469 |

(Lentelei spausti ctrl+shift+v)




LIST REZULTATAI

| Studentų | Strategija | Skaitymas, s | Skirstymas, s | Įrašymas, s | Bendras laikas, s |
| ---: | ---: | ---: | ---: | ---: | ---: |
| 1000 | 0 | 0.009281 | 0.000146 | 0.005958 | 0.015385 |
| 1000 | 1 | 0.007937 | 0.000381 | 0.004929 | 0.013247 |
| 1000 | 2 | 0.006639 | 0.000224 | 0.007401 | 0.014264 |
| 1000 | 3 | 0.007063 | 0.000071 | 0.005928 | 0.013062 |
| 10000 | 0 | 0.058720 | 0.001073 | 0.019642 | 0.079435 |
| 10000 | 1 | 0.059310 | 0.003496 | 0.018285 | 0.081091 |
| 10000 | 2 | 0.059104 | 0.001569 | 0.017405 | 0.078078 |
| 10000 | 3 | 0.066955 | 0.000922 | 0.021084 | 0.088961 |
| 100000 | 0 | 0.555127 | 0.009834 | 0.162863 | 0.727825 |
| 100000 | 1 | 0.551238 | 0.032683 | 0.159492 | 0.743414 |
| 100000 | 2 | 0.583628 | 0.021314 | 0.183024 | 0.787966 |
| 100000 | 3 | 0.794538 | 0.010188 | 0.218998 | 1.023725 |
| 1000000 | 0 | 6.279823 | 0.155884 | 2.053582 | 8.489289 |
| 1000000 | 1 | 5.832316 | 0.346133 | 1.861438 | 8.039886 |
| 1000000 | 2 | 5.826677 | 0.184329 | 1.875676 | 7.886682 |
| 1000000 | 3 | 5.802353 | 0.059867 | 1.857294 | 7.719514 |
| 10000000 | 0 | 52.045565 | 1.113439 | 15.523605 | 68.682609 |
| 10000000 | 1 | 52.206197 | 3.974090 | 17.066132 | 73.246420 |
| 10000000 | 2 | 52.220960 | 1.670229 | 15.641151 | 69.532340 |
| 10000000 | 3 | 52.642286 | 0.672492 | 17.550633 | 70.865410 |

(Lentelei spausti ctrl+shift+v)




IŠVADOS

Visuose dydžiuose antra strategija skirstė greičiau už pirmą abiem konteineriams. Trečia buvo greičiausia.

Su 10 mln. studentų vector skirstymas sutrumpėjo nuo 1.373284s antroje startegijoje iki 0.824579s trečioje. List sutrumpėjo nuo 1.670229s iki 0.672492s.

Ankstesnis vector būdas (0) skirstė per 0.787249s. Jis abi grupes palieka viename konteineryje, todėl jo atliekamas darbas skiriasi nuo trečios strategijos, kuri dar suformuoja atskirą vargsiuku konteinerį.



EKRANO NUOTRAUKOS

![Kompiliavimas ir paleidimas](vaizdai/paleidimas.png)

![Spartos tyrimo rezultatas](vaizdai/matavimai.png)


# Studentų pažymių apdorojimas — v1.5

## Versijos pakeitimai

V1.5 sukurta abstrakti bazinė klasė Zmogus. Studentas klasė viešai paveldi iš Zmogus ir išlaiko v1.2 logiką, trijų metodų taisyklę, įvesties ir išvesties operatorius.

## Klasių sandara

| Klasė | Paskirtis | Duomenys |
|---|---|---|
| `Zmogus` | Abstrakti bazinė klasė bendriems žmogaus duomenims ir spausdinimo sąsajai. | Vardas ir pavardė. |
| `Studentas` | Konkreti išvestinė klasė, papildanti žmogaus duomenis pažymiais. | ND pažymiai ir egzaminas. Vardas bei pavardė paveldimi. |

```cpp
class Studentas : public Zmogus
```

Bazinės klasės duomenys yra privatūs. Jie perskaitomi per viešus getVardas ir getPavarde metodus.


## Abstraktumas ir virtualūs metodai

Zmogus klasėje deklaruotas grynas virtualus metodas:

```cpp
virtual void spausdinti(std::ostream& isvestis) const = 0;
```

Dėl šio metodo Zmogus klasė yra abstrakti ir jos objekto tiesiogiai sukurti negalima.

Studentas klasė pateikia realizaciją:

```cpp
void spausdinti(std::ostream& isvestis) const override;
```

Override leidžia kompiliatoriui patikrinti, ar metodas teisingai perrašo bazinės klasės virtualų metodą.

Spausdinimas veikia ir per bazinės klasės nuorodą ar rodyklę. Kai ji nurodo Studentas objektą, vykdoma Studentas::spausdinti realizacija.

Bazinės klasės destruktorius virtualus:

```cpp
virtual ~Zmogus() noexcept {
#ifdef STUDENTAS_DEMO
    std::cout << "[Zmogus] Naikinama bazine dalis\n";
#endif
}
```

Tai leidžia teisingai sunaikinti Studentas objektą per Zmogus tipo rodyklę.

## Trijų metodų taisyklė išvestinėje klasėje

| Metodas | V1.5 realizacija |
|---|---|
| Kopijavimo konstruktorius | `Zmogus(kitas)` nukopijuoja bazinę dalį, tada kopijuojami ND ir egzaminas. |
| Kopijavimo priskyrimas | Po priskyrimo sau patikros kviečiamas `Zmogus::operator=(kitas)`, tada priskiriami pažymiai. |
| Destruktorius | Sunaikinami Studentas nariai ir bazinė Zmogus dalis. String ir vector automatiškai atlaisvina savo valdomą atmintį. |

Kopijos turi atskiras ND pažymių saugyklas. Originalo pakeitimas nekeičia ankstesnių kopijų.

Abiejose klasėse rankiniu būdu realizuoti numatytieji,
kopijavimo ir perkėlimo konstruktoriai, priskyrimo operatoriai
bei destruktoriai. Perkėlimo operacijoms naudojami
std::move ir std::exchange.

## Išlikęs v1.2 veikimas

- Rankinis įvedimas viena eilute, naudojant operator>>.
- Netinkamų pažymių atmetimas ir galimybė įvestį kartoti.
- Automatinis pažymių ir studentų failų generavimas.
- Failų skaitymas į vector arba list.
- Galutinio balo skaičiavimas pagal ND vidurkį arba medianą.
- Trys studentų skirstymo strategijos.
- Rezultatų išvedimas į ekraną ir failus.
- Trijų metodų demonstracija ir spartos tyrimas.

Operatorius << perduoda spausdinimą virtualiam Studentas::spausdinti metodui.

Įrašo formatas išlieka:

```text
Vardas Pavarde ND1 ND2 ... Egzaminas
```

Pavyzdys:

```text
Jonas Jonaitis 2 4 6
```

## Projekto failai

| Failas | Paskirtis |
|---|---|
| `zmogus.h` | Abstrakti bazinė klasė. |
| `studentas.h` | Išvestinės klasės deklaracija. |
| `studentas.cpp` | Kopijavimas, priskyrimas, destruktorius, virtualus spausdinimas ir srautų operatoriai. |
| `funkcijos.cpp` | Įvedimas, failai, pažymių skaičiavimas, skirstymas ir spartos tyrimas. |
| `v0.1_projektas.cpp` | Pagrindinės programos meniu. |
| `demonstracija.cpp` | Trijų metodų ir kopijų nepriklausomumo demonstracija. |
| `paveldejimo_demo.cpp` | Abstraktumo, paveldėjimo ir virtualaus metodo demonstracija. |

## Kompiliavimas ir paleidimas

Reikalingas C++17 palaikantis g++.

### Pagrindinė programa

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic v0.1_projektas.cpp funkcijos.cpp studentas.cpp -o studentai.exe
.\studentai.exe
```

### Trijų metodų demonstracija

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -DSTUDENTAS_DEMO demonstracija.cpp studentas.cpp -o studentas_demo.exe
.\studentas_demo.exe
```

### Paveldėjimo demonstracija

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -DSTUDENTAS_DEMO paveldejimo_demo.cpp studentas.cpp -o paveldejimo_demo.exe
.\paveldejimo_demo.exe
```

STUDENTAS_DEMO įjungia destruktoriaus pranešimus demonstracijose.

### Draudimo sukurti Zmogus objektą demonstracija

```powershell
g++ -std=c++17 -DTIKRINTI_ABSTRAKTUMA -fsyntax-only paveldejimo_demo.cpp
```

Ši komanda specialiai turi baigtis kompiliavimo klaida, nes įjungia eilutę:

```cpp
Zmogus negalimas;
```


Įprastos programos kompiliuojamos be TIKRINTI_ABSTRAKTUMA parinkties.

### CMake Windows aplinkoje

Reikalingi CMake, g++ ir mingw32-make.

```powershell
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
cmake --install build --prefix "$PWD/diegimas"
```

Paleidžiamos programos:

```powershell
.\diegimas\bin\studentai.exe
.\diegimas\bin\studentas_demo.exe
.\diegimas\bin\paveldejimo_demo.exe
```
## V1.5 demonstracijų nuotraukos

### Paveldėjimas ir virtualūs metodai

![Paveldėjimas, virtualus spausdinimas ir objekto sunaikinimas](vaizdai/v15_paveldejimas.png)

### Abstrakčios klasės objekto kūrimo draudimas

Kompiliavimo klaida patvirtina, kad Zmogus objekto tiesiogiai sukurti negalima.

![Abstrakčios klasės objekto kūrimo klaida](vaizdai/v15_abstraktumas.png)