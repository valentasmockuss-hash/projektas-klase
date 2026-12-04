#include "studentas.h"
#include <sstream>
#include <iostream>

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
Studentas::~Studentas() {
#ifdef STUDENTAS_DEMO
    std::cout<<"[Destruktorius] "<<vardas_<<' '<<pavarde_<<'\n';
#endif
}

std::ostream& operator<<(std::ostream& isvestis, const Studentas& s) {
    isvestis<<s.getVardas()<<' '<<s.getPavarde();

    for (int pazymys : s.getNd()) {
        isvestis<<' '<<pazymys;
    }
    isvestis<<' '<<s.getEgzaminas();

    return isvestis;
}

std::istream& operator>>(std::istream&ivestis, Studentas& s){
    std::string eilute;
    if(!std::getline(ivestis, eilute)) return ivestis;

    std::istringstream srautas(eilute);
    std::string vardas, pavarde, zodis;
    std::vector<int> pazymiai;

    if (!(srautas>>vardas>>pavarde)){
        ivestis.setstate(std::ios::failbit);
        return ivestis;
    }
    while(srautas>>zodis){
        std::istringstream pazymioSrautas(zodis);
        int pazymys;
        char papildomas;

        if(!(pazymioSrautas>>pazymys) || (pazymioSrautas>>papildomas)
            ||pazymys<0||pazymys>10){
            ivestis.setstate(std::ios::failbit);
            return ivestis;
            }
        pazymiai.push_back(pazymys);
    }
    if(pazymiai.size()<2){
        ivestis.setstate(std::ios::failbit);
        return ivestis;
    }
    int egzaminas=pazymiai.back();
    pazymiai.pop_back();

    s=Studentas(std::move(vardas), std::move(pavarde),
                std::move(pazymiai), egzaminas);

    return ivestis;
}
