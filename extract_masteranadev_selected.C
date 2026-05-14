/*
There is a root file called MasterAnaDev_mc_AnaTuple_run00111100_Playlist.root. I used MakeClass to generate MC_MasterAnaDev.h. Now I want a script that works with MasterAnaDev tree and select events satisfying
1.a only 1 truth proton (i.e., in the array of truth_proton_E, only the first is filled, others are default -1)
1.b has no other particle than muon (i.e., truth_pi0_E is all default -1, truth_pi_E also all default -1)
2.a only 1 reconstructed proton (i.e., MasterAnaDev_proton_Px_fromdEdx is not default -9999, and MasterAnaDev_sec_protons_E_fromdEdx is not filled)
2.b only 1 reconstructed muon (i.e., MasterAnaDev_muon_E is not a default value)
2.c no other particles (i.e., MasterAnaDev_hadron_pion_E_corr is default -1, pi0_E is default -9999)
For the selected events, the script output a CSV file that has the format of
#evt, 2,
#1, muon, Emu true (value from truth_muon_E), pmux true (truth_muon_px), pmuy, pmuz, #2, proton Ep true (value from truth_proton_E), ppx true (truth_proton_px), ppy true, ppz true
#1, muon, Emu (value from MasterAnaDev_muon_E), pmux (MasterAnaDev_muon_Px), pmuy, pmuz, #2, proton, Ep (value from MasterAnaDev_proton_E_fromdEdx), ppx (MasterAnaDev_proton_Px_fromdEdx), ppy, ppz
Put my prompt as comment in the begining of the script.
*/

#include <fstream>
#include <iomanip>
#include <iostream>

#include <TFile.h>
#include <TTree.h>

namespace {

constexpr double kKineticEnergyThresholdMeV = 50.0;
constexpr double kMuonMassMeV = 105.6583755;
constexpr double kProtonMassMeV = 938.27208816;
constexpr double kChargedPionMassMeV = 139.57039;
constexpr double kPi0MassMeV = 134.9768;

bool passes_ke_threshold(double total_energy_mev, double mass_mev) {
  return total_energy_mev > mass_mev + kKineticEnergyThresholdMeV;
}

bool all_below_ke_threshold(const Double_t* values, int size, double mass_mev) {
  for (int i = 0; i < size; ++i) {
    if (passes_ke_threshold(values[i], mass_mev)) {
      return false;
    }
  }
  return true;
}

bool only_first_above_ke_threshold(const Double_t* values, int size, double mass_mev) {
  if (!passes_ke_threshold(values[0], mass_mev)) {
    return false;
  }
  for (int i = 1; i < size; ++i) {
    if (passes_ke_threshold(values[i], mass_mev)) {
      return false;
    }
  }
  return true;
}

}  // namespace

