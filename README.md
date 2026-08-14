# 🏪 Gestion Magasin — Version Web

Application web complète de gestion de magasin : **backend en C++17** exposant
une API REST, et **frontend en HTML/CSS/JavaScript** natif (aucun framework,
aucune dépendance à installer côté navigateur).

Le backend embarque son propre serveur HTTP (aucune installation d'Apache,
Nginx ou Node.js nécessaire) et sert directement les fichiers du frontend :
tout tourne avec un seul exécutable.

## ✨ Fonctionnalités

- **Caisse** : constitution d'un panier multi-produits en direct, vérification
  automatique du stock disponible, association optionnelle à un client,
  encaissement en un clic.
- **Produits** : ajout, suppression, recherche en temps réel, badge visuel de
  stock faible.
- **Clients** : ajout, suppression, système de points de fidélité (1 point
  tous les 10 DH dépensés, calculé automatiquement à chaque vente).
- **Statistiques** : chiffre d'affaires, valeur du stock, top produits
  vendus, liste des produits en stock faible — tout se met à jour en direct.
- **Persistance automatique** : toutes les données sont sauvegardées en CSV
  côté serveur après chaque opération.

## 🏗️ Architecture

```
GestionMagasinWeb/
├── backend/                   # API REST en C++17
│   ├── include/                 # En-têtes des classes métier
│   │   ├── Produit.hpp / Client.hpp / Vente.hpp       (modèles)
│   │   ├── Stock.hpp / ClientManager.hpp / VenteManager.hpp  (gestionnaires + CSV)
│   │   ├── ApiServer.hpp        # Serveur HTTP + définition des routes
│   │   └── Utils.hpp
│   ├── src/                     # Implémentations (.cpp)
│   ├── external/                # Dépendances header-only (voir plus bas)
│   │   ├── httplib.h             # Serveur HTTP (cpp-httplib)
│   │   └── json.hpp              # Sérialisation JSON (nlohmann/json)
│   ├── data/                    # Fichiers CSV générés à l'exécution
│   └── CMakeLists.txt
├── frontend/                   # Interface web (aucune dépendance externe)
│   ├── index.html
│   ├── css/style.css
│   └── js/app.js                # Appelle l'API via fetch()
├── .gitignore
├── LICENSE
└── README.md
```

La logique métier (`Produit`, `Client`, `Vente`, `Stock`, `ClientManager`,
`VenteManager`) est **exactement la même architecture orientée objet** que
dans une version console classique : elle ne sait rien de HTTP. C'est
`ApiServer` qui fait le pont entre cette logique et le web, en traduisant
chaque requête HTTP en appel de méthode, et chaque réponse en JSON.

### Dépendances (déjà incluses, rien à installer)

- **[cpp-httplib](https://github.com/yhirose/cpp-httplib)** : serveur HTTP
  en un seul fichier `.h`, embarqué dans `backend/external/`.
- **[nlohmann/json](https://github.com/nlohmann/json)** : sérialisation JSON
  en un seul fichier `.h`, embarquée dans `backend/external/`.

Ces deux bibliothèques sont **header-only** : pas de `.so`/`.dll` à installer,
elles sont directement compilées avec le projet.

## 🔧 Prérequis

- Un compilateur C++17 (g++ ≥ 9, clang ≥ 10, ou MSVC récent)
- [CMake](https://cmake.org/) ≥ 3.10 (recommandé) — ou `g++` seul en secours
- Un navigateur web (Chrome, Firefox, Safari…)
- **Aucun** prérequis côté frontend : pas de `npm install`, pas de Node.js.

## 🚀 Installation et lancement

> ⚠️ **Important** : les commandes ci-dessous doivent être lancées depuis le
> dossier `backend/` (pas depuis `backend/build/`). Le serveur utilise des
> chemins relatifs (`data/…` et `../frontend`) qui supposent que le
> répertoire de travail courant est `backend/`.

### Avec CMake (recommandé)

```bash
git clone https://github.com/<votre-utilisateur>/GestionMagasinWeb.git
cd GestionMagasinWeb/backend

mkdir build && cd build
cmake ..
cmake --build .
cd ..                          # on revient dans backend/ avant de lancer

./build/gestion_magasin_api    # Linux/Mac
.\build\gestion_magasin_api.exe   # Windows
```

### Sans CMake (g++ direct)

```bash
git clone https://github.com/<votre-utilisateur>/GestionMagasinWeb.git
cd GestionMagasinWeb/backend

g++ -std=c++17 -Wall -Wextra -Iinclude -Iexternal -pthread src/*.cpp -o build/gestion_magasin_api
./build/gestion_magasin_api
```

Le terminal affiche :

```
=== Gestion Magasin — API REST ===
Serveur démarré sur http://localhost:8080
Ouvrez cette adresse dans votre navigateur.
```

Ouvrez **http://localhost:8080** dans votre navigateur : l'interface web
s'affiche directement, aucune autre étape n'est nécessaire.

## 📡 Référence de l'API REST

Toutes les routes renvoient et acceptent du JSON. Base URL : `/api`.

| Méthode | Route | Description |
|---|---|---|
| `GET` | `/produits` | Liste tous les produits (`?nom=…` pour rechercher, `?faible=true` pour le stock faible) |
| `POST` | `/produits` | Ajoute un produit `{nom, categorie, prix, quantite, seuilAlerte}` |
| `PUT` | `/produits/:id` | Modifie un produit existant |
| `DELETE` | `/produits/:id` | Supprime un produit |
| `GET` | `/clients` | Liste tous les clients (`?nom=…` pour rechercher) |
| `POST` | `/clients` | Ajoute un client `{nom, telephone, email}` |
| `DELETE` | `/clients/:id` | Supprime un client |
| `GET` | `/ventes` | Historique complet des ventes |
| `POST` | `/ventes` | Encaisse une vente `{clientId, panier: [{produitId, quantite}]}` |
| `GET` | `/stats` | Chiffre d'affaires, valeur du stock, top produits, alertes stock faible |

Exemple d'encaissement :

```bash
curl -X POST http://localhost:8080/api/ventes \
  -H "Content-Type: application/json" \
  -d '{"clientId": 1, "panier": [{"produitId": 1, "quantite": 2}]}'
```

## 🗂️ Format des fichiers CSV (backend/data/)

| Fichier               | Colonnes                                             |
|------------------------|-------------------------------------------------------|
| `produits.csv`         | `id;nom;categorie;prix;quantite;seuilAlerte`          |
| `clients.csv`          | `id;nom;telephone;email;pointsFidelite`               |
| `ventes.csv`           | `id;date;clientId` (-1 si aucun client)               |
| `lignes_ventes.csv`    | `venteId;produitId;nomProduit;prixUnitaire;quantite`  |

## 🔭 Pistes d'amélioration

- Authentification (admin / vendeur) avec droits différenciés
- Annulation / remboursement d'une vente (recréditer le stock)
- Gestion des fournisseurs et bons de réapprovisionnement
- Export des statistiques en PDF
- Migration du CSV vers SQLite pour plus de robustesse
- Tests automatisés (Catch2 côté backend)

## 📄 Licence

Ce projet est sous licence MIT — voir le fichier [LICENSE](LICENSE).
