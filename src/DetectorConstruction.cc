#include "DetectorConstruction.hh"

// Geant4 geometry
#include "G4Box.hh"
#include "G4Sphere.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"

// Materials
#include "G4NistManager.hh"
#include "G4Material.hh"
#include "G4MaterialPropertiesTable.hh"

// Sensitive detector
#include "G4SDManager.hh"
#include "PhotonSD.hh"

// Units
#include "G4SystemOfUnits.hh"
#include "G4PhysicalConstants.hh"

DetectorConstruction::DetectorConstruction() {}
DetectorConstruction::~DetectorConstruction() {}

G4VPhysicalVolume* DetectorConstruction::Construct()
{
    // --------------------------------------------------
    // Materials
    // --------------------------------------------------
    auto nist = G4NistManager::Instance();

    G4Material* worldMat =
        nist->FindOrBuildMaterial("G4_AIR");

    G4Material* scintMat =
        nist->FindOrBuildMaterial("G4_PLASTIC_SC_VINYLTOLUENE");

    // --------------------------------------------------
    // Scintillation material properties
    // --------------------------------------------------
    const G4int nEntries = 2;

    G4double photonEnergy[nEntries] = {
        2.0 * eV,   // ~620 nm
        3.5 * eV    // ~350 nm
    };

    G4double scintFast[nEntries] = {1.0, 1.0};
    G4double rIndex[nEntries]    = {1.58, 1.58};

    auto mptScint = new G4MaterialPropertiesTable();

    mptScint->AddProperty(
        "SCINTILLATIONCOMPONENT1",
        photonEnergy,
        scintFast,
        nEntries
    );

    mptScint->AddConstProperty("SCINTILLATIONYIELD", 10000. / MeV);
    mptScint->AddConstProperty("RESOLUTIONSCALE", 1.0);
    mptScint->AddConstProperty("SCINTILLATIONTIMECONSTANT1", 2.1 * ns);
    mptScint->AddConstProperty("SCINTILLATIONYIELD1", 1.0);

    mptScint->AddProperty(
        "RINDEX",
        photonEnergy,
        rIndex,
        nEntries
    );

    scintMat->SetMaterialPropertiesTable(mptScint);

    // --------------------------------------------------
    // World
    // --------------------------------------------------
    G4double worldSize = 20.0 * cm;

    auto solidWorld = new G4Box(
        "World",
        worldSize,
        worldSize,
        worldSize
    );

    auto logicWorld = new G4LogicalVolume(
        solidWorld,
        worldMat,
        "World"
    );

    auto physWorld = new G4PVPlacement(
        nullptr,
        G4ThreeVector(),
        logicWorld,
        "World",
        nullptr,
        false,
        0,
        true
    );

    // --------------------------------------------------
    // Scintillator (1 cm × 1 cm × 1 cm)
    // --------------------------------------------------
   G4double scintHalfSize = 10 * cm;

    auto solidScint = new G4Box(
        "Scintillator",
        scintHalfSize,
        scintHalfSize,
        scintHalfSize
    ); 


    auto logicScint = new G4LogicalVolume(
        solidScint,
        scintMat,
        "Scintillator"
    );

    new G4PVPlacement(
        nullptr,
        G4ThreeVector(),
        logicScint,
        "Scintillator",
        logicWorld,
        false,
        0,
        true
    );

    // --------------------------------------------------
    // Spherical photon detector shell
    // --------------------------------------------------
    G4double innerRadius = 17.5 * cm;
    G4double outerRadius = 17.6 * cm;

    auto solidSphere = new G4Sphere(
        "PhotonDetector",
        innerRadius,
        outerRadius,
        0.0 * deg,
        360.0 * deg,
        0.0 * deg,
        180.0 * deg
    );

    auto logicSphere = new G4LogicalVolume(
        solidSphere,
        worldMat,   // air shell
        "PhotonDetector"
    );

    new G4PVPlacement(
        nullptr,
        G4ThreeVector(),
        logicSphere,
        "PhotonDetector",
        logicWorld,
        false,
        0,
        true
    );

    // --------------------------------------------------
    // Attach Sensitive Detector
    // --------------------------------------------------
    auto sdManager = G4SDManager::GetSDMpointer();

    auto photonSD = new PhotonSD("PhotonSD");
    sdManager->AddNewDetector(photonSD);

    // logicSphere->SetSensitiveDetector(photonSD);
    logicScint->SetSensitiveDetector(photonSD);

    // --------------------------------------------------
    return physWorld;
}
