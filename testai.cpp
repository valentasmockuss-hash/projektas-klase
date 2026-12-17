#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>
#include "studentas.h"
#include <utility>
#include <sstream>
#include <memory>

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

TEST_CASE("Kopijavimo konstruktorius sukuria nepriklausoma kopija") {
    Studentas originalas("Jonas", "Jonaitis", {2, 4}, 6);
    const Studentas kopija(originalas);

    originalas = Studentas("Ona", "Onaite", {8, 10}, 9);

    const std::vector<int> tiketiniNd{2, 4};
    CHECK(kopija.getVardas() == "Jonas");
    CHECK(kopija.getPavarde() == "Jonaitis");
    CHECK(kopija.getNd() == tiketiniNd);
    CHECK(kopija.getEgzaminas() == 6);
}

TEST_CASE("Kopijavimo priskyrimas pakeicia visus gavėjo duomenis") {
    const Studentas saltinis("Ona", "Onaite", {8, 10}, 9);
    Studentas gavejas("Jonas", "Jonaitis", {2}, 6);

    gavejas = saltinis;

    const std::vector<int> tiketiniNd{8, 10};
    CHECK(gavejas.getVardas() == "Ona");
    CHECK(gavejas.getPavarde() == "Onaite");
    CHECK(gavejas.getNd() == tiketiniNd);
    CHECK(gavejas.getEgzaminas() == 9);
    CHECK(gavejas.getNd().data() != saltinis.getNd().data());
}

TEST_CASE("Perkelimo konstruktorius perima studento duomenis") {
    Studentas saltinis("Jonas", "Jonaitis", {2, 4}, 6);
    const Studentas perkeltas(std::move(saltinis));

    const std::vector<int> tiketiniNd{2, 4};
    CHECK(perkeltas.getVardas() == "Jonas");
    CHECK(perkeltas.getPavarde() == "Jonaitis");
    CHECK(perkeltas.getNd() == tiketiniNd);
    CHECK(perkeltas.getEgzaminas() == 6);
    CHECK(saltinis.getEgzaminas() == 0);
}

TEST_CASE("Perkelimo priskyrimas pakeicia gavejo duomenis") {
    Studentas saltinis("Ona", "Onaite", {8, 10}, 9);
    Studentas gavejas("Jonas", "Jonaitis", {2}, 6);

    gavejas = std::move(saltinis);

    const std::vector<int> tiketiniNd{8, 10};
    CHECK(gavejas.getVardas() == "Ona");
    CHECK(gavejas.getPavarde() == "Onaite");
    CHECK(gavejas.getNd() == tiketiniNd);
    CHECK(gavejas.getEgzaminas() == 9);
    CHECK(saltinis.getEgzaminas() == 0);
}
TEST_CASE("Studento irasas nuskaitomas ir isvedamas tuo paciu formatu") {
    std::istringstream ivestis("Jonas Jonaitis 0 10 6\n");
    Studentas s;

    ivestis >> s;
    REQUIRE_FALSE(ivestis.fail());

    const std::vector<int> tiketiniNd{0, 10};
    CHECK(s.getNd() == tiketiniNd);
    CHECK(s.getEgzaminas() == 6);

    std::ostringstream isvestis;
    isvestis << s;
    CHECK(isvestis.str() == "Jonas Jonaitis 0 10 6");
}

TEST_CASE("Netinkamas pazymys atmetamas ir studentas nepakeiciamas") {
    Studentas s("Jonas", "Jonaitis", {2, 4}, 6);
    std::istringstream ivestis("Ona Onaite 11 8\n");

    ivestis >> s;

    CHECK(ivestis.fail());
    const std::vector<int> tiketiniNd{2, 4};
    CHECK(s.getVardas() == "Jonas");
    CHECK(s.getPavarde() == "Jonaitis");
    CHECK(s.getNd() == tiketiniNd);
    CHECK(s.getEgzaminas() == 6);
}

TEST_CASE("Spausdinant per Zmogus nuoroda kvieciamas Studentas metodas") {
    const Studentas studentas("Jonas", "Jonaitis", {2, 4}, 6);
    const Zmogus& zmogus = studentas;

    std::ostringstream isvestis;
    zmogus.spausdinti(isvestis);

    CHECK(isvestis.str() == "Jonas Jonaitis 2 4 6");
}

TEST_CASE("Naikinant per Zmogus rodykle kvieciamas isvestines klases destruktorius") {
    struct StebimasStudentas : Studentas {
        bool& sunaikintas;

        explicit StebimasStudentas(bool& busena) : sunaikintas(busena) {}

        ~StebimasStudentas() override {
            sunaikintas = true;
        }
    };

    bool sunaikintas = false;
    std::unique_ptr<Zmogus> zmogus =
        std::make_unique<StebimasStudentas>(sunaikintas);

    CHECK_FALSE(sunaikintas);
    zmogus.reset();
    CHECK(sunaikintas);
}