void extract_masteranadev_selected(
    const char* input_file = "MasterAnaDev_mc_AnaTuple_run00111100_Playlist.root",
    const char* output_csv = "masteranadev_selected_events.csv") {
  TFile* file = TFile::Open(input_file, "READ");
  if (!file || file->IsZombie()) {
    std::cerr << "Failed to open input file: " << input_file << '\n';
    return;
  }

  TTree* tree = nullptr;
  file->GetObject("MasterAnaDev", tree);
  if (!tree) {
    file->GetObject("MasterAnaDev/Tuple", tree);
  }
  if (!tree) {
    std::cerr << "Failed to find TTree 'MasterAnaDev' or 'MasterAnaDev/Tuple' in "
              << input_file << '\n';
    file->Close();
    return;
  }

  Double_t eventID = -1.0;

  Double_t truth_muon_E = -1.0;
  Double_t truth_muon_px = -1.0;
  Double_t truth_muon_py = -1.0;
  Double_t truth_muon_pz = -1.0;
  Double_t truth_pi0_E[20];
  Double_t truth_pi_E[20];
  Double_t truth_proton_E[20];
  Double_t truth_proton_px[20];
  Double_t truth_proton_py[20];
  Double_t truth_proton_pz[20];

  Double_t pi0_E = -9999.0;
  Double_t MasterAnaDev_muon_E = -9999.0;
  Double_t MasterAnaDev_muon_Px = -9999.0;
  Double_t MasterAnaDev_muon_Py = -9999.0;
  Double_t MasterAnaDev_muon_Pz = -9999.0;
  Double_t MasterAnaDev_proton_E_fromdEdx = -9999.0;
  Double_t MasterAnaDev_proton_Px_fromdEdx = -9999.0;
  Double_t MasterAnaDev_proton_Py_fromdEdx = -9999.0;
  Double_t MasterAnaDev_proton_Pz_fromdEdx = -9999.0;
  Int_t MasterAnaDev_sec_protons_E_fromdEdx_sz = 0;
  Double_t MasterAnaDev_sec_protons_E_fromdEdx[12];
  Double_t MasterAnaDev_hadron_pion_E_corr[10];

  tree->SetBranchStatus("*", 0);
  tree->SetBranchStatus("eventID", 1);
  tree->SetBranchStatus("truth_muon_E", 1);
  tree->SetBranchStatus("truth_muon_px", 1);
  tree->SetBranchStatus("truth_muon_py", 1);
  tree->SetBranchStatus("truth_muon_pz", 1);
  tree->SetBranchStatus("truth_pi0_E", 1);
  tree->SetBranchStatus("truth_pi_E", 1);
  tree->SetBranchStatus("truth_proton_E", 1);
  tree->SetBranchStatus("truth_proton_px", 1);
  tree->SetBranchStatus("truth_proton_py", 1);
  tree->SetBranchStatus("truth_proton_pz", 1);
  tree->SetBranchStatus("pi0_E", 1);
  tree->SetBranchStatus("MasterAnaDev_muon_E", 1);
  tree->SetBranchStatus("MasterAnaDev_muon_Px", 1);
  tree->SetBranchStatus("MasterAnaDev_muon_Py", 1);
  tree->SetBranchStatus("MasterAnaDev_muon_Pz", 1);
  tree->SetBranchStatus("MasterAnaDev_proton_E_fromdEdx", 1);
  tree->SetBranchStatus("MasterAnaDev_proton_Px_fromdEdx", 1);
  tree->SetBranchStatus("MasterAnaDev_proton_Py_fromdEdx", 1);
  tree->SetBranchStatus("MasterAnaDev_proton_Pz_fromdEdx", 1);
  tree->SetBranchStatus("MasterAnaDev_sec_protons_E_fromdEdx_sz", 1);
  tree->SetBranchStatus("MasterAnaDev_sec_protons_E_fromdEdx", 1);
  tree->SetBranchStatus("MasterAnaDev_hadron_pion_E_corr", 1);

  tree->SetBranchAddress("eventID", &eventID);
  tree->SetBranchAddress("truth_muon_E", &truth_muon_E);
  tree->SetBranchAddress("truth_muon_px", &truth_muon_px);
  tree->SetBranchAddress("truth_muon_py", &truth_muon_py);
  tree->SetBranchAddress("truth_muon_pz", &truth_muon_pz);
  tree->SetBranchAddress("truth_pi0_E", truth_pi0_E);
  tree->SetBranchAddress("truth_pi_E", truth_pi_E);
  tree->SetBranchAddress("truth_proton_E", truth_proton_E);
  tree->SetBranchAddress("truth_proton_px", truth_proton_px);
  tree->SetBranchAddress("truth_proton_py", truth_proton_py);
  tree->SetBranchAddress("truth_proton_pz", truth_proton_pz);
  tree->SetBranchAddress("pi0_E", &pi0_E);
  tree->SetBranchAddress("MasterAnaDev_muon_E", &MasterAnaDev_muon_E);
  tree->SetBranchAddress("MasterAnaDev_muon_Px", &MasterAnaDev_muon_Px);
  tree->SetBranchAddress("MasterAnaDev_muon_Py", &MasterAnaDev_muon_Py);
  tree->SetBranchAddress("MasterAnaDev_muon_Pz", &MasterAnaDev_muon_Pz);
  tree->SetBranchAddress("MasterAnaDev_proton_E_fromdEdx", &MasterAnaDev_proton_E_fromdEdx);
  tree->SetBranchAddress("MasterAnaDev_proton_Px_fromdEdx", &MasterAnaDev_proton_Px_fromdEdx);
  tree->SetBranchAddress("MasterAnaDev_proton_Py_fromdEdx", &MasterAnaDev_proton_Py_fromdEdx);
  tree->SetBranchAddress("MasterAnaDev_proton_Pz_fromdEdx", &MasterAnaDev_proton_Pz_fromdEdx);
  tree->SetBranchAddress("MasterAnaDev_sec_protons_E_fromdEdx_sz",
                         &MasterAnaDev_sec_protons_E_fromdEdx_sz);
  tree->SetBranchAddress("MasterAnaDev_sec_protons_E_fromdEdx",
                         MasterAnaDev_sec_protons_E_fromdEdx);
  tree->SetBranchAddress("MasterAnaDev_hadron_pion_E_corr", MasterAnaDev_hadron_pion_E_corr);

  std::ofstream out(output_csv);
  if (!out) {
    std::cerr << "Failed to open output CSV: " << output_csv << '\n';
    file->Close();
    return;
  }

  out << std::setprecision(17);

  const Long64_t nentries = tree->GetEntries();
  Long64_t selected = 0;
  Long64_t pass_truth_one_proton = 0;
  Long64_t pass_truth_no_other_particles = 0;
  Long64_t pass_reco_one_proton = 0;
  Long64_t pass_reco_one_muon = 0;
  Long64_t pass_reco_no_other_particles = 0;
  Long64_t pass_reco_pion_default = 0;
  Long64_t pass_reco_pi0_default = 0;
  Long64_t pass_all_truth = 0;
  Long64_t pass_all_reco = 0;
  Long64_t pass_reco_one_proton_and_pion_default = 0;
  Long64_t pass_reco_one_proton_and_pi0_default = 0;
  for (Long64_t entry = 0; entry < nentries; ++entry) {
    tree->GetEntry(entry);

    const bool truth_one_proton =
        only_first_above_ke_threshold(truth_proton_E, 20, kProtonMassMeV);
    const bool truth_no_other_particles =
        all_below_ke_threshold(truth_pi0_E, 20, kPi0MassMeV) &&
        all_below_ke_threshold(truth_pi_E, 20, kChargedPionMassMeV);

    int reco_secondary_protons_above_threshold = 0;
    for (int i = 0; i < MasterAnaDev_sec_protons_E_fromdEdx_sz; ++i) {
      if (passes_ke_threshold(MasterAnaDev_sec_protons_E_fromdEdx[i], kProtonMassMeV)) {
        ++reco_secondary_protons_above_threshold;
      }
    }

    const bool reco_one_proton =
        passes_ke_threshold(MasterAnaDev_proton_E_fromdEdx, kProtonMassMeV) &&
        reco_secondary_protons_above_threshold == 0;
    const bool reco_one_muon =
        passes_ke_threshold(MasterAnaDev_muon_E, kMuonMassMeV);
    const bool reco_pion_default =
        only_first_above_ke_threshold(MasterAnaDev_hadron_pion_E_corr, 10,
                                      kChargedPionMassMeV);
    const bool reco_pi0_default =
        !passes_ke_threshold(pi0_E, kPi0MassMeV);
    const bool reco_no_other_particles = reco_pion_default && reco_pi0_default;

    if (truth_one_proton) {
      ++pass_truth_one_proton;
    }
    if (truth_no_other_particles) {
      ++pass_truth_no_other_particles;
    }
    if (reco_one_proton) {
      ++pass_reco_one_proton;
    }
    if (reco_one_muon) {
      ++pass_reco_one_muon;
    }
    if (reco_pion_default) {
      ++pass_reco_pion_default;
    }
    if (reco_pi0_default) {
      ++pass_reco_pi0_default;
    }
    if (reco_no_other_particles) {
      ++pass_reco_no_other_particles;
    }
    if (reco_one_proton && reco_pion_default) {
      ++pass_reco_one_proton_and_pion_default;
    }
    if (reco_one_proton && reco_pi0_default) {
      ++pass_reco_one_proton_and_pi0_default;
    }
    if (truth_one_proton && truth_no_other_particles) {
      ++pass_all_truth;
    }
    if (reco_one_proton && reco_one_muon && reco_no_other_particles) {
      ++pass_all_reco;
    }

    if (!(truth_one_proton && truth_no_other_particles &&
          reco_one_proton && reco_one_muon && reco_no_other_particles)) {
      continue;
    }

    out << static_cast<long long>(eventID) << ",2\n";
    out << "1,muon,"
        << truth_muon_E << ','
        << truth_muon_px << ','
        << truth_muon_py << ','
        << truth_muon_pz << ','
        << "2,proton,"
        << truth_proton_E[0] << ','
        << truth_proton_px[0] << ','
        << truth_proton_py[0] << ','
        << truth_proton_pz[0] << '\n';
    out << "1,muon,"
        << MasterAnaDev_muon_E << ','
        << MasterAnaDev_muon_Px << ','
        << MasterAnaDev_muon_Py << ','
        << MasterAnaDev_muon_Pz << ','
        << "2,proton,"
        << MasterAnaDev_proton_E_fromdEdx << ','
        << MasterAnaDev_proton_Px_fromdEdx << ','
        << MasterAnaDev_proton_Py_fromdEdx << ','
        << MasterAnaDev_proton_Pz_fromdEdx << '\n';
    ++selected;
  }

  std::cout << "Scanned " << nentries << " entries and wrote "
            << selected << " selected events to " << output_csv << '\n';
  std::cout << "Cutflow:"
            << " truth_one_proton=" << pass_truth_one_proton
            << " truth_no_other_particles=" << pass_truth_no_other_particles
            << " reco_one_proton=" << pass_reco_one_proton
            << " reco_one_muon=" << pass_reco_one_muon
            << " reco_pion_default=" << pass_reco_pion_default
            << " reco_pi0_default=" << pass_reco_pi0_default
            << " reco_no_other_particles=" << pass_reco_no_other_particles
            << " pass_all_truth=" << pass_all_truth
            << " reco_one_proton_and_pion_default="
            << pass_reco_one_proton_and_pion_default
            << " reco_one_proton_and_pi0_default="
            << pass_reco_one_proton_and_pi0_default
            << " pass_all_reco=" << pass_all_reco
            << '\n';

  file->Close();
}
