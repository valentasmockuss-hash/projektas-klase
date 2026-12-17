#ifndef STUDENTAS_H
#define STUDENTAS_H

#include <string>
#include <vector>
#include <utility>
#include <ostream>
#include <istream>

class Studentas {
private:
    std::string vardas_;
    std::string pavarde_;
    std::vector<int> nd_;
    int egzaminas_ = 0;

public:
    Studentas(): vardas_(""), pavarde_(""), nd_(), egzaminas_(0) {}
    Studentas(std::string vardas,
              std::string pavarde,
              std::vector<int> nd,
              int egzaminas)
        : vardas_(std::move(vardas)),
          pavarde_(std::move(pavarde)),
          nd_(std::move(nd)),
          egzaminas_(egzaminas) {}

    Studentas(const Studentas& kitas);
    Studentas& operator=(const Studentas& kitas);

    Studentas(Studentas&& kitas) noexcept
    : vardas_(std::move(kitas.vardas_)),
      pavarde_(std::move(kitas.pavarde_)),
      nd_(std::move(kitas.nd_)),
      egzaminas_(std::exchange(kitas.egzaminas_, 0)) {}

    Studentas& operator=(Studentas&& kitas) noexcept {
        if (this!=&kitas) {
            vardas_=std::move(kitas.vardas_);
            pavarde_=std::move(kitas.pavarde_);
            nd_=std::move(kitas.nd_);
            egzaminas_=std::exchange(kitas.egzaminas_, 0);
    }
    return *this;
}

    ~Studentas();
    
    const std::string& getVardas() const {
        return vardas_;
    }
    const std::string& getPavarde() const {
        return pavarde_;
    }
    const std::vector<int>& getNd() const {
        return nd_;
    }
    int getEgzaminas() const {
        return egzaminas_;
    }
};
std::ostream&operator<<(std::ostream& isvestis, const Studentas& s);
std::istream& operator>>(std::istream& ivestis, Studentas&s);
#endif