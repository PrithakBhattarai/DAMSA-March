#include "DAMSADetectorConstruction.hpp"
#include "DAMSAPrimaryGeneratorAction.hpp"
#include "G4RunManager.hh"
#include "G4UImanager.hh"
#include "G4UIExecutive.hh"      // for interactive Qt/terminal session
#include "G4VisExecutive.hh"
#include "QBBC.hh"
#include "DAMSASteppingAction.hpp"
#include "DAMSAAnalysis.hpp"

int main(int argc, char** argv)
{
    G4cout << "\n==============================================" << G4endl;
    G4cout << "=== DAMSA Interactive Visualization Mode ===" << G4endl;
    G4cout << "=== OpenGL/Qt live 3D viewer              ===" << G4endl;
    G4cout << "==============================================" << G4endl;
    G4cout << "\nControls (once window opens):" << G4endl;
    G4cout << "  Left-click  + drag  ->  rotate" << G4endl;
    G4cout << "  Scroll wheel        ->  zoom in/out" << G4endl;
    G4cout << "  Middle-click + drag ->  pan" << G4endl;
    G4cout << "  Right-click         ->  viewer menu (save image, style...)" << G4endl;
    G4cout << "\nTerminal commands while running:" << G4endl;
    G4cout << "  /run/beamOn 10   ->  fire 10 more events" << G4endl;
    G4cout << "  /vis/viewer/flush ->  redraw scene" << G4endl;
    G4cout << "  exit             ->  quit" << G4endl;
    G4cout << "==============================================" << G4endl;

    // Pass argc/argv so Qt can initialize its window system
    G4UIExecutive* ui = new G4UIExecutive(argc, argv, "Qt");

    G4RunManager* runManager = new G4RunManager;

    runManager->SetUserInitialization(new DAMSADetectorConstruction());

    // QBBC: Quark-Based Bertini Cascade physics list
    G4VModularPhysicsList* physicsList = new QBBC;
    physicsList->SetVerboseLevel(0);
    runManager->SetUserInitialization(physicsList);

    runManager->SetUserAction(new DAMSAPrimaryGeneratorAction());
    runManager->SetUserAction(new DAMSASteppingAction());

    // Initialize visualization BEFORE runManager->Initialize()
    G4VisManager* visManager = new G4VisExecutive("quiet");
    visManager->Initialize();

    // Initialize geometry, physics, tracking
    runManager->Initialize();

    G4UImanager* UImanager = G4UImanager::GetUIpointer();

    if (argc > 1) {
        // Batch mode: ./damsa_sim my_macro.mac
        G4String macroFile = argv[1];
        G4cout << "\nRunning batch macro: " << macroFile << G4endl;
        UImanager->ApplyCommand("/control/execute " + macroFile);
    } else {
        // Interactive mode: open OpenGL window then keep session alive
        G4cout << "\nLaunching interactive OpenGL viewer..." << G4endl;
        UImanager->ApplyCommand("/control/execute ../vis.mac");

        // Start Qt UI session — window stays open, terminal stays interactive
        ui->SessionStart();
    }

    delete ui;
    delete visManager;
    delete runManager;

    return 0;
}
