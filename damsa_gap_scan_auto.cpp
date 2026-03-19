#include "DAMSADetectorConstruction.hpp"
#include "DAMSAPrimaryGeneratorAction.hpp"
#include "G4RunManager.hh"
#include "G4UImanager.hh"
#include "QBBC.hh"
#include "DAMSASteppingAction.hpp"
#include "DAMSAAnalysis.hpp"
#include <fstream>
#include <vector>
#include <iomanip>

int main()
{
    G4cout << "\n=============================================" << G4endl;
    G4cout << "=== DAMSA Automated Gap Distance Scan ===" << G4endl;
    G4cout << "=============================================" << G4endl;

    // Gap distances to test (cm) — distance from target exit to CsI front face
    std::vector<G4double> gapDistances = {20, 30, 40, 47, 50, 60, 70, 80, 90, 100};

    // ---------------------------------------------------------------
    // GEOMETRY CONSTANTS — must match DAMSADetectorConstruction.cpp
    //
    // Target:    center=-80cm, half=5cm   → front face (exit) at -75cm
    // VDC:       center=-57.5cm, half=17.5cm → spans -75cm to -40cm
    //            (back face flush against Si layer 0 at -40cm)
    // Si layers: -40cm (layer 0) to -30cm (layer 5), 2cm spacing
    //
    // CsI center = targetExitZ + gap + csiHalfLength
    // ---------------------------------------------------------------
    const G4double targetExitZ   = -75.0;  // cm
    const G4double csiHalfLength =  22.0;  // cm

    const G4int eventsPerGap = 1000;

    // Output file
    std::ofstream outFile("gap_scan_results.txt");
    outFile << "# DAMSA Gap Distance Optimization Scan Results\n";
    outFile << "# Geometry: VDC spans -75cm to -40cm (flush with Si layer 0)\n";
    outFile << "# Gap[cm]  CsI_Z[cm]  TargetExitPhotons  TargetExitNeutrons  ";
    outFile << "DetectorPhotons  DetectorNeutrons  ForwardPhotons  Efficiency[%]\n";

    // Create Run Manager once — expensive to recreate every loop
    G4RunManager* runManager = new G4RunManager;

    G4VModularPhysicsList* physicsList = new QBBC;
    physicsList->SetVerboseLevel(0);
    runManager->SetUserInitialization(physicsList);

    runManager->SetUserAction(new DAMSAPrimaryGeneratorAction());
    runManager->SetUserAction(new DAMSASteppingAction());

    // Loop over gap distances
    for (size_t i = 0; i < gapDistances.size(); i++) {

        // CsI center = target exit + gap + CsI half-length
        G4double csiCenterZ = (targetExitZ + gapDistances[i] + csiHalfLength) * CLHEP::cm;

        G4cout << "\n================================================" << G4endl;
        G4cout << "=== Configuration " << (i+1) << "/" << gapDistances.size()
               << ": Gap = " << gapDistances[i] << " cm ===" << G4endl;
        G4cout << "=== CsI Center Z = " << (csiCenterZ/CLHEP::cm) << " cm ===" << G4endl;
        G4cout << "================================================" << G4endl;

        // Build detector with this CsI position
        DAMSADetectorConstruction* detector = new DAMSADetectorConstruction();
        detector->SetCsIPositionZ(csiCenterZ);
        runManager->SetUserInitialization(detector);

        // First iteration: full init. Subsequent: rebuild geometry only
        if (i == 0) {
            runManager->Initialize();
        } else {
            runManager->ReinitializeGeometry(true);
        }

        // Reset particle counters
        DAMSAAnalysis::Instance()->Reset();

        // Fire electrons
        G4cout << "Running " << eventsPerGap << " events..." << G4endl;
        runManager->BeamOn(eventsPerGap);

        // Collect results from scoring planes
        G4int targetExitPhotons  = DAMSAAnalysis::Instance()->GetTargetExitPhotons();
        G4int targetExitNeutrons = DAMSAAnalysis::Instance()->GetTargetExitNeutrons();
        G4int detectorPhotons    = DAMSAAnalysis::Instance()->GetDetectorPhotons();
        G4int detectorNeutrons   = DAMSAAnalysis::Instance()->GetDetectorNeutrons();
        G4int forwardPhotons     = DAMSAAnalysis::Instance()->GetForwardPhotons();

        G4double efficiency = (targetExitPhotons > 0)
                              ? 100.0 * detectorPhotons / targetExitPhotons
                              : 0.0;

        // Print to terminal
        G4cout << "\n--- Results for Gap = " << gapDistances[i] << " cm ---" << G4endl;
        G4cout << "Target Exit Photons:     " << targetExitPhotons  << G4endl;
        G4cout << "Target Exit Neutrons:    " << targetExitNeutrons << G4endl;
        G4cout << "Detector Photons:        " << detectorPhotons    << G4endl;
        G4cout << "Detector Neutrons:       " << detectorNeutrons   << G4endl;
        G4cout << "Forward Photons (0-20°): " << forwardPhotons     << G4endl;
        G4cout << "Photon Efficiency:       " << std::fixed << std::setprecision(2)
               << efficiency << "%" << G4endl;

        // Write to file
        outFile << std::setw(8)  << gapDistances[i]           << "  "
                << std::setw(10) << (csiCenterZ/CLHEP::cm)    << "  "
                << std::setw(18) << targetExitPhotons          << "  "
                << std::setw(20) << targetExitNeutrons         << "  "
                << std::setw(16) << detectorPhotons            << "  "
                << std::setw(17) << detectorNeutrons           << "  "
                << std::setw(14) << forwardPhotons             << "  "
                << std::setw(13) << std::fixed << std::setprecision(2) << efficiency << "\n";
        outFile.flush();

        // Print full energy/angle spectrum for this configuration
        DAMSAAnalysis::Instance()->PrintSummary();
    }

    outFile.close();

    G4cout << "\n=============================================" << G4endl;
    G4cout << "=== Gap Scan Complete ===" << G4endl;
    G4cout << "=== Results saved to: gap_scan_results.txt ===" << G4endl;
    G4cout << "=============================================" << G4endl;

    delete runManager;
    return 0;
}