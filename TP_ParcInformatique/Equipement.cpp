#include "Equipement.h"

#include <cmath>
#include <iostream>
#include <stdexcept>

int Equipement::prochainId = 1;
int Equipement::nbEquipementsActifs = 0;

std::string etatToString(EtatEquipement etat) {
    switch (etat) {
        case EtatEquipement::EN_SERVICE: return "En service";
        case EtatEquipement::EN_MAINTENANCE: return "En maintenance";
        case EtatEquipement::HORS_SERVICE: return "Hors service";
    }
    throw std::invalid_argument("Etat d'equipement invalide");
}

Equipement::Equipement(const std::string& numeroSerie, const std::string& marque,
                       const std::string& modele, int anneeAcquisition, double prixAchat)
    : id(0), numeroSerie(numeroSerie), marque(marque), modele(modele),
      anneeAcquisition(anneeAcquisition), prixAchat(prixAchat),
      etat(EtatEquipement::EN_SERVICE) {
    if (numeroSerie.empty() || marque.empty() || modele.empty())
        throw std::invalid_argument("Serie, marque et modele doivent etre renseignes");
    if (anneeAcquisition < 1990)
        throw std::invalid_argument("Annee d'acquisition anterieure a 1990");
    setPrixAchat(prixAchat);
    id = prochainId++;
    ++nbEquipementsActifs;
}

Equipement::Equipement(const Equipement& autre)
    : id(0), numeroSerie(autre.numeroSerie), marque(autre.marque), modele(autre.modele),
      anneeAcquisition(autre.anneeAcquisition), prixAchat(autre.prixAchat), etat(autre.etat) {
    id = prochainId++;
    ++nbEquipementsActifs;
}

Equipement::~Equipement() { --nbEquipementsActifs; }

int Equipement::getId() const { return id; }
const std::string& Equipement::getNumeroSerie() const { return numeroSerie; }
const std::string& Equipement::getMarque() const { return marque; }
const std::string& Equipement::getModele() const { return modele; }
int Equipement::getAnneeAcquisition() const { return anneeAcquisition; }
double Equipement::getPrixAchat() const { return prixAchat; }
EtatEquipement Equipement::getEtat() const { return etat; }
int Equipement::getNbEquipementsActifs() { return nbEquipementsActifs; }

void Equipement::setPrixAchat(double prixAchat) {
    if (!std::isfinite(prixAchat) || prixAchat <= 0)
        throw std::invalid_argument("Le prix d'achat doit etre fini et strictement positif");
    this->prixAchat = prixAchat;
}

void Equipement::changerEtat(EtatEquipement nouvelEtat) {
    if (etat == EtatEquipement::HORS_SERVICE)
        throw std::logic_error("Un equipement hors service ne peut plus changer d'etat");
    (void)etatToString(nouvelEtat); // Refuse aussi une valeur d'enumeration invalide.
    etat = nouvelEtat;
}

void Equipement::afficherInfos() const {
    std::cout << "[ID #" << id << "] " << getCategorie() << " | SN: " << numeroSerie
              << " | " << marque << ' ' << modele << " (" << anneeAcquisition << ")\n"
              << "  Etat: " << etatToString(etat) << " | Prix achat: " << prixAchat
              << " DH | Maintenance/an: " << calculerCoutMaintenance() << " DH\n";
}
