#include "ParcInformatique.h"

#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <utility>

bool ParcInformatique::ajouterEquipement(std::unique_ptr<Equipement> equipement) {
    if (!equipement) throw std::invalid_argument("Equipement nul");
    if (rechercherParNumeroSerie(equipement->getNumeroSerie())) return false;
    equipements.push_back(std::move(equipement));
    return true;
}

Equipement* ParcInformatique::rechercherParId(int id) const {
    for (const auto& equipement : equipements)
        if (equipement->getId() == id) return equipement.get();
    return nullptr;
}

Equipement* ParcInformatique::rechercherParNumeroSerie(const std::string& sn) const {
    for (const auto& equipement : equipements)
        if (equipement->getNumeroSerie() == sn) return equipement.get();
    return nullptr;
}

bool ParcInformatique::supprimerEquipement(int id) {
    const auto it = std::find_if(equipements.begin(), equipements.end(),
        [id](const auto& equipement) { return equipement->getId() == id; });
    if (it == equipements.end()) return false;
    equipements.erase(it);
    return true;
}

void ParcInformatique::afficherInventaire() const {
    std::cout << "=== INVENTAIRE COMPLET DU PARC INFORMATIQUE ===\n";
    for (const auto& equipement : equipements) equipement->afficherInfos();
}

void ParcInformatique::afficherParEtat(EtatEquipement etat) const {
    std::cout << "=== INVENTAIRE : " << etatToString(etat) << " ===\n";
    for (const auto& equipement : equipements)
        if (equipement->getEtat() == etat) equipement->afficherInfos();
}

double ParcInformatique::calculerCoutTotalAcquisition() const {
    double total = 0;
    for (const auto& equipement : equipements) total += equipement->getPrixAchat();
    return total;
}

double ParcInformatique::calculerCoutTotalMaintenance() const {
    double total = 0;
    for (const auto& equipement : equipements) total += equipement->calculerCoutMaintenance();
    return total;
}
