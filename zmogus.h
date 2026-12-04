#ifndef ZMOGUS_H
#define ZMOGUS_H

#include <string>
#include <utility>
#include <ostream>

class Zmogus {
private:
    std::string vardas_;
    std::string pavarde_;

protected:
    Zmogus()=default;

    Zmogus(std::string vardas, std::string pavarde)
        : vardas_(std::move(vardas)),
          pavarde_(std::move(pavarde)) {}

    Zmogus(const Zmogus&)=default;
    Zmogus& operator=(const Zmogus&)=default;

    Zmogus(Zmogus&&) noexcept=default;
    Zmogus& operator=(Zmogus&&) noexcept=default;

public:
    virtual ~Zmogus()=default;

    const std::string& getVardas() const {
        return vardas_;
    }

    const std::string& getPavarde() const {
        return pavarde_;
    }

    virtual void spausdinti(std::ostream& isvestis) const = 0;
};

#endif