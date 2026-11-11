#include "Pythia8/Pythia.h"
#include <fstream> // umożliwia zapisywanie danych do pliku

int main(){
    Pythia8::Pythia pythia; // obiekt generatora zderzeń (klasa Pythia) o nazwie pythia

    // KONFIGURACJA PYTHII (ustawianie parametrów)
    // domyślnie ustawione jest, że zderzają się dwa protony
    pythia.readString("Beams:eCM = 13600");
    pythia.readString("SoftQCD:nonDiffractive = on"); // niedyfrakcyjne zderzenia nieelastyczne
    // powtarzalność wyników
    pythia.readString("Random:setSeed = on");
    pythia.readString("Random:seed = 12345");


    if(!pythia.init()) return 1; // inicjalizacja generatora; jeśli się nie powiedzie, kończymy program i sygnalizujemy niepowodzenie

    std::ofstream file1("events.csv"); // otwarcie pliku do zapisu
    file1 << "event,id,charge,pt,eta,phi\n"; // dodanie nagłówka

    int cnt = 0;

    while(cnt < 100000){
        if(!pythia.next()) continue; // pomijamy zdarzenie, jeśli nie udało się go wygenerować
        for(const auto& particle : pythia.event){ // pętla po wszystkich cząstkach zdarzenia; const - nie modyfikujemy wartości, auto& - referencja zamiast kopii
            if(!particle.isFinal()) continue; // pomijamy wszystkie cząstki, które nie są "final state"
            // dane potrzebne do histogramów
            int id = particle.id(); // kod PDG - pozwala sprawdzić, czy to pion, kaon czy proton
            double charge = particle.charge(); // ładunek - potrzebny do wyboru cząstek naładowanych
            double pt = particle.pT();
            double eta = particle.eta();
            double phi = particle.phi();

            file1 << cnt << "," << id << "," << charge << "," << pt << "," << eta << "," << phi << "\n"; // zapis jednego wiersza danych
        }
        cnt++;
    }

    pythia.stat();
    return 0;
}
