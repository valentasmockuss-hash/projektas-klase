#ifndef ZMOGUS_H
#define ZMOGUS_H

#include <iostream>
#include <string>
#include <utility>

/// @brief Abstrakti bazinė klasė, sauganti vardą ir pavardę.

class Zmogus {
private:
    std::string vardas_;
    std::string pavarde_;

protected:
    Zmogus() : vardas_(""), pavarde_("") {}

    Zmogus(std::string vardas, std::string pavarde)
        : vardas_(std::move(vardas)),
          pavarde_(std::move(pavarde)) {}

    Zmogus(const Zmogus& kitas)
        : vardas_(kitas.vardas_),
          pavarde_(kitas.pavarde_) {}

    Zmogus& operator=(const Zmogus& kitas) {
        if (this != &kitas) {
            vardas_ = kitas.vardas_;
            pavarde_ = kitas.pavarde_;
        }
        return *this;
    }

    Zmogus(Zmogus&& kitas) noexcept
        : vardas_(std::move(kitas.vardas_)),
          pavarde_(std::move(kitas.pavarde_)) {}

    Zmogus& operator=(Zmogus&& kitas) noexcept {
        if (this != &kitas) {
            vardas_ = std::move(kitas.vardas_);
            pavarde_ = std::move(kitas.pavarde_);
        }
        return *this;
    }

public:
    virtual ~Zmogus() noexcept {
#ifdef STUDENTAS_DEMO
        std::cout << "[Zmogus] Naikinama bazine dalis\n";
#endif
    }

    const std::string& getVardas() const {
        return vardas_;
    }

    const std::string& getPavarde() const {
        return pavarde_;
    }
    
/// Išveda objekto duomenis į pateiktą srautą. Realizaciją pateikia išvestinė klasė.
    virtual void spausdinti(std::ostream& isvestis) const = 0;
};

#endif