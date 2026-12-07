#include "construction.hh"

MyDetectorConstruction::MyDetectorConstruction()
{}

MyDetectorConstruction::~MyDetectorConstruction()
{}

G4VPhysicalVolume *MyDetectorConstruction::Construct()
{
    G4NistManager *nist = G4NistManager::Instance();

    // mother volume (air)
    G4Material *worldMat = nist->FindOrBuildMaterial("G4_AIR");
    G4Box *solidWorld = new G4Box("solidWorld", 0.5*m, 0.5*m, 0.5*m); // default length is mm
    G4LogicalVolume *logicWorld = new G4LogicalVolume(solidWorld, worldMat, "logicWorld");
    G4VPhysicalVolume *physWorld = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.), logicWorld, "physWorld", 0, false, 0, true);

    // human tissue
    G4Material *tissue_icru4 = nist->FindOrBuildMaterial("G4_TISSUE_SOFT_ICRU-4");
    G4Box *solidHuman = new G4Box("human", 0.5*m, 0.5*m, 0.2*m); // make it 4/10 thickness of the mothervolume
    G4LogicalVolume *logicHuman = new G4LogicalVolume(solidHuman, tissue_icru4, "logicHuman");
    G4VPhysicalVolume *physHuman = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.2*m), logicHuman, "physHuman", logicWorld, false, 0, true);

    // sensitive detector (human tissue) (10x10x10 in human tissue)
    G4Box *solidDetector = new G4Box("solidDetector", 0.05*m, 0.05*m, 0.02*m); // make it 1/10th of tissue volume
    logicDetector = new G4LogicalVolume(solidDetector, tissue_icru4, "logicDetector");
    for (G4int i = 0; i < 10; i++)
    {
        for (G4int j = 0; j < 10; j++)
        {
            for (G4int k = 0; k < 10; k++)
            {
                G4VPhysicalVolume *physDetector = new G4PVPlacement(0, G4ThreeVector(-0.5*m+(i+0.5)*0.1*m, -0.5*m+(j+0.5)*0.1*m, (k+0.5)*0.04*m), 
                logicDetector, "physDetector", logicWorld, false, 100*i+10*j+k, false); // index is ijk
            }
        }
    }

    return physWorld;
}

void MyDetectorConstruction::ConstructSDandField()
{
    MySensitiveDetector *sensDet = new MySensitiveDetector("SensitiveDetector");

    logicDetector->SetSensitiveDetector(sensDet);
}
