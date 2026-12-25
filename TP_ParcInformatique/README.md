# TP 4 — Gestion d’un parc informatique

Projet C++17 de programmation orientée objet. Le programme exécute une démonstration automatique et vérifie les résultats du cahier des charges.

## Compilation et exécution

Avec g++ et Make sous Linux, macOS ou MSYS2

```sh
make
./gestion_parc
```

Compilation directe, également utilisable dans PowerShell avec MinGW g++

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic Equipement.cpp PosteTravail.cpp Serveur.cpp EquipementReseau.cpp ParcInformatique.cpp main.cpp -o gestion_parc
```

Exécuter ensuite `./gestion_parc` sous Unix ou `./gestion_parc.exe` sous Windows. Le code de sortie vaut 0 lorsque tous les contrôles réussissent.

## Contenu

- Les fichiers `.h` déclarent les classes et les fichiers `.cpp` définissent leurs méthodes.
- `main.cpp` réalise le scénario de six équipements et les contrôles des cas limites.
- `Rapport_TP.md` répond aux questions du TP et présente l’analyse de complexité.
- `conception.txt` contient le schéma des classes.
- `execution.txt` contient la trace de l’exécution vérifiée.

Le parc possède les équipements via `std::unique_ptr`. Les pointeurs retournés par les recherches sont non propriétaires et deviennent invalides après suppression de l’objet correspondant ou destruction du parc. Le numéro de série reste fixe après construction afin de préserver son unicité dans le parc.

Les montants sont affichés en DH, comme dans l’exemple de sortie du sujet. Les formules utilisent les valeurs numériques prescrites par le sujet sans conversion monétaire.
