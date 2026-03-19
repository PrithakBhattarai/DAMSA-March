#include "DAMSADetectorConstruction.hpp"
#include "DAMSAPrimaryGeneratorAction.hpp"
#include "G4RunManager.hh"
#include "G4UImanager.hh"
#include "G4VisExecutive.hh"
#include "QBBC.hh"
#include "DAMSASteppingAction.hpp"
#include "DAMSAAnalysis.hpp"

// ------------------------------------------------------------
// damsa_sim_vrml.cpp
// VRML file output mode — generates .wrl files for offline viewing
// Run with: ./damsa_sim_vrml
// Then open .wrl files at: https://3dviewer.net
// For live interactive viewing use: ./damsa_sim  (OpenGL/Qt)
// ------------------------------------------------------------

int main(int argc, char** argv)
{
    G4cout << "\n=============================================" << G4endl;
    G4cout << "=== DAMSA VRML File Output Mode         ===" << G4endl;
    G4cout << "=== Generates .wrl files for 3D viewing ===" << G4endl;
    G4cout << "=============================================" << G4endl;

    G4RunManager* runManager = new G4RunManager;

    runManager->SetUserInitialization(new DAMSADetectorConstruction());

    // QBBC: Quark-Based Bertini Cascade - handles EM + nuclear + decays
    G4VModularPhysicsList* physicsList = new QBBC;
    physicsList->SetVerboseLevel(0);
    runManager->SetUserInitialization(physicsList);

    runManager->SetUserAction(new DAMSAPrimaryGeneratorAction());
    runManager->SetUserAction(new DAMSASteppingAction());

    // Initialize visualization
    G4VisManager* visManager = new G4VisExecutive("quiet");
    visManager->Initialize();

    // Initialize geometry, physics, tracking
    runManager->Initialize();

    G4UImanager* UImanager = G4UImanager::GetUIpointer();

    // Run the VRML macro — writes g4_00.wrl through g4_05.wrl
    G4cout << "\nGenerating VRML files..." << G4endl;
    UImanager->ApplyCommand("/control/execute vis_vrml.mac");

    G4cout << "\n=============================================" << G4endl;
    G4cout << "Files generated:" << G4endl;
    G4cout << "  g4_00.wrl  - detector geometry only" << G4endl;
    G4cout << "  g4_01.wrl  - event 1 with particle tracks" << G4endl;
    G4cout << "  g4_02.wrl  - event 2 with particle tracks" << G4endl;
    G4cout << "  g4_03.wrl  - event 3 with particle tracks" << G4endl;
    G4cout << "  g4_04.wrl  - event 4 with particle tracks" << G4endl;
    G4cout << "  g4_05.wrl  - event 5 with particle tracks" << G4endl;
    G4cout << "\nOpen at:  https://3dviewer.net  (drag & drop)" << G4endl;
    G4cout << "Or with:  view3dscene g4_01.wrl" << G4endl;
    G4cout << "=============================================" << G4endl;

    delete visManager;
    delete runManager;

    return 0;
}
