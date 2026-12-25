# Rapport du TP 4 — Gestion d’un parc informatique

**Module** Programmation C avancée et complexité · **Niveau** CI 1 · **Langage** C++17

## 1. Analyse et modélisation

### 1.1. Comparaison avec une approche modulaire en C

**a)** Une solution C peut utiliser une structure commune avec un discriminant et une union contenant les champs propres à chaque catégorie. Le programme doit consulter le discriminant avant de lire le membre correspondant. Une mauvaise lecture, une gestion incorrecte des chaînes allouées ou une libération oubliée peuvent entraîner des erreurs. Les accès directs et les tests de type répétés dispersent les règles dans plusieurs fonctions. Des structures distinctes sont aussi possibles, avec une interface commune à construire explicitement.

**b)** Une fonction C peut utiliser un `switch` sur le type et appliquer une formule différente dans chaque branche. Ajouter un onduleur impose alors d’ajouter son type, ses données et une branche au calcul, puis de revoir les autres fonctions qui distinguent les catégories. Une table de pointeurs de fonctions permettrait aussi le polymorphisme en C, au prix d’une convention explicite.

**c)** En C++, les données privées sont modifiées par des méthodes contrôlées. `changerEtat` refuse toute transition depuis `HORS_SERVICE`. En C, une structure publique permet une affectation directe du champ. Un type opaque et des fonctions d’accès peuvent protéger cette règle, mais cette protection demande une organisation explicite de l’interface.

### 1.2. Responsabilités des classes

| Classe | Données et rôle | Services principaux |
| --- | --- | --- |
| `Equipement` | Identité, série, marque, modèle, année, prix, état et compteurs statiques | Accès en lecture, validation du prix et des états, affichage commun, interface virtuelle de catégorie et de maintenance |
| `PosteTravail` | Système d’exploitation, RAM, utilisateur | Affectation, fiche technique et maintenance |
| `Serveur` | Cœurs CPU, stockage, virtualisation | Fiche technique et maintenance |
| `EquipementReseau` | Ports, débit et adresse IP | Fiche technique et maintenance |
| `ParcInformatique` | Collection d’équipements possédés exclusivement | Ajout, recherche, suppression, affichage, filtrage et totaux |

### 1.3. Architecture

Le schéma figure dans `conception.txt`. Les trois catégories héritent publiquement de `Equipement`. Le parc possède ses objets au moyen de `std::unique_ptr`, ce qui établit une composition avec durée de vie contrôlée par le parc.

## 2. Encapsulation

### 2.1–2.2. États et validation

`EtatEquipement` est une énumération fortement typée. `etatToString` produit les libellés lisibles et rejette une valeur inconnue. Les attributs sont privés. Les accesseurs sont `const` car ils ne modifient pas l’objet. Le constructeur vérifie la série, la marque, le modèle, l’année et le prix. `setPrixAchat` refuse les nombres non finis ou inférieurs ou égaux à zéro. La série est fixée à la construction pour éviter qu’une modification ultérieure crée un doublon dans le parc.

Une transition depuis `HORS_SERVICE` lève `std::logic_error`. Le programme teste la maintenance, le retour en service, la réforme et le refus de réactivation. `afficherInfos` présente les informations communes et le coût calculé par la classe concrète.

### 2.3. Pourquoi aucun `setId` public ?

L’identifiant doit rester unique pendant toute la vie de l’objet. Un mutateur public permettrait de créer des collisions et de rendre les recherches ambiguës. L’attribution reste donc interne à la classe.

## 3. Construction et durée de vie

### 3.1–3.3. Compteurs, copie et destruction

`prochainId` commence à 1 et avance lors de la construction de la partie de base. Le constructeur de copie attribue une nouvelle identité et augmente le compteur d’objets actifs. Le destructeur virtuel le décrémente. L’affectation par copie est interdite pour conserver l’identité de l’objet cible. Une construction dérivée qui échoue après la construction de la base détruit cette dernière et corrige le compteur. Un identifiant peut donc être consommé lors d’un ajout refusé ou d’une construction dérivée invalide.

Le compteur mesure les objets présents en mémoire, y compris ceux qui sont hors service. Les tests créent des objets locaux et des objets possédés par le parc, puis vérifient le retour du compteur à zéro après leur destruction.

### 3.4. Liste d’initialisation

La liste initialise les membres avant l’exécution du corps du constructeur. Une affectation dans le corps intervient après leur initialisation. Une liste est indispensable pour un membre référence et pour un membre `const` de type scalaire sans initialiseur de membre. Elle est également nécessaire pour construire une base dépourvue de constructeur par défaut lorsque la construction par défaut serait requise autrement.

## 4. Héritage

### 4.1–4.3. Spécialisation et maintenance

Chaque constructeur dérivé initialise la base dans sa liste et contrôle ses attributs propres. Chaque affichage appelle `Equipement::afficherInfos()` puis présente les détails de la catégorie. Le coût annuel est nul pour tout équipement hors service.

| Catégorie | Formule si l’équipement est en service ou en maintenance |
| --- | --- |
| Poste | 5 % du prix + 25 si la RAM dépasse 32 Go |
| Serveur | 10 % du prix + 15 par cœur au-delà de 16 |
| Réseau | 7 % du prix + 5 par port si le débit atteint 10 Gbps |

Les seuils sont testés dans `main.cpp`. Le sujet mentionne des suppléments en euros et affiche des montants en DH dans son exemple. Le programme applique les valeurs numériques données sans conversion et affiche DH comme dans cet exemple. Une conversion réelle nécessiterait un taux de change fourni.

