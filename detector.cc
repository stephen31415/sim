#include "detector.hh"

#include "G4AnalysisManager.hh"
#include "G4Electron.hh"
#include "G4SystemOfUnits.hh"
#include "G4VPhysicalVolume.hh"
#include "G4VTouchable.hh"

MySensitiveDetector::MySensitiveDetector(G4String name) : G4VSensitiveDetector(name)
{}

MySensitiveDetector::~MySensitiveDetector()
{}

G4bool MySensitiveDetector::ProcessHits(G4Step *aStep, G4TouchableHistory *ROhist)
{
    G4Track *track = aStep->GetTrack();

    // we only want electron information
    if (track->GetParticleDefinition() != G4Electron::ElectronDefinition()) {
        return false;
    }

    G4StepPoint *preStepPoint = aStep->GetPreStepPoint(); // where electron enters sensitive detector
    const G4VTouchable* touchable = preStepPoint->GetTouchable();

    // // if we want to get copy number
    // G4int copyNo = -1; // initialize
    // G4int i = -1, j = -1, k = -1; // initialize
    // if (touchable && touchable->GetVolume()) // if preStepPoint exists and we can get volume
    // {
    //     copyNo = touchable->GetCopyNo(); // get copy number (ijk)
    //     i = copyNo / 100;
    //     j = (copyNo % 100) / 10;
    //     k = copyNo % 10;
    // }

    G4ThreeVector pos = preStepPoint->GetPosition(); // get position at beginning of step

    G4cout << "Electron position: " << pos << G4endl;

    // // if we want to make file (?)
    // auto analysisManager = G4AnalysisManager::Instance();
    // analysisManager->FillNtupleIColumn(0, i);
    // analysisManager->FillNtupleIColumn(1, j);
    // analysisManager->FillNtupleIColumn(2, k);
    // analysisManager->FillNtupleDColumn(3, pos.x() / mm);
    // analysisManager->FillNtupleDColumn(4, pos.y() / mm);
    // analysisManager->FillNtupleDColumn(5, pos.z() / mm);
    // analysisManager->AddNtupleRow();

}