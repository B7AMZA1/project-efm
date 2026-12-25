#include "Serveur.h"

#include <cmath>
#include <iostream>
#include <stdexcept>

Serveur::Serveur(const std::string& numeroSerie, const std::string& marque,
                 const std::string& modele, int anneeAcquisition, double prixAchat,
                 int nbCoeurs, double stockageTo, bool estVirtualise)
    : Equipement(numeroSerie, marque, modele, anneeAcquisition, prixAchat),
      nbCoeurs(nbCoeurs), stockageTo(stockageTo), estVirtualise(estVirtualise) {
    if (nbCoeurs <= 0 || !std::isfinite(stockageTo) || stockageTo <= 0)
        throw std::invalid_argument("Nombre de coeurs ou stockage invalide");
}

void Serveur::afficherInfos() const {
    Equipement::afficherInfos();
    std::cout << "  Details: CPU=" << nbCoeurs << " coeurs | Stockage=" << stockageTo
              << " To | Virtualise=" << (estVirtualise ? "Oui" : "Non") << '\n';
}

double Serveur::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) return 0;
    return 0.10 * getPrixAchat() + 15.0 * (nbCoeurs > 16 ? nbCoeurs - 16 : 0);
}

std::string Serveur::getCategorie() const { return "Serveur"; }
