#ifndef STUDENTAS_H
#define STUDENTAS_H

#include "zmogus.h"
#include <string>
#include <vector>
#include <utility>
#include <ostream>
#include <istream>

/// @brief Studentas, kurio vardas ir pavardė saugomi bazinėje klasėje Zmogus.
class Studentas : public Zmogus {
private:
    std::vector<int> nd_; ///< Namų darbų pažymiai.
    int egzaminas_ = 0;    ///< Egzamino pažymys.

public:
    /// Sukuria studentą tuščiu vardu, pavarde ir pažymių sąrašu.
    Studentas() : Zmogus(), nd_(), egzaminas_(0) {}

    /// Sukuria studentą iš pateiktų duomenų.
    Studentas(std::string vardas, std::string pavarde,
              std::vector<int> nd, int egzaminas)
        : Zmogus(std::move(vardas), std::move(pavarde)),
          nd_(std::move(nd)),
          egzaminas_(egzaminas) {}

    /// Sukuria nepriklausomą kito studento kopiją.
    Studentas(const Studentas& kitas);

    /// Pakeičia esamo studento duomenis kito studento duomenų kopija.
    Studentas& operator=(const Studentas& kitas);

    /// Perkelia duomenis ir nustato šaltinio egzamino pažymį į 0.
    Studentas(Studentas&& kitas) noexcept
        : Zmogus(std::move(kitas)),
          nd_(std::move(kitas.nd_)),
          egzaminas_(std::exchange(kitas.egzaminas_, 0)) {}

    /// Perkelia duomenis į esamą objektą ir nustato šaltinio egzamino pažymį į 0.
    Studentas& operator=(Studentas&& kitas) noexcept {
        if (this != &kitas) {
            Zmogus::operator=(std::move(kitas));
            nd_ = std::move(kitas.nd_);
            egzaminas_ = std::exchange(kitas.egzaminas_, 0);
        }
        return *this;
    }

    /// Sunaikina studentą; demonstracijoje išveda naikinimo pranešimą.
    ~Studentas() override;

    /// Grąžina nuorodą, per kurią namų darbų pažymius galima tik skaityti.
    const std::vector<int>& getNd() const { return nd_; }

    /// Grąžina egzamino pažymį.
    int getEgzaminas() const { return egzaminas_; }

    /// Išveda vardą, pavardę, namų darbų pažymius ir egzamino pažymį.
    void spausdinti(std::ostream& isvestis) const override;
};

/// Išveda studento įrašą į pateiktą srautą ir grąžina tą patį srautą.
std::ostream& operator<<(std::ostream& isvestis, const Studentas& s);

/**
 * @brief Nuskaito vieną eilutę formatu: Vardas Pavardė ND1 ... Egzaminas.
 * @details Reikia bent vieno namų darbo pažymio. Visi pažymiai turi būti
 * sveikieji skaičiai nuo 0 iki 10. Jei įrašas netinkamas, nustatomas
 * srauto failbit, o studento duomenys nekeičiami.
 */
std::istream& operator>>(std::istream& ivestis, Studentas& s);

#endif