#include "EquipementReseau.h"

#include <cmath>
#include <iostream>
#include <stdexcept>

EquipementReseau::EquipementReseau(const std::string& numeroSerie, const std::string& marque,
                                   const std::string& modele, int anneeAcquisition, double prixAchat,
                                   int nbPorts, double debitGbps, const std::string& adresseIP)
    : Equipement(numeroSerie, marque, modele, anneeAcquisition, prixAchat),
      nbPorts(nbPorts), debitGbps(debitGbps), adresseIP(adresseIP) {
    if (nbPorts <= 0 || !std::isfinite(debitGbps) || debitGbps <= 0 || adresseIP.empty())
        throw std::invalid_argument("Ports, debit ou adresse IP invalides");
}

void EquipementReseau::afficherInfos() const {
    Equipement::afficherInfos();
    std::cout << "  Details: Ports=" << nbPorts << " | Debit=" << debitGbps
              << " Gbps | IP Admin=" << adresseIP << '\n';
}

double EquipementReseau::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) return 0;
    return 0.07 * getPrixAchat() + (debitGbps >= 10 ? 5.0 * nbPorts : 0);
}

std::string EquipementReseau::getCategorie() const { return "Equipement reseau"; }
