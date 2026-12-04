#include "studentas.h"

Studentas::Studentas(const Studentas& kitas)
    :vardas_(kitas.vardas_),
    pavarde_(kitas.pavarde_),
    nd_(kitas.nd_),
    egzaminas_(kitas.egzaminas_) {}

Studentas& Studentas::operator=(const Studentas& kitas){
    if (this !=&kitas) {
        vardas_=kitas.vardas_;
        pavarde_=kitas.pavarde_;
        nd_=kitas.nd_;
        egzaminas_=kitas.egzaminas_;
    }
    return *this;
}
Studentas::~Studentas() {}

std::ostream& operator<<(std::ostream& isvestis, const Studentas& s) {
    isvestis<<s.getVardas()<<' '<<s.getPavarde();

    for (int pazymys : s.getNd()) {
        isvestis<<' '<<pazymys;
    }
    isvestis<<' '<<s.getEgzaminas();

    return isvestis;
}
