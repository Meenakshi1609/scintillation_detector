#include "SteppingAction.hh"
#include "EventAction.hh"

#include "G4Step.hh"
#include "G4Track.hh"
#include "G4OpticalPhoton.hh"
#include "G4SystemOfUnits.hh"
#include "CLHEP/Units/PhysicalConstants.h"
#include "G4VProcess.hh"
SteppingAction::SteppingAction(EventAction* eventAction)
    : fEventAction(eventAction) {}

SteppingAction::~SteppingAction() {}

void SteppingAction::UserSteppingAction(const G4Step* step)
{
    const G4Track* track = step->GetTrack();

    // Only newly created tracks
    if (track->GetCurrentStepNumber() != 1) return;

    // Only optical photons
    if (track->GetDefinition() != G4OpticalPhoton::Definition()) return;
    if (track->GetCreatorProcess()) {
        G4cout << "Optical photon created by: "
               << track->GetCreatorProcess()->GetProcessName()
               << G4endl;
    }

    // Energy
    G4double energyEV = track->GetTotalEnergy() / eV;

    // Wavelength (nm)
   G4double wavelengthNM =
    (CLHEP::h_Planck * CLHEP::c_light / track->GetTotalEnergy()) / nm;


    // Store + count
    fEventAction->AddPhoton(energyEV, wavelengthNM);
}
