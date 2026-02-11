#include "PrimaryGeneratorAction.hh"

#include "G4ParticleGun.hh"
#include "G4ParticleTable.hh"
#include "G4ParticleDefinition.hh"
#include "G4SystemOfUnits.hh"

PrimaryGeneratorAction::PrimaryGeneratorAction()
{
    // One particle per event
    fParticleGun = new G4ParticleGun(1);

    // Define gamma
    auto particleDefinition =
        G4ParticleTable::GetParticleTable()->FindParticle("gamma");

    fParticleGun->SetParticleDefinition(particleDefinition);

    // Energy
    fParticleGun->SetParticleEnergy(5 * MeV);

    // Position (5 cm before scintillator)
    fParticleGun->SetParticlePosition(G4ThreeVector(0., 0., 0.*cm));

    // Direction (towards +Z)
    fParticleGun->SetParticleMomentumDirection(G4ThreeVector(0., 0., 1.));
}

PrimaryGeneratorAction::~PrimaryGeneratorAction()
{
    delete fParticleGun;
}

void PrimaryGeneratorAction::GeneratePrimaries(G4Event* event)
{
    fParticleGun->GeneratePrimaryVertex(event);
}
