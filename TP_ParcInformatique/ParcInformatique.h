#ifndef PARCINFORMATIQUE_H
#define PARCINFORMATIQUE_H

#include "Equipement.h"

#include <memory>
#include <string>
#include <vector>

class ParcInformatique {
public:
    ParcInformatique() = default;
    ParcInformatique(const ParcInformatique&) = delete;
    ParcInformatique& operator=(const ParcInformatique&) = delete;

    // Le parc prend possession de l'objet, meme si son numero est deja present.
    bool ajouterEquipement(std::unique_ptr<Equipement> equipement);
    // Pointeurs non proprietaires, invalides apres suppression de l'objet ou du parc.
    Equipement* rechercherParId(int id) const;
    Equipement* rechercherParNumeroSerie(const std::string& sn) const;
    bool supprimerEquipement(int id);
    void afficherInventaire() const;
    void afficherParEtat(EtatEquipement etat) const;
    double calculerCoutTotalAcquisition() const;
    double calculerCoutTotalMaintenance() const;

private:
    std::vector<std::unique_ptr<Equipement>> equipements;
};

#endif
