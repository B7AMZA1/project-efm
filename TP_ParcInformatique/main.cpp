#include "EquipementReseau.h"
#include "ParcInformatique.h"
#include "PosteTravail.h"
#include "Serveur.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>

namespace {
void verifier(bool condition, const std::string& message) {
    if (!condition) throw std::runtime_error(message);
}

void verifierMontant(double valeur, double attendu) {
    verifier(std::abs(valeur - attendu) < 0.000001, "Montant inattendu");
}

template<class Exception, class Action>
void verifierException(Action action, const std::string& message) {
    try { action(); }
    catch (const Exception&) { return; }
    throw std::runtime_error(message);
}

void afficherBilan() {
    ParcInformatique parc;
    verifier(parc.ajouterEquipement(std::make_unique<PosteTravail>(
        "DELL-2024-001", "Dell", "Latitude 5540", 2024, 14000, "Ubuntu 24.04", 64)), "Ajout poste 1");
    verifier(parc.ajouterEquipement(std::make_unique<PosteTravail>(
        "HP-2025-002", "HP", "EliteBook 840", 2025, 9000, "Windows 11", 16, "A. Idrissi")), "Ajout poste 2");
    verifier(parc.ajouterEquipement(std::make_unique<Serveur>(
        "HPE-SRV-104", "HPE", "ProLiant DL380", 2023, 65000, 32, 8, true)), "Ajout serveur 1");
    verifier(parc.ajouterEquipement(std::make_unique<Serveur>(
        "DELL-SRV-105", "Dell", "PowerEdge R350", 2024, 28000, 8, 4, false)), "Ajout serveur 2");
    verifier(parc.ajouterEquipement(std::make_unique<EquipementReseau>(
        "CSCO-SW-09", "Cisco", "Catalyst 9200", 2024, 22000, 48, 10, "192.168.10.1")), "Ajout reseau 1");
    verifier(parc.ajouterEquipement(std::make_unique<EquipementReseau>(
        "UBNT-AP-06", "Ubiquiti", "UniFi U6 Pro", 2025, 2400, 2, 1, "192.168.10.6")), "Ajout reseau 2");
    verifier(Equipement::getNbEquipementsActifs() == 6, "Compteur apres ajouts");

    bool doublon = parc.ajouterEquipement(std::make_unique<PosteTravail>(
        "DELL-2024-001", "Dell", "Latitude 5540", 2024, 14000, "Ubuntu", 32));
    verifier(!doublon, "Doublon accepte");
    verifier(Equipement::getNbEquipementsActifs() == 6, "Compteur apres doublon");
    std::cout << "[OK] Doublon refuse\n";

    auto* poste = dynamic_cast<PosteTravail*>(parc.rechercherParId(1));
    verifier(poste != nullptr, "Poste introuvable");
    poste->affecterUtilisateur("M. Ben Abdellah");
    verifier(parc.rechercherParNumeroSerie("DELL-2024-001") == poste, "Recherche par serie");
    verifier(parc.rechercherParId(-1) == nullptr, "Recherche absente");
    auto* serveur = parc.rechercherParNumeroSerie("HPE-SRV-104");
    auto* reseau = parc.rechercherParNumeroSerie("CSCO-SW-09");
    verifier(serveur && reseau, "Equipement introuvable");
    serveur->changerEtat(EtatEquipement::EN_MAINTENANCE);
    reseau->changerEtat(EtatEquipement::HORS_SERVICE);
    verifierMontant(reseau->calculerCoutMaintenance(), 0);
    verifierException<std::logic_error>([&] { reseau->changerEtat(EtatEquipement::EN_SERVICE); },
                                        "Reactivation acceptee");
    std::cout << "[OK] Affectation, etats et reactivation interdite\n";
    parc.afficherInventaire();
    parc.afficherParEtat(EtatEquipement::EN_SERVICE);
    verifierMontant(parc.calculerCoutTotalAcquisition(), 140400);
    verifierMontant(parc.calculerCoutTotalMaintenance(), 10883);
    std::cout << "=== BILAN AVANT SUPPRESSION ===\n"
              << "Equipements actifs en memoire : " << Equipement::getNbEquipementsActifs() << '\n'
              << "Cout total acquisition : " << parc.calculerCoutTotalAcquisition() << " DH\n"
              << "Cout annuel maintenance : " << parc.calculerCoutTotalMaintenance() << " DH\n";
    verifier(parc.supprimerEquipement(2), "Suppression echouee");
    verifier(!parc.supprimerEquipement(2), "Suppression absente acceptee");
    verifier(Equipement::getNbEquipementsActifs() == 5, "Compteur apres suppression");
    verifierMontant(parc.calculerCoutTotalAcquisition(), 131400);
    verifierMontant(parc.calculerCoutTotalMaintenance(), 10433);
    std::cout << "[OK] Suppression ID 2 | actifs=" << Equipement::getNbEquipementsActifs()
              << " | acquisition=" << parc.calculerCoutTotalAcquisition()
              << " DH | maintenance=" << parc.calculerCoutTotalMaintenance() << " DH\n";
}

void testerCasLimites() {
    verifier(Equipement::getNbEquipementsActifs() == 0, "Fuite apres destruction du parc");
    {
        PosteTravail p32("P32", "Dell", "A", 1990, 1000, "Linux", 32);
        PosteTravail p64("P64", "Dell", "B", 2024, 1000, "Linux", 64);
        PosteTravail copie(p32);
        verifier(copie.getId() != p32.getId(), "Identifiant de copie non unique");
        verifier(Equipement::getNbEquipementsActifs() == 3, "Compteur de copie");
        verifierMontant(p32.calculerCoutMaintenance(), 50);
        verifierMontant(p64.calculerCoutMaintenance(), 75);
        p32.changerEtat(EtatEquipement::EN_MAINTENANCE);
        p32.changerEtat(EtatEquipement::EN_SERVICE);
        p32.changerEtat(EtatEquipement::HORS_SERVICE);
        verifierMontant(p32.calculerCoutMaintenance(), 0);
        verifierException<std::logic_error>([&] { p32.changerEtat(EtatEquipement::EN_MAINTENANCE); }, "Etat terminal");
        verifierException<std::invalid_argument>([&] { p64.setPrixAchat(0); }, "Prix nul");
        verifierException<std::invalid_argument>([&] { p64.setPrixAchat(std::numeric_limits<double>::infinity()); }, "Prix infini");
        verifierMontant(p64.getPrixAchat(), 1000);
        verifierException<std::invalid_argument>([&] { p64.changerEtat(static_cast<EtatEquipement>(99)); }, "Etat invalide");
        Serveur s16("S16", "HPE", "A", 2024, 1000, 16, 1, false);
        Serveur s32("S32", "HPE", "B", 2024, 1000, 32, 2, true);
        verifierMontant(s16.calculerCoutMaintenance(), 100);
        verifierMontant(s32.calculerCoutMaintenance(), 340);
        EquipementReseau r9("R9", "Cisco", "A", 2024, 1000, 4, 9, "10.0.0.1");
        EquipementReseau r10("R10", "Cisco", "B", 2024, 1000, 4, 10, "10.0.0.2");
        verifierMontant(r9.calculerCoutMaintenance(), 70);
        verifierMontant(r10.calculerCoutMaintenance(), 90);
        verifierException<std::invalid_argument>([] { PosteTravail p("", "Dell", "A", 2024, 1, "Linux", 8); }, "Serie vide");
        verifierException<std::invalid_argument>([] { Serveur s("X", "HPE", "A", 1989, 1, 8, 1, false); }, "Annee invalide");
        verifierException<std::invalid_argument>([] { Serveur s("X", "HPE", "A", 2024, 1, 0, 1, false); }, "CPU invalide");
        verifierException<std::invalid_argument>([] { EquipementReseau r("X", "Cisco", "A", 2024, 1, 1, 0, "10.0.0.1"); }, "Debit invalide");
        verifier(Equipement::getNbEquipementsActifs() == 7, "Compteur apres construction invalide");
        std::cout << "[OK] Seuils RAM, CPU, debit, copie et validations | actifs="
                  << Equipement::getNbEquipementsActifs() << '\n';
    }
    verifier(Equipement::getNbEquipementsActifs() == 0, "Compteur final");
    std::cout << "[OK] Fin de bloc et destructions | actifs=0\n";
}
}

int main() {
    std::cout << std::fixed << std::setprecision(2);
    try {
        afficherBilan();
        testerCasLimites();
        std::cout << "Tous les tests ont reussi.\n";
        return 0;
    } catch (const std::exception& erreur) {
        std::cerr << "Echec : " << erreur.what() << '\n';
        return 1;
    }
}
