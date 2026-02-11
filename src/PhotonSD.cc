#include "PhotonSD.hh"

#include "G4Step.hh"
#include "G4Track.hh"
#include "G4OpticalPhoton.hh"
#include "G4SystemOfUnits.hh"

PhotonSD::PhotonSD(const G4String& name)
  : G4VSensitiveDetector(name)
{}

PhotonSD::~PhotonSD() {}

G4bool PhotonSD::ProcessHits(G4Step* step, G4TouchableHistory*)
{
    auto track = step->GetTrack();

    // Only count optical photons
    if (track->GetDefinition() == G4OpticalPhoton::OpticalPhotonDefinition())
    {
        G4double energy_eV = track->GetTotalEnergy() / eV;
        G4double wavelength_nm = 1240.0 / energy_eV;

        fPhotonEnergy_eV.push_back(energy_eV);
        fWavelength_nm.push_back(wavelength_nm);

        // Stop photon to avoid double counting
        track->SetTrackStatus(fStopAndKill);
    }

    return true;
}

void PhotonSD::Clear()
{
    fPhotonEnergy_eV.clear();
    fWavelength_nm.clear();
}

const std::vector<G4double>& PhotonSD::GetPhotonEnergies() const
{
    return fPhotonEnergy_eV;
}

const std::vector<G4double>& PhotonSD::GetWavelengths() const
{
    return fWavelength_nm;
}
