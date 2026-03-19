#include <TCanvas.h>
#include <TH1F.h>
#include <TStyle.h>
#include <TROOT.h>

void plot_background_summary() {
    gStyle->SetOptStat(0);

    // -------------------------------
    // 1. Particles exiting target
    // -------------------------------
    const int nParticles = 4;
    const char* particleLabels[nParticles] = {"Neutrons", "Photons", "Electrons", "Positrons"};
    double exitingCounts[nParticles] = {958, 37825, 353, 75};
    double enteringCounts[nParticles] = {22, 1992, 29, 12};

    TCanvas *c1 = new TCanvas("c1", "Particle Counts", 1000, 700);
    c1->Divide(1,2);

    c1->cd(1);
    TH1F *hExit = new TH1F("hExit", "Particles Exiting Target;Particle Type;Counts", nParticles, 0, nParticles);
    for (int i = 0; i < nParticles; i++) {
        hExit->SetBinContent(i+1, exitingCounts[i]);
        hExit->GetXaxis()->SetBinLabel(i+1, particleLabels[i]);
    }
    hExit->SetFillColor(kBlue-9);
    hExit->SetBarWidth(0.5);
    hExit->SetBarOffset(0.25);
    hExit->Draw("BAR2");

    c1->cd(2);
    TH1F *hEnter = new TH1F("hEnter", "Particles Entering Detector;Particle Type;Counts", nParticles, 0, nParticles);
    for (int i = 0; i < nParticles; i++) {
        hEnter->SetBinContent(i+1, enteringCounts[i]);
        hEnter->GetXaxis()->SetBinLabel(i+1, particleLabels[i]);
    }
    hEnter->SetFillColor(kGreen-7);
    hEnter->SetBarWidth(0.5);
    hEnter->SetBarOffset(0.25);
    hEnter->Draw("BAR2");

    c1->SaveAs("particle_counts.png");


    // -------------------------------
    // 2. Photon energy spectrum
    // -------------------------------
    const int nPhotonE = 9;
    const char* photonEBins[nPhotonE] = {
        "0-0.1", "0.1-0.2", "0.2-0.3", "0.3-0.4", "0.4-0.5",
        "0.5-1", "1-2", "2-4", "4-8"
    };
    double photonECounts[nPhotonE] = {1992, 0, 0, 0, 0, 0, 0, 0, 0};

    TCanvas *c2 = new TCanvas("c2", "Photon Energy Spectrum", 1000, 600);
    TH1F *hPhotonE = new TH1F("hPhotonE", "Photon Energy Spectrum at Detector Entrance;Energy Bin (GeV);Counts", nPhotonE, 0, nPhotonE);
    for (int i = 0; i < nPhotonE; i++) {
        hPhotonE->SetBinContent(i+1, photonECounts[i]);
        hPhotonE->GetXaxis()->SetBinLabel(i+1, photonEBins[i]);
    }
    hPhotonE->SetFillColor(kRed-9);
    hPhotonE->Draw("HIST");
    c2->SaveAs("photon_energy_spectrum.png");


    // -------------------------------
    // 3. Photon angular distribution
    // -------------------------------
    const int nAng = 7;
    const char* angleBins[nAng] = {"0-5", "5-10", "10-20", "20-30", "30-45", "45-60", "60-90"};
    double photonAngCounts[nAng] = {289, 515, 1122, 43, 10, 9, 4};

    TCanvas *c3 = new TCanvas("c3", "Photon Angular Distribution", 1000, 600);
    TH1F *hPhotonAng = new TH1F("hPhotonAng", "Photon Angular Distribution at Detector Entrance;Angle Bin (deg);Counts", nAng, 0, nAng);
    for (int i = 0; i < nAng; i++) {
        hPhotonAng->SetBinContent(i+1, photonAngCounts[i]);
        hPhotonAng->GetXaxis()->SetBinLabel(i+1, angleBins[i]);
    }
    hPhotonAng->SetFillColor(kOrange-3);
    hPhotonAng->Draw("HIST");
    c3->SaveAs("photon_angular_distribution.png");


    // -------------------------------
    // 4. Neutron angular distribution
    // -------------------------------
    double neutronAngCounts[nAng] = {0, 2, 20, 0, 0, 0, 0};

    TCanvas *c4 = new TCanvas("c4", "Neutron Angular Distribution", 1000, 600);
    TH1F *hNeutronAng = new TH1F("hNeutronAng", "Neutron Angular Distribution at Detector Entrance;Angle Bin (deg);Counts", nAng, 0, nAng);
    for (int i = 0; i < nAng; i++) {
        hNeutronAng->SetBinContent(i+1, neutronAngCounts[i]);
        hNeutronAng->GetXaxis()->SetBinLabel(i+1, angleBins[i]);
    }
    hNeutronAng->SetFillColor(kCyan-6);
    hNeutronAng->Draw("HIST");
    c4->SaveAs("neutron_angular_distribution.png");


    // -------------------------------
    // 5. Electron angular distribution
    // -------------------------------
    double electronAngCounts[nAng] = {1, 3, 7, 6, 5, 5, 2};

    TCanvas *c5 = new TCanvas("c5", "Electron Angular Distribution", 1000, 600);
    TH1F *hElectronAng = new TH1F("hElectronAng", "Electron Angular Distribution at Detector Entrance;Angle Bin (deg);Counts", nAng, 0, nAng);
    for (int i = 0; i < nAng; i++) {
        hElectronAng->SetBinContent(i+1, electronAngCounts[i]);
        hElectronAng->GetXaxis()->SetBinLabel(i+1, angleBins[i]);
    }
    hElectronAng->SetFillColor(kMagenta-7);
    hElectronAng->Draw("HIST");
    c5->SaveAs("electron_angular_distribution.png");


    // -------------------------------
    // 6. Positron angular distribution
    // -------------------------------
    double positronAngCounts[nAng] = {0, 1, 5, 1, 2, 3, 0};

    TCanvas *c6 = new TCanvas("c6", "Positron Angular Distribution", 1000, 600);
    TH1F *hPositronAng = new TH1F("hPositronAng", "Positron Angular Distribution at Detector Entrance;Angle Bin (deg);Counts", nAng, 0, nAng);
    for (int i = 0; i < nAng; i++) {
        hPositronAng->SetBinContent(i+1, positronAngCounts[i]);
        hPositronAng->GetXaxis()->SetBinLabel(i+1, angleBins[i]);
    }
    hPositronAng->SetFillColor(kViolet-6);
    hPositronAng->Draw("HIST");
    c6->SaveAs("positron_angular_distribution.png");
}