#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>
#include "studentas.h"

TEST_CASE("Numatytasis konstruktorius sukuria tuscia studenta") {
    const Studentas s;

    CHECK(s.getVardas().empty());
    CHECK(s.getPavarde().empty());
    CHECK(s.getNd().empty());
    CHECK(s.getEgzaminas() == 0);
}

TEST_CASE("Konstruktorius su duomenimis issaugo visas reiksmes") {
    const std::vector<int> pazymiai{2, 4};
    const Studentas s("Jonas", "Jonaitis", pazymiai, 6);

    CHECK(s.getVardas() == "Jonas");
    CHECK(s.getPavarde() == "Jonaitis");
    CHECK(s.getNd() == pazymiai);
    CHECK(s.getEgzaminas() == 6);
}