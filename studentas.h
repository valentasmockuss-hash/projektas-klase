#ifndef STUDENTAS_H
#define STUDENTAS_H

#include "zmogus.h"
#include <string>
#include <vector>
#include <utility>
#include <ostream>
#include <istream>

class Studentas : public Zmogus {
private:
    std::vector<int> nd_;
    int egzaminas_ = 0;

public:
    Studentas() = default;

    Studentas(std::string vardas,
              std::string pavarde,
              std::vector<int> nd,
              int egzaminas)
        : Zmogus(std::move(vardas), std::move(pavarde)),
          nd_(std::move(nd)),
          egzaminas_(egzaminas) {}

    Studentas(const Studentas& kitas);
    Studentas& operator=(const Studentas& kitas);

    Studentas(Studentas&&) noexcept = default;
    Studentas& operator=(Studentas&&) noexcept = default;

    ~Studentas() override;

    const std::vector<int>& getNd() const {
        return nd_;
    }
    int getEgzaminas() const {
        return egzaminas_;
    }
    void spausdinti(std::ostream& isvestis) const override;
};

std::ostream& operator<<(std::ostream& isvestis, const Studentas& s);
std::istream& operator>>(std::istream& ivestis, Studentas& s);

#endif