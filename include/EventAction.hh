#ifndef EventAction_h
#define EventAction_h 1

#include "G4UserEventAction.hh"
#include "globals.hh"
#include <vector>

class EventAction : public G4UserEventAction
{
public:
    EventAction();
    ~EventAction() override;

    void BeginOfEventAction(const G4Event*) override;
    void EndOfEventAction(const G4Event*) override;

    void AddPhoton(G4double energyEV, G4double wavelengthNM);

private:
    std::vector<G4double> fEnergyEV;
    std::vector<G4double> fWavelengthNM;
    G4int fPhotonCount;
};

#endif
