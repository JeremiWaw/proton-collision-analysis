#include "TFile.h"
#include "TH1D.h"
#include "TCanvas.h" // Plotting canvas
#include <iostream>
#include <string>
#include "TLegend.h"
#include "TLatex.h"



void draw_one(TFile& file, const char* name, const char* title, const char* xTitle, const char* yTitle, bool logY, const char* particleLabel) {

    auto* h = file.Get<TH1D>(name);

    if (h == nullptr) {
        std::cerr << "Histogram not found: " << name << '\n';
        return;
    }

    TCanvas canvas("canvas", "Histogram", 1000, 700);

    // Plot layout
    canvas.SetLeftMargin(0.16);
    canvas.SetRightMargin(0.06);
    canvas.SetBottomMargin(0.14);
    canvas.SetTopMargin(0.18);
    canvas.SetTicks(1, 1);

    // Axis labels and title
    h->SetTitle(title);
    h->GetXaxis()->SetTitle(xTitle);
    h->GetYaxis()->SetTitle(yTitle);
    h->GetXaxis()->SetTitleOffset(1.2);
    h->GetYaxis()->SetTitleOffset(1.5);
    h->SetStats(0);

    // Histogram style
    h->SetLineColor(kBlue + 1);
    h->SetLineWidth(1);
    h->SetFillStyle(0);

    if (logY) canvas.SetLogy();
    else h->SetMinimum(0);

    h->Draw("HIST");

    // Simulation annotation
    TLatex info;
    info.SetNDC();
    info.SetTextSize(0.026);
    info.DrawLatex(0.16, 0.87, "PYTHIA 8 | pp, #sqrt{s} = 13.6 TeV");

    // Legend
    TLegend legend(0.64, 0.84, 0.94, 0.89);
    legend.AddEntry(h, particleLabel, "l");
    legend.SetTextSize(0.023);
    legend.SetBorderSize(0);
    legend.SetFillStyle(0);
    legend.Draw();

    // Export
    std::string filename(name);
    canvas.SaveAs((filename + ".png").c_str());
    canvas.SaveAs((filename + ".pdf").c_str());
}


void draw_plots(){

    TFile file("analysis.root", "READ"); // Open input file

    if (file.IsZombie()) {
        std::cerr << "Cannot open analysis.root\n";
        return;
    }

    const char* types[] = {"hPt", "hEta", "hPhi", "hN"};
    const char* particles[] = {"ch", "pip", "pim", "Kp", "Km", "p", "pbar", "all"};
    const char* typeTitles[] = {"Transverse momentum", "Pseudorapidity", "Absolute azimuthal angle", "Multiplicity"};
    const char* xTitles[] = {"p_{T} [GeV/c]", "#eta", "|#phi| [rad]", "N"};
    const char* yTitles[] = {"Particles / 0.1 GeV/c", "Particles / 0.1", "Particles / (#pi/64 rad)", "Events"};
    const char* particleTitles[] = {"charged particles", "#pi^{+}", "#pi^{-}", "K^{+}", "K^{-}", "protons", "antiprotons", "all final-state particles"};

    for(int i = 0; i < 4; i++){
        for(int j = 0; j < 8; j++){
            std::string name = std::string(types[i]) + "_" + std::string(particles[j]);
            bool logY = (i == 0 || i == 3);

            draw_one(file, name.c_str(), typeTitles[i], xTitles[i], yTitles[i], logY, particleTitles[j]);
        }
    }

}
