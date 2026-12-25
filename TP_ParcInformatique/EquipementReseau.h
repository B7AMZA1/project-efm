#ifndef EQUIPEMENTRESEAU_H
#define EQUIPEMENTRESEAU_H

#include "Equipement.h"

class EquipementReseau : public Equipement {
public:
    EquipementReseau(const std::string& numeroSerie, const std::string& marque,
                     const std::string& modele, int anneeAcquisition, double prixAchat,
                     int nbPorts, double debitGbps, const std::string& adresseIP);
    void afficherInfos() const override;
    double calculerCoutMaintenance() const override;
    std::string getCategorie() const override;

private:
    int nbPorts;
    double debitGbps;
    std::string adresseIP;
};

#endif
