#include "PosteTravail.h"

#include <iostream>
#include <stdexcept>

PosteTravail::PosteTravail(const std::string& numeroSerie, const std::string& marque,
                           const std::string& modele, int anneeAcquisition, double prixAchat,
                           const std::string& os, int ramGo, const std::string& utilisateur)
    : Equipement(numeroSerie, marque, modele, anneeAcquisition, prixAchat),
      os(os), ramGo(ramGo), utilisateur(utilisateur) {
    if (os.empty() || ramGo <= 0 || utilisateur.empty())
        throw std::invalid_argument("OS, RAM et utilisateur invalides");
}

void PosteTravail::affecterUtilisateur(const std::string& nom) {
    if (nom.empty()) throw std::invalid_argument("Nom d'utilisateur vide");
    utilisateur = nom;
}

void PosteTravail::afficherInfos() const {
    Equipement::afficherInfos();
    std::cout << "  Details: OS=" << os << " | RAM=" << ramGo
              << " Go | Utilisateur=" << utilisateur << '\n';
}

double PosteTravail::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) return 0;
    return 0.05 * getPrixAchat() + (ramGo > 32 ? 25 : 0);
}

std::string PosteTravail::getCategorie() const { return "Poste de travail"; }
