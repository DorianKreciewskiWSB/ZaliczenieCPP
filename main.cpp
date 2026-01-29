#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <cstdlib>
#include <vector>
#include <limits>

class Gracz {
private:
    std::string nick;
    int najlepszyWynik;
    int zwyciestwa;
    int przegrane;

public:
    Gracz(const std::string& nick) : nick(nick), najlepszyWynik(INT_MAX), zwyciestwa(0), przegrane(0) {
        wczytajDane();
    }

    std::string PobierzNick() const {
        return nick;
    }

    void UstawNick(const std::string& nowyNick) {
        nick = nowyNick;
        std::cout << "Nick gracza zostal zmieniony na '" << nick << "'." << std::endl;
    }

    int PobierzNajlepszyWynik() const {
        return najlepszyWynik;
    }

    void UstawNajlepszyWynik(int wynik) {
        if (wynik < najlepszyWynik) {
            najlepszyWynik = wynik;
        }
    }

    int PobierzZwyciestwa() const {
        return zwyciestwa;
    }

    void ZwiekszZwyciestwa() {
        zwyciestwa++;
    }

    int PobierzPrzegrane() const {
        return przegrane;
    }

    void ZwiekszPrzegrane() {
        przegrane++;
    }

    void zapiszDane() const {
        std::ofstream plik(nick + ".txt");
        if (plik.is_open()) {
            plik << najlepszyWynik << std::endl;
            plik << zwyciestwa << std::endl;
            plik << przegrane << std::endl;
            plik.close();
        }
    }

    void wczytajDane() {
        std::ifstream plik(nick + ".txt");
        if (plik.is_open()) {
            plik >> najlepszyWynik;
            plik >> zwyciestwa;
            plik >> przegrane;
            plik.close();
        }
    }
};

void graSinglePlayer(Gracz& gracz, int dolnaGranica, int gornaGranica) {
    int liczba = dolnaGranica + std::rand() % (gornaGranica - dolnaGranica + 1);
    int proba;
    int licznikProb = 0;

    std::cout << "Zgadnij liczbe od " << dolnaGranica << " do " << gornaGranica << std::endl;
    do {
        std::cin >> proba;
        licznikProb++;
        if (proba < liczba) {
            std::cout << "Za malo!" << std::endl;
        } else if (proba > liczba) {
            std::cout << "Za duzo!" << std::endl;
        } else {
            std::cout << "Brawo! Zgadles liczbe w " << licznikProb << " probach." << std::endl;
            gracz.UstawNajlepszyWynik(licznikProb);
        }
    } while (proba != liczba);
}

void graOdwrotna(Gracz& gracz, int dolnaGranica, int gornaGranica) {
    int liczba, proba, licznikProb = 0;

    std::cout << "Podaj liczbe, ktora program ma zgadnac od " << dolnaGranica << " do " << gornaGranica << ": ";
    std::cin >> liczba;

    while (liczba < dolnaGranica || liczba > gornaGranica) {
        std::cout << "Liczba poza zakresem. Podaj liczbe od " << dolnaGranica << " do " << gornaGranica << ": ";
        std::cin >> liczba;
    }

    do {
        proba = dolnaGranica + (std::rand() % (gornaGranica - dolnaGranica + 1));
        std::cout << "Czy to liczba " << proba << "? (wpisz: -1 = za malo, 1 = za duzo, 0 = zgadles): ";
        std::cin >> liczba;
        licznikProb++;
        if (liczba == -1) {
            dolnaGranica = proba + 1;
        } else if (liczba == 1) {
            gornaGranica = proba - 1;
        }
    } while (liczba != 0);

    std::cout << "Program zgadl twoja liczbe w " << licznikProb << " probach." << std::endl;
}

