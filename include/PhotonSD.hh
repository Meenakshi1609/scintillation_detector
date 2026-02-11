#ifndef PhotonSD_h
#define PhotonSD_h 1

#include "G4VSensitiveDetector.hh"
#include "globals.hh"
#include <vector>

class G4Step;
class G4TouchableHistory;

class PhotonSD : public G4VSensitiveDetector
{
public:
    PhotonSD(const G4String& name);
    ~PhotonSD() override;

    G4bool ProcessHits(G4Step*, G4TouchableHistory*) override;

    void Clear();

    const std::vector<G4double>& GetPhotonEnergies() const;
    const std::vector<G4double>& GetWavelengths() const;

private:
    std::vector<G4double> fPhotonEnergy_eV;
    std::vector<G4double> fWavelength_nm;
};

#endif
