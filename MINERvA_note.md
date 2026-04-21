# Notes for the First Pass v0

## Particle Content

| Particle | Multiplicity | Relevant Branches | Notes |
| --- | --- | --- | --- |
| Muon | At most 1 | `MasterAnaDev_muon_E` | Reconstructed energy and 4-momentum. Same as `MasterAnaDev_leptonE`. |
| Proton | Up to 2 | `MasterAnaDev_proton_Px_fromdEdx`, `MasterAnaDev_sec_protons_Px_fromdEdx` | Use `MasterAnaDev_proton_Px_fromdEdx` for the primary proton and `MasterAnaDev_sec_protons_Px_fromdEdx` for the secondary proton. |
| Pion | Many allowed | `MasterAnaDev_hadron_pion_E_corr`, `MasterAnaDev_pion_E` | Proton tracks are also reconstructed as pions to calculate energy. `MasterAnaDev_hadron_pion_E_corr` is similar to `MasterAnaDev_pion_E`, sometimes differing by a few percent. Which one should be used? |
| Gamma | Up to 2 | `gamma1_E`, `gamma2_E` | Only for pi0 gamma pairs? Can there be a single gamma? |
| Pi0 | At most 1 | `pi0_E` |  |