void graMieszana(Gracz& gracz, Gracz& programGracz, int dolnaGranica, int gornaGranica) {
    int liczbaGracza = dolnaGranica + std::rand() % (gornaGranica - dolnaGranica + 1);
    int dolnaGranicaProgramu = dolnaGranica, gornaGranicaProgramu = gornaGranica;
    int proba, liczba, licznikProbGracza = 0, licznikProbProgramu = 0;

    bool turaGracza = std::rand() % 2;

    while (true) {
        if (turaGracza) {
            std::cout << "Twoja tura. Zgadnij liczbe od " << dolnaGranica << " do " << gornaGranica << ": ";
            std::cin >> proba;
            licznikProbGracza++;
            if (proba < liczbaGracza) {
                std::cout << "Za malo!" << std::endl;
            } else if (proba > liczbaGracza) {
                std::cout << "Za duzo!" << std::endl;
            } else {
                std::cout << "Brawo! Zgadles liczbe w " << licznikProbGracza << " probach." << std::endl;
                gracz.UstawNajlepszyWynik(licznikProbGracza);
                gracz.ZwiekszZwyciestwa();
                programGracz.ZwiekszPrzegrane();
                break;
            }
        } else {
            proba = dolnaGranicaProgramu + (std::rand() % (gornaGranicaProgramu - dolnaGranicaProgramu + 1));
            std::cout << "Program zgaduje liczbe: " << proba << ". (wpisz: -1 = za malo, 1 = za duzo, 0 = zgadles): ";
            std::cin >> liczba;
            licznikProbProgramu++;
            if (liczba == -1) {
                dolnaGranicaProgramu = proba + 1;
            } else if (liczba == 1) {
                gornaGranicaProgramu = proba - 1;
            } else {
                std::cout << "Program zgadl twoja liczbe w " << licznikProbProgramu << " probach." << std::endl;
                programGracz.UstawNajlepszyWynik(licznikProbProgramu);
                programGracz.ZwiekszZwyciestwa();
                gracz.ZwiekszPrzegrane();
                break;
            }
        }
        turaGracza = !turaGracza;
    }
}

void rozgrywka(Gracz& programGracz, std::vector<Gracz>& gracze) {
    int trybGry, poziomTrudnosci;
    int dolnaGranica = 0, gornaGranica = 100;

    std::cout << "Wybierz tryb gry:\n";
    std::cout << "1. Zgadnij liczbe (Single Player)\n";
    std::cout << "2. Program zgaduje liczbe (Odwrotna)\n";
    std::cout << "3. Rozgrywka mieszana\n";
    std::cin >> trybGry;

    std::cout << "Wybierz poziom trudnosci:\n";
    std::cout << "1. Latwy (0-100)\n";
    std::cout << "2. Normalny (0-10000)\n";
    std::cout << "3. Trudny (0-1000000)\n";
    std::cout << "4. Zaawansowany (wprowadz zakres)\n";
    std::cin >> poziomTrudnosci;

    if (poziomTrudnosci == 2) {
        gornaGranica = 10000;
    } else if (poziomTrudnosci == 3) {
        gornaGranica = 1000000;
    } else if (poziomTrudnosci == 4) {
        std::cout << "Podaj dolna granice: ";
        std::cin >> dolnaGranica;
        std::cout << "Podaj gorna granice: ";
        std::cin >> gornaGranica;
    }

    for (Gracz& gracz : gracze) {
        switch (trybGry) {
            case 1:
                graSinglePlayer(gracz, dolnaGranica, gornaGranica);
                break;
            case 2:
                graOdwrotna(gracz, dolnaGranica, gornaGranica);
                break;
            case 3:
                graMieszana(gracz, programGracz, dolnaGranica, gornaGranica);
                break;
        }
    }

    for (Gracz& gracz : gracze) {
        gracz.zapiszDane();
    }
    programGracz.zapiszDane();
}

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    std::string nick;
    int liczbaGraczy;

    std::cout << "Podaj ilosc graczy: ";
    std::cin >> liczbaGraczy;

    std::vector<Gracz> gracze;
    for (int i = 0; i < liczbaGraczy; ++i) {
        std::cout << "Podaj nick gracza " << i + 1 << ": ";
        std::cin >> nick;
        gracze.push_back(Gracz(nick));
    }

    Gracz programGracz("Program");

    char kolejnaGra;
    do {
        rozgrywka(programGracz, gracze);

        std::cout << "Czy chcesz zagrac ponownie? (t/n): ";
        std::cin >> kolejnaGra;
    } while (kolejnaGra == 't');

    return 0;
}
