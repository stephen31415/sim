#include "construction.hh"

MyDetectorConstruction::MyDetectorConstruction()
{}

MyDetectorConstruction::~MyDetectorConstruction()
{}

G4VPhysicalVolume *MyDetectorConstruction::Construct()
{
    G4NistManager *nist = G4NistManager::Instance();

    ////// mother volume 
    G4Material *worldMat = nist->FindOrBuildMaterial("G4_AIR");
    G4Box *solidWorld = new G4Box("solidWorld", 0.5*m, 0.5*m, 0.5*m); // default length is mm
    G4LogicalVolume *logicWorld = new G4LogicalVolume(solidWorld, worldMat, "logicWorld");
    G4VPhysicalVolume *physWorld = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.), logicWorld, "physWorld", 0, false, 0, true);

    ////// human tissue detector
    G4Material *tissue_icru4 = nist->FindOrBuildMaterial("G4_TISSUE_SOFT_ICRU-4");
    G4Box *solidHuman = new G4Box("human", 0.5*m, 0.5*m, 0.2*m); // make it 1/4 thickness of the mothervolume
    G4LogicalVolume *logicHuman = new G4LogicalVolume(solidHuman, tissue_icru4, "logicHuman");
    G4VPhysicalVolume *physHuman = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.2*m), logicHuman, "physHuman", logicWorld, false, 0, true);
    
    return physWorld;
}
