#include <fstream> // otwieranie i odczytywanie plików
#include <string> // przechowywanie wiersza tekstu
#include <iostream> // wypisywanie komunikatów o błędach
#include <sstream> // traktowanie stringa jako strumienia wejściowego
#include "TH1D.h" // jednowymiarowy histogram ROOT, który dzieli dane na biny i zlicza, ile wartości wpadło do każdego z nich
#include "TFile.h" // zapisywanie histogramów do pliku ROOT
#include <cmath> // std::abs i std::acos
#include <vector>

int main(){

    std::ifstream file("events.csv"); // strumień wejściowy z danymi z generatora

    if (!file) {
        std::cerr << "Nie mozna otworzyc events.csv\n";
        return 1;
    }

    std::string line;

    if(!std::getline(file, line)) return 1; // pomijamy nagłówek; jeśli nie da się go odczytać, plik jest pusty

    // definicje histogramów

    TH1D hPt_ch("hPt_ch", "Charged particles pT", 100, 0, 10); // pT: 0-10 GeV/c (100 binów)
    TH1D hEta_ch("hEta_ch", "Charged particles eta", 100, -5, 5); // η: −5 do 5 (100 binów)
    TH1D hPhi_ch("hPhi_ch", "Charged particles abs(phi)", 64, 0, std::acos(-1.0)); // |φ|: 0-π (64 biny)
    TH1D hN_ch("hN_ch", "Charged particles multiplicity", 400, 0, 400); // N: 0-400 (400 binów)

    TH1D hPt_pip("hPt_pip", "Positive pions pT", 100, 0, 10);
    TH1D hEta_pip("hEta_pip", "Positive pions eta", 100, -5, 5);
    TH1D hPhi_pip("hPhi_pip", "Positive pions abs(phi)", 64, 0, std::acos(-1.0));
    TH1D hN_pip("hN_pip", "Positive pions multiplicity", 400, 0, 400);

    TH1D hPt_pim("hPt_pim", "Negative pions pT", 100, 0, 10);
    TH1D hEta_pim("hEta_pim", "Negative pions eta", 100, -5, 5);
    TH1D hPhi_pim("hPhi_pim", "Negative pions abs(phi)", 64, 0, std::acos(-1.0));
    TH1D hN_pim("hN_pim", "Negative pions multiplicity", 400, 0, 400);

    TH1D hPt_Kp("hPt_Kp", "Positive kaons pT", 100, 0, 10);
    TH1D hEta_Kp("hEta_Kp", "Positive kaons eta", 100, -5, 5);
    TH1D hPhi_Kp("hPhi_Kp", "Positive kaons abs(phi)", 64, 0, std::acos(-1.0));
    TH1D hN_Kp("hN_Kp", "Positive kaons multiplicity", 400, 0, 400);

    TH1D hPt_Km("hPt_Km", "Negative kaons pT", 100, 0, 10);
    TH1D hEta_Km("hEta_Km", "Negative kaons eta", 100, -5, 5);
    TH1D hPhi_Km("hPhi_Km", "Negative kaons abs(phi)", 64, 0, std::acos(-1.0));
    TH1D hN_Km("hN_Km", "Negative kaons multiplicity", 400, 0, 400);

    TH1D hPt_p("hPt_p", "Protons pT", 100, 0, 10);
    TH1D hEta_p("hEta_p", "Protons eta", 100, -5, 5);
    TH1D hPhi_p("hPhi_p", "Protons abs(phi)", 64, 0, std::acos(-1.0));
    TH1D hN_p("hN_p", "Protons multiplicity", 400, 0, 400);

    TH1D hPt_pbar("hPt_pbar", "Antiprotons pT", 100, 0, 10);
    TH1D hEta_pbar("hEta_pbar", "Antiprotons eta", 100, -5, 5);
    TH1D hPhi_pbar("hPhi_pbar", "Antiprotons abs(phi)", 64, 0, std::acos(-1.0));
    TH1D hN_pbar("hN_pbar", "Antiprotons multiplicity", 400, 0, 400);

    TH1D hPt_all("hPt_all", "All final particles pT", 100, 0, 10);
    TH1D hEta_all("hEta_all", "All final particles eta", 100, -5, 5);
    TH1D hPhi_all("hPhi_all", "All final particles abs(phi)", 64, 0, std::acos(-1.0));
    TH1D hN_all("hN_all", "All final particles multiplicity", 400, 0, 400);

    // liczniki cząstek w każdym zdarzeniu (do histogramów krotności)

    std::vector<int> nCharged(100000, 0);
    std::vector<int> nPip(100000, 0);
    std::vector<int> nPim(100000, 0);
    std::vector<int> nKp(100000, 0);
    std::vector<int> nKm(100000, 0);
    std::vector<int> nP(100000, 0);
    std::vector<int> nPbar(100000, 0);
    std::vector<int> nAll(100000, 0);

    // przechodzimy wiersz po wierszu

    while(std::getline(file, line)){
        std::istringstream row(line); // traktujemy line jako strumień o nazwie row
        int event;
        int id;
        double charge;
        double pt;
        double eta;
        double phi;
        char comma;

        // odczyt wiersza z kontrolą poprawności
        if(!(row >> event >> comma >> id >> comma >> charge >> comma >> pt >> comma >> eta >> comma >> phi)){
            std::cerr << "Blad odczytu danych\n";
            return 1;
        }

        if (event < 0 || event >= 100000) {
            std::cerr << "Nieprawidlowy numer zdarzenia\n";
            return 1;
        }

        // wypełnianie odpowiednich histogramów

        if(charge != 0){ // tylko cząstki naładowane
            hPt_ch.Fill(pt); // dodaje 1 do odpowiedniego binu
            hEta_ch.Fill(eta);
            hPhi_ch.Fill(std::abs(phi)); // |φ| mieści się w wymaganym przedziale od 0 do π, bez pomijania danych
            nCharged[event]++;
        }

        if(id == 211){
            hPt_pip.Fill(pt);
            hEta_pip.Fill(eta);
            hPhi_pip.Fill(std::abs(phi));
            nPip[event]++;
        }

        else if(id == -211){
            hPt_pim.Fill(pt);
            hEta_pim.Fill(eta);
            hPhi_pim.Fill(std::abs(phi));
            nPim[event]++;
        }

        else if (id == 321) {
            hPt_Kp.Fill(pt);
            hEta_Kp.Fill(eta);
            hPhi_Kp.Fill(std::abs(phi));
            nKp[event]++;
        }

        else if (id == -321) {
            hPt_Km.Fill(pt);
            hEta_Km.Fill(eta);
            hPhi_Km.Fill(std::abs(phi));
            nKm[event]++;
        }

        else if (id == 2212) {
            hPt_p.Fill(pt);
            hEta_p.Fill(eta);
            hPhi_p.Fill(std::abs(phi));
            nP[event]++;
        }

        else if (id == -2212) {
            hPt_pbar.Fill(pt);
            hEta_pbar.Fill(eta);
            hPhi_pbar.Fill(std::abs(phi));
            nPbar[event]++;
        }

        hPt_all.Fill(pt);
        hEta_all.Fill(eta);
        hPhi_all.Fill(std::abs(phi));
        nAll[event]++;
    }

    // wypełnianie histogramów krotności liczbą cząstek końcowych w każdym zdarzeniu

    for(int i = 0; i < 100000; i++){
        hN_ch.Fill(nCharged[i]);
        hN_pip.Fill(nPip[i]);
        hN_pim.Fill(nPim[i]);
        hN_Kp.Fill(nKp[i]);
        hN_Km.Fill(nKm[i]);
        hN_p.Fill(nP[i]);
        hN_pbar.Fill(nPbar[i]);
        hN_all.Fill(nAll[i]);
    }

    TFile output("analysis.root", "RECREATE"); // plik wyjściowy z histogramami

    // zapisywanie histogramów

    hPt_ch.Write();
    hEta_ch.Write();
    hPhi_ch.Write();
    hN_ch.Write();

    hPt_pip.Write();
    hEta_pip.Write();
    hPhi_pip.Write();
    hN_pip.Write();

    hPt_pim.Write();
    hEta_pim.Write();
    hPhi_pim.Write();
    hN_pim.Write();

    hPt_Kp.Write();
    hEta_Kp.Write();
    hPhi_Kp.Write();
    hN_Kp.Write();

    hPt_Km.Write();
    hEta_Km.Write();
    hPhi_Km.Write();
    hN_Km.Write();

    hPt_p.Write();
    hEta_p.Write();
    hPhi_p.Write();
    hN_p.Write();

    hPt_pbar.Write();
    hEta_pbar.Write();
    hPhi_pbar.Write();
    hN_pbar.Write();

    hPt_all.Write();
    hEta_all.Write();
    hPhi_all.Write();
    hN_all.Write();

    output.Close();

    return 0;
}