### 4.4. Visibilité `protected`

Un membre `protected` est accessible dans la classe et ses classes dérivées, ainsi que dans les contextes autorisés par les règles d’accès de C++. Garder les données privées et fournir des accesseurs contrôlés limite les endroits où les invariants peuvent être modifiés. Les classes dérivées dépendent alors moins de la représentation interne de la base.

## 5. Polymorphisme et gestion du parc

### 5.1. Classe abstraite

`calculerCoutMaintenance` et `getCategorie` sont virtuelles pures. `Equipement` est donc abstraite dans la version finale. Les classes concrètes redéfinissent ces méthodes et `afficherInfos` avec `override`. Les appels à travers un pointeur de base sélectionnent la bonne implémentation à l’exécution.

### 5.2. Destructeur virtuel

En C++17, supprimer un objet dérivé par un pointeur de base dont le destructeur n’est pas virtuel entraîne un comportement indéfini. Le destructeur dérivé peut ne pas être appelé et des ressources peuvent ne pas être libérées. Le destructeur virtuel garantit la destruction de l’objet concret puis de sa base.

### 5.3. Gestionnaire

Le parc utilise `std::vector<std::unique_ptr<Equipement>>`. L’ajout prend possession du pointeur reçu. Si la série existe déjà, il renvoie `false` et détruit l’objet reçu. Un pointeur nul provoque `std::invalid_argument`. Les recherches renvoient un pointeur brut non propriétaire ou `nullptr`. Ce pointeur devient invalide lorsque l’objet est supprimé ou que le parc est détruit. La suppression renvoie `false` si l’identifiant est absent. Les totaux parcourent tous les objets enregistrés, y compris ceux hors service pour le coût d’acquisition.

### 5.4. Principe ouvert/fermé

Pour ajouter une imprimante réseau, il suffit de créer une classe dérivée qui implémente les méthodes virtuelles et de l’instancier lors de l’ajout. Le parc continue à manipuler l’interface `Equipement`. Il n’a pas besoin de connaître la nouvelle catégorie pour rechercher, filtrer ou calculer les totaux. Le code de création des objets peut évoluer pour proposer ce nouveau type.

## 6. Validation et complexité

### 6.1. Scénario exécuté

La démonstration ajoute deux postes, deux serveurs et deux équipements réseau. Elle vérifie le refus d’une série en double, l’affectation d’un utilisateur après recherche, la mise en maintenance d’un serveur et la réforme d’un équipement réseau. Elle affiche l’inventaire complet puis les équipements en service. Les totaux avant suppression sont 140 400 pour l’acquisition et 10 883 pour la maintenance. Après suppression de l’ID 2, ils valent 131 400 et 10 433. Le compteur passe de 6 à 5, puis à 0 à la destruction du parc.

Les tests complémentaires couvrent les seuils de 32 Go, 16 cœurs et 10 Gbps, les prix invalides, une série vide, une année antérieure à 1990, des caractéristiques invalides, une valeur d’état inconnue et la copie avec un nouvel ID. Les vérifications déclenchent une exception et un code de sortie non nul en cas d’échec. La trace réelle figure dans `execution.txt`.

### 6.2. Analyse algorithmique

Pour `n` équipements, dans le pire cas

| Opération | Temps | Justification |
| --- | --- | --- |
| `ajouterEquipement` | O(n) | Recherche linéaire de la série, puis insertion en fin ; une réallocation peut déplacer les pointeurs |
| `rechercherParId` | O(n) | Parcours jusqu’à l’élément ou la fin |
| `supprimerEquipement` | O(n) | Recherche puis décalage des éléments suivants dans le vecteur |
| `calculerCoutTotalMaintenance` | O(n) | Un calcul par équipement |

Le stockage est O(n). Hors stockage et réallocation éventuelle du vecteur, ces parcours utilisent O(1) d’espace auxiliaire. Pour 500 000 équipements et des recherches fréquentes par ID, `std::unordered_map<int, std::unique_ptr<Equipement>>` offre une recherche O(1) en moyenne, O(n) dans le pire cas. Un second index par série peut accélérer le contrôle des doublons, avec un coût mémoire et des mises à jour supplémentaires. `std::map` offre O(log n) au pire pour la recherche.

La résolution d’un appel virtuel est O(1) dans le modèle usuel de la table virtuelle. Le calcul du total reste O(n), car il faut visiter chaque équipement. Le coût concret dépend notamment de la mémoire et de la prédiction des branchements.

### 6.3. Synthèse comparative

1. En C, une structure publique expose directement ses champs.
2. Une interface opaque peut protéger ces champs avec des fonctions dédiées.
3. En C++, les attributs privés limitent les modifications aux méthodes autorisées.
4. La règle de réforme est ainsi centralisée dans `changerEtat`.
5. Les constructeurs vérifient les données avant leur utilisation.
6. Les fichiers séparés rendent les responsabilités de chaque classe visibles.
7. L’héritage partage les informations communes aux équipements.
8. Les méthodes virtuelles expriment les différences de comportement.
9. Une approche C peut reproduire ce mécanisme avec des pointeurs de fonctions.
10. Cette approche demande de maintenir les conventions de types et d’appels.
11. En C, la libération des allocations doit être organisée explicitement.
12. Ici, les pointeurs intelligents libèrent les objets à la fin de leur possession.
13. Le destructeur virtuel assure la destruction de chaque type concret.
14. Le compteur permet de vérifier la durée de vie pendant les tests.
15. Une nouvelle catégorie implémente l’interface de la classe abstraite.
16. Le gestionnaire conserve son fonctionnement pour cette nouvelle catégorie.
