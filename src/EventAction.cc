#include "EventAction.hh"
#include "G4Event.hh"
#include "G4SystemOfUnits.hh"
#include "G4ios.hh"

#include <fstream>

EventAction::EventAction()
{
    fPhotonCount = 0;
}

EventAction::~EventAction() {}

void EventAction::BeginOfEventAction(const G4Event*)
{
    fEnergyEV.clear();
    fWavelengthNM.clear();
    fPhotonCount = 0;
}

void EventAction::AddPhoton(G4double energyEV, G4double wavelengthNM)
{
    fEnergyEV.push_back(energyEV);
    fWavelengthNM.push_back(wavelengthNM);
    fPhotonCount++;
}

void EventAction::EndOfEventAction(const G4Event*)
{
    // Write CSV
    std::ofstream file("outgoing_optical_photons.csv");
    file << "energy_eV,wavelength_nm\n";

    for (size_t i = 0; i < fEnergyEV.size(); ++i) {
        file << fEnergyEV[i] << "," << fWavelengthNM[i] << "\n";
    }
    file.close();

    // Print photon count
    G4cout << "Total optical photons produced: "
           << fPhotonCount << G4endl;
}
