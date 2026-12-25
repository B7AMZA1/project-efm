#ifndef EQUIPEMENT_H
#define EQUIPEMENT_H

#include <string>

enum class EtatEquipement { EN_SERVICE, EN_MAINTENANCE, HORS_SERVICE };

std::string etatToString(EtatEquipement etat);

class Equipement {
public:
    Equipement(const std::string& numeroSerie, const std::string& marque,
               const std::string& modele, int anneeAcquisition, double prixAchat);
    Equipement(const Equipement& autre);
    Equipement& operator=(const Equipement&) = delete;
    virtual ~Equipement();

    int getId() const;
    const std::string& getNumeroSerie() const;
    const std::string& getMarque() const;
    const std::string& getModele() const;
    int getAnneeAcquisition() const;
    double getPrixAchat() const;
    EtatEquipement getEtat() const;
    static int getNbEquipementsActifs();

    void setPrixAchat(double prixAchat);
    void changerEtat(EtatEquipement nouvelEtat);
    virtual void afficherInfos() const;
    virtual double calculerCoutMaintenance() const = 0;
    virtual std::string getCategorie() const = 0;

private:
    static int prochainId;
    static int nbEquipementsActifs;
    int id;
    std::string numeroSerie;
    std::string marque;
    std::string modele;
    int anneeAcquisition;
    double prixAchat;
    EtatEquipement etat;
};

#endif
