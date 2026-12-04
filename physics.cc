#include "physics.hh"

#include "G4EmStandardPhysics_option4.hh"
#include "G4SystemOfUnits.hh"

MyPhysicsList::MyPhysicsList()
{
    RegisterPhysics (new G4EmStandardPhysics_option4()); // nuclear stopping, bremsstrahlung, scattering
}

MyPhysicsList::~MyPhysicsList()
{}

// void MyPhysicsList::SetCuts()
// {
//     defaultCutValue = 0.1 * mm; // original default is 1 mm, so we're 10x finer
//     SetCutsWithDefault();

//     // Optional: set specific cuts for gamma, electron, or positron
//     // SetCutValue(0.05 * mm, "gamma");
//     // SetCutValue(0.05 * mm, "e-");
//     // SetCutValue(0.05 * mm, "e+");
// }
