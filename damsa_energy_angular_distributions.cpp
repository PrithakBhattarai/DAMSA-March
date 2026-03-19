#include "DAMSADetectorConstruction.hpp"
#include "DAMSAPrimaryGeneratorAction.hpp"
#include "DAMSASteppingAction.hpp"
#include "DAMSAAnalysis.hpp"
#include "G4RunManager.hh"
#include "G4UImanager.hh"
#include "QBBC.hh"
#include "G4SystemOfUnits.hh"

// ROOT includes
#include "TFile.h"
#include "TH1D.h"
#include "TCanvas.h"
#include "TStyle.h"
#include "TROOT.h"
#include "TLegend.h"
#include "TPad.h"

#include <iostream>
#include <fstream>
#include <iomanip>

int main()
{
    G4cout << "\n=============================================" << G4endl;
    G4cout << "=== DAMSA Energy & Angular Distributions ===" << G4endl;
    G4cout << "=== Output: PNG plots + TXT summary      ===" << G4endl;
    G4cout << "=============================================" << G4endl;

    const G4int nEvents = 1000;

    // ---- GEANT4 setup ----
    G4RunManager* runManager = new G4RunManager;
    runManager->SetUserInitialization(new DAMSADetectorConstruction());

    G4VModularPhysicsList* physicsList = new QBBC;
    physicsList->SetVerboseLevel(0);
    runManager->SetUserInitialization(physicsList);

    runManager->SetUserAction(new DAMSAPrimaryGeneratorAction());
    runManager->SetUserAction(new DAMSASteppingAction());
    runManager->Initialize();

    DAMSAAnalysis::Instance()->Reset();

    G4cout << "\nRunning " << nEvents << " events..." << G4endl;
    runManager->BeamOn(nEvents);
    G4cout << "Simulation complete." << G4endl;

    // ---- Grab data from analysis ----
    DAMSAAnalysis* analysis = DAMSAAnalysis::Instance();

    G4int nPhotons   = analysis->GetDetectorPhotonCount();
    G4int nNeutrons  = analysis->GetDetectorNeutronCount();
    G4int nElectrons = analysis->GetDetectorElectronCount();
    G4int nPositrons = analysis->GetDetectorPositronCount();

    const G4double* photonEnergies   = analysis->GetDetectorPhotonEnergies();
    const G4double* photonAngles     = analysis->GetDetectorPhotonAngles();
    const G4double* neutronEnergies  = analysis->GetDetectorNeutronEnergies();
    const G4double* neutronAngles    = analysis->GetDetectorNeutronAngles();
    const G4double* electronEnergies = analysis->GetDetectorElectronEnergies();
    const G4double* electronAngles   = analysis->GetDetectorElectronAngles();
    const G4double* positronEnergies = analysis->GetDetectorPositronEnergies();
    const G4double* positronAngles   = analysis->GetDetectorPositronAngles();

    // ================================================================
    // ROOT: run in batch mode (no GUI window needed)
    // ================================================================
    gROOT->SetBatch(kTRUE);   // <-- key line: render to file, not screen

    // Nice global style
    gStyle->SetOptStat(1110);  // show entries, mean, RMS
    gStyle->SetOptTitle(1);
    gStyle->SetTitleFontSize(0.05);
    gStyle->SetHistLineWidth(2);

    // ---- Create and fill histograms ----
    TH1D* h_photon_E   = new TH1D("h_photon_E",
        "Photon Energy at Detector;Energy (GeV);Counts", 100, 0, 8);
    TH1D* h_photon_A   = new TH1D("h_photon_A",
        "Photon Angle at Detector;Angle (degrees);Counts", 90, 0, 90);
    TH1D* h_neutron_E  = new TH1D("h_neutron_E",
        "Neutron Energy at Detector;Energy (GeV);Counts", 100, 0, 8);
    TH1D* h_neutron_A  = new TH1D("h_neutron_A",
        "Neutron Angle at Detector;Angle (degrees);Counts", 90, 0, 90);
    TH1D* h_electron_E = new TH1D("h_electron_E",
        "Electron Energy at Detector;Energy (GeV);Counts", 100, 0, 8);
    TH1D* h_electron_A = new TH1D("h_electron_A",
        "Electron Angle at Detector;Angle (degrees);Counts", 90, 0, 90);
    TH1D* h_positron_E = new TH1D("h_positron_E",
        "Positron Energy at Detector;Energy (GeV);Counts", 100, 0, 8);
    TH1D* h_positron_A = new TH1D("h_positron_A",
        "Positron Angle at Detector;Angle (degrees);Counts", 90, 0, 90);

    for (G4int i = 0; i < nPhotons;   i++) {
        h_photon_E->Fill(photonEnergies[i]   / GeV);
        h_photon_A->Fill(photonAngles[i]     * 180.0 / M_PI);
    }
    for (G4int i = 0; i < nNeutrons;  i++) {
        h_neutron_E->Fill(neutronEnergies[i]  / GeV);
        h_neutron_A->Fill(neutronAngles[i]    * 180.0 / M_PI);
    }
    for (G4int i = 0; i < nElectrons; i++) {
        h_electron_E->Fill(electronEnergies[i] / GeV);
        h_electron_A->Fill(electronAngles[i]   * 180.0 / M_PI);
    }
    for (G4int i = 0; i < nPositrons; i++) {
        h_positron_E->Fill(positronEnergies[i] / GeV);
        h_positron_A->Fill(positronAngles[i]   * 180.0 / M_PI);
    }

    G4cout << "\nFilled histograms:" << G4endl;
    G4cout << "  Photons:   " << nPhotons   << G4endl;
    G4cout << "  Neutrons:  " << nNeutrons  << G4endl;
    G4cout << "  Electrons: " << nElectrons << G4endl;
    G4cout << "  Positrons: " << nPositrons << G4endl;

    // ================================================================
    // PLOT 1: Energy distributions — all 4 particles (2x2 grid) → PNG
    // ================================================================
    TCanvas* c_energy = new TCanvas("c_energy", "Energy Distributions", 1200, 900);
    c_energy->Divide(2, 2);   // 2 columns, 2 rows

    c_energy->cd(1);
    h_photon_E->SetLineColor(kGreen+2);
    h_photon_E->SetFillColorAlpha(kGreen+2, 0.3);
    h_photon_E->Draw("HIST");

    c_energy->cd(2);
    h_neutron_E->SetLineColor(kOrange+2);
    h_neutron_E->SetFillColorAlpha(kOrange+2, 0.3);
    h_neutron_E->Draw("HIST");

    c_energy->cd(3);
    h_electron_E->SetLineColor(kRed+1);
    h_electron_E->SetFillColorAlpha(kRed+1, 0.3);
    h_electron_E->Draw("HIST");

    c_energy->cd(4);
    h_positron_E->SetLineColor(kBlue+1);
    h_positron_E->SetFillColorAlpha(kBlue+1, 0.3);
    h_positron_E->Draw("HIST");

    c_energy->SaveAs("damsa_energy_distributions.png");
    G4cout << "Saved: damsa_energy_distributions.png" << G4endl;

    // ================================================================
    // PLOT 2: Angular distributions — all 4 particles (2x2 grid) → PNG
    // ================================================================
    TCanvas* c_angle = new TCanvas("c_angle", "Angular Distributions", 1200, 900);
    c_angle->Divide(2, 2);

    c_angle->cd(1);
    h_photon_A->SetLineColor(kGreen+2);
    h_photon_A->SetFillColorAlpha(kGreen+2, 0.3);
    h_photon_A->Draw("HIST");

    c_angle->cd(2);
    h_neutron_A->SetLineColor(kOrange+2);
    h_neutron_A->SetFillColorAlpha(kOrange+2, 0.3);
    h_neutron_A->Draw("HIST");

    c_angle->cd(3);
    h_electron_A->SetLineColor(kRed+1);
    h_electron_A->SetFillColorAlpha(kRed+1, 0.3);
    h_electron_A->Draw("HIST");

    c_angle->cd(4);
    h_positron_A->SetLineColor(kBlue+1);
    h_positron_A->SetFillColorAlpha(kBlue+1, 0.3);
    h_positron_A->Draw("HIST");

    c_angle->SaveAs("damsa_angular_distributions.png");
    G4cout << "Saved: damsa_angular_distributions.png" << G4endl;

    // ================================================================
    // PLOT 3: Overlay — all energy spectra on one plot → PNG
    // ================================================================
    TCanvas* c_overlay = new TCanvas("c_overlay", "Energy Overlay", 900, 600);
    c_overlay->SetLogy();   // log Y scale — helps see all species at once

    h_photon_E->SetLineColor(kGreen+2);
    h_neutron_E->SetLineColor(kOrange+2);
    h_electron_E->SetLineColor(kRed+1);
    h_positron_E->SetLineColor(kBlue+1);

    // Draw all on same pad
    h_photon_E->Draw("HIST");
    h_neutron_E->Draw("HIST SAME");
    h_electron_E->Draw("HIST SAME");
    h_positron_E->Draw("HIST SAME");

    TLegend* leg = new TLegend(0.65, 0.65, 0.88, 0.88);
    leg->AddEntry(h_photon_E,   "Photons",   "l");
    leg->AddEntry(h_neutron_E,  "Neutrons",  "l");
    leg->AddEntry(h_electron_E, "Electrons", "l");
    leg->AddEntry(h_positron_E, "Positrons", "l");
    leg->Draw();

    c_overlay->SaveAs("damsa_energy_overlay.png");
    G4cout << "Saved: damsa_energy_overlay.png" << G4endl;

    // ================================================================
    // Also save .root file for anyone who wants to open it in ROOT later
    // ================================================================
    TFile* rootFile = new TFile("damsa_distributions.root", "RECREATE");
    h_photon_E->Write();   h_photon_A->Write();
    h_neutron_E->Write();  h_neutron_A->Write();
    h_electron_E->Write(); h_electron_A->Write();
    h_positron_E->Write(); h_positron_A->Write();
    rootFile->Close();
    delete rootFile;
    G4cout << "Saved: damsa_distributions.root" << G4endl;

    // ================================================================
    // Plain-text summary file — readable without any special software
    // ================================================================
    G4int exitPhotons  = analysis->GetTargetExitPhotons();
    G4int exitNeutrons = analysis->GetTargetExitNeutrons();
    G4int detPhotons   = analysis->GetDetectorPhotons();
    G4int detNeutrons  = analysis->GetDetectorNeutrons();
    G4int fwdPhotons   = analysis->GetForwardPhotons();

    G4double photonAcc  = (exitPhotons  > 0) ? 100.0 * detPhotons  / exitPhotons  : 0.0;
    G4double neutronAcc = (exitNeutrons > 0) ? 100.0 * detNeutrons / exitNeutrons : 0.0;
    G4double fwdFrac    = (detPhotons   > 0) ? 100.0 * fwdPhotons  / detPhotons   : 0.0;

    std::ofstream txt("damsa_distributions_summary.txt");
    txt << "DAMSA Energy & Angular Distributions Summary\n";
    txt << "============================================\n";
    txt << "Events run:   " << nEvents  << "\n";
    txt << "Beam:         8 GeV electrons\n";
    txt << "Geometry:     VDC -75cm to -40cm | Si layers -40cm to -30cm\n\n";

    txt << "TARGET EXIT\n";
    txt << "-----------\n";
    txt << "  Photons:  " << exitPhotons  << "\n";
    txt << "  Neutrons: " << exitNeutrons << "\n\n";

    txt << "DETECTOR ENTRANCE\n";
    txt << "-----------------\n";
    txt << "  Photons:         " << detPhotons  << "  (" << std::fixed << std::setprecision(2) << photonAcc  << "% acceptance)\n";
    txt << "  Neutrons:        " << detNeutrons << "  (" << neutronAcc << "% acceptance)\n";
    txt << "  Electrons:       " << nElectrons  << "\n";
    txt << "  Positrons:       " << nPositrons  << "\n";
    txt << "  Forward photons: " << fwdPhotons  << "  (" << fwdFrac << "% of detected photons)\n\n";

    txt << "OUTPUT FILES\n";
    txt << "------------\n";
    txt << "  damsa_energy_distributions.png  - 2x2 grid, energy per particle\n";
    txt << "  damsa_angular_distributions.png - 2x2 grid, angle per particle\n";
    txt << "  damsa_energy_overlay.png        - all species overlaid, log scale\n";
    txt << "  damsa_distributions.root        - ROOT file for further analysis\n";
    txt.close();
    G4cout << "Saved: damsa_distributions_summary.txt" << G4endl;

    // Print to terminal too
    analysis->PrintSummary();

    G4cout << "\n=============================================" << G4endl;
    G4cout << "Output files:" << G4endl;
    G4cout << "  damsa_energy_distributions.png" << G4endl;
    G4cout << "  damsa_angular_distributions.png" << G4endl;
    G4cout << "  damsa_energy_overlay.png" << G4endl;
    G4cout << "  damsa_distributions.root" << G4endl;
    G4cout << "  damsa_distributions_summary.txt" << G4endl;
    G4cout << "=============================================" << G4endl;

    delete c_energy;
    delete c_angle;
    delete c_overlay;
    delete runManager;
    return 0;
}