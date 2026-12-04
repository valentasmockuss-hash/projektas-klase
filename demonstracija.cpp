#include "studentas.h"
#include <iostream>
#include <sstream>
#include <string>

std::string irasas(const Studentas& s) {
    std::ostringstream tekstas;
    tekstas<<s;
    return tekstas.str();
}

int main() {
    bool viskasGerai = false;

    {
        Studentas originalas("Jonas", "Jonaitis", {2, 4}, 6);
        const std::string pradinis=irasas(originalas);

        Studentas kopija(originalas);
        Studentas priskirtas;
        priskirtas=originalas;

        std::cout<<"Kopijavimo konstruktorius: "<<kopija<<'\n';

        std::cout<<"Kopijavimo priskyrimas: "<<priskirtas<<'\n';

        bool atskiriNd = kopija.getNd().data()!= priskirtas.getNd().data();

        Studentas pakeistas("Ona", "Onaite", {8, 10}, 9);
        originalas = pakeistas;

        std::cout<<"Pakeistas originalas: "<<originalas<<'\n';
        std::cout<<"Kopija liko: "<<kopija<<'\n';
        std::cout<<"Priskirtas liko: "<<priskirtas<<'\n';

        bool nepriklausomos = irasas(kopija)==pradinis && irasas(priskirtas)==pradinis;

        priskirtas=priskirtas;
        bool sauGerai=irasas(priskirtas)==pradinis;

        std::cout<<"Kopijos nepriklausomos: "
                  <<(nepriklausomos ? "TAIP" : "NE")<<'\n';

        std::cout<<"ND saugyklos atskiros: "
                  <<(atskiriNd ? "TAIP" : "NE")<<'\n';

        std::cout<<"Priskyrimas sau veikia: "
                  <<(sauGerai ? "TAIP" : "NE")<<'\n';

        viskasGerai = nepriklausomos && atskiriNd && sauGerai;

        std::cout<<"Iseiname is bloko: bus sunaikinti 4 studentai.\n";
    }
    std::cout<<"Blokas baigtas.\n";

    return viskasGerai ? 0 : 1;
}