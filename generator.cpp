#include "Pythia8/Pythia.h"
#include <fstream> // File output

int main(){
    Pythia8::Pythia pythia; // Collision event generator

    // PYTHIA configuration
    // The default beam configuration is proton-proton
    pythia.readString("Beams:eCM = 13600");
    pythia.readString("SoftQCD:nonDiffractive = on"); // Non-diffractive inelastic collisions
    // Reproducibility
    pythia.readString("Random:setSeed = on");
    pythia.readString("Random:seed = 12345");


    if(!pythia.init()) return 1; // Exit if generator initialization fails

    std::ofstream file1("events.csv"); // Open output file
    file1 << "event,id,charge,pt,eta,phi\n"; // Write CSV header

    int cnt = 0;

    while(cnt < 100000){
        if(!pythia.next()) continue; // Skip failed events
        for(const auto& particle : pythia.event){ // Iterate over particles without copying or modifying them
            if(!particle.isFinal()) continue; // Keep only final-state particles
            // Particle properties used in histograms
            int id = particle.id(); // PDG particle identifier
            double charge = particle.charge(); // Charge used to select charged particles
            double pt = particle.pT();
            double eta = particle.eta();
            double phi = particle.phi();

            file1 << cnt << "," << id << "," << charge << "," << pt << "," << eta << "," << phi << "\n"; // Write one particle record
        }
        cnt++;
    }

    pythia.stat();
    return 0;
}
