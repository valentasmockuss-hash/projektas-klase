#include "studentas.h"
#include <iostream>
#include <memory>
#include <type_traits>
#include <vector>

static_assert(std::is_abstract_v<Zmogus>,"Zmogus turi buti abstrakti klase.");

static_assert(!std::is_abstract_v<Studentas>,"Studentas turi buti konkreti klase.");

static_assert(std::is_base_of_v<Zmogus, Studentas>,"Studentas turi paveldeti is Zmogus.");

static_assert(std::has_virtual_destructor_v<Zmogus>,"Zmogus destruktorius turi buti virtualus.");

int main() {
#ifdef TIKRINTI_ABSTRAKTUMA
    Zmogus negalimas;
#endif
    std::cout <<"Zmogus abstrakti: TAIP\n"
              <<"Studentas paveldi is Zmogus: TAIP\n"
              <<"Studentas objektus kurti galima: TAIP\n";
    {
        std::unique_ptr<Zmogus> zmogus =
            std::make_unique<Studentas>(
                "Jonas","Jonaitis",
                std::vector<int>{2, 4},6);
        std::cout << "Spausdinimas per Zmogus rodykle: ";
        zmogus->spausdinti(std::cout);
        std::cout<<'\n';
        std::cout<<"Iseiname is bloko: naikiname per Zmogus rodykle.\n";
    }
    std::cout<<"Objektas sunaikintas.\n";
    return 0;
}