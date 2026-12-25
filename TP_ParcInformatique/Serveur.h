#ifndef SERVEUR_H
#define SERVEUR_H

#include "Equipement.h"

class Serveur : public Equipement {
public:
    Serveur(const std::string& numeroSerie, const std::string& marque,
            const std::string& modele, int anneeAcquisition, double prixAchat,
            int nbCoeurs, double stockageTo, bool estVirtualise);
    void afficherInfos() const override;
    double calculerCoutMaintenance() const override;
    std::string getCategorie() const override;

private:
    int nbCoeurs;
    double stockageTo;
    bool estVirtualise;
};

#endif
