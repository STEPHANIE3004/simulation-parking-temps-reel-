# 🅿️ Simulation Parking Temps Réel — C

Système de gestion de parking en temps réel développé en C pur. Gère l'entrée/sortie de véhicules, la répartition par niveaux, la tarification automatique et la génération de tickets imprimés.

## 📸 Aperçu

![Terminal Output](docs/screenshot_parking.png)

## 🎯 Fonctionnalités

- **20 places** réparties sur **2 niveaux**
- Attribution automatique de la première place libre
- **Réservation** de places spécifiques
- Calcul automatique de la tarification **(2,50 €/heure**, minimum 15 min)
- Génération de **tickets de sortie** formatés
- Affichage visuel de l'état du parking `[XX]` `[  ]` `[RR]`
- Détection des **doublons** et gestion du **parking complet**
- Statistiques globales (recettes, panier moyen, nb transactions)

## 🗂️ Structure

```
simulation-parking-temps-reel/
├── include/
│   └── parking.h        # Structures, constantes, prototypes
├── src/
│   ├── parking.c        # Logique métier complète
│   └── main.c           # 7 scénarios de simulation
├── docs/
│   └── screenshot_parking.png
├── Makefile
└── README.md
```

## ⚙️ Compilation & Exécution

```bash
# Linux / macOS
make run

# Windows (MinGW)
gcc -Wall -Iinclude -o parking_sim src/main.c src/parking.c
./parking_sim
```

## 💡 Scénarios simulés

| Scénario | Description |
|----------|-------------|
| 1 | Entrées successives de 5 véhicules |
| 2 | Réservation d'une place |
| 3 | Tentative de double entrée (refusée) |
| 4 | Sorties avec génération de tickets |
| 5 | Sortie d'un véhicule absent |
| 6 | Remplissage intensif du parking |
| 7 | Tentative d'entrée parking plein |

## 🛠️ Technologies

**C11** · **gcc** · **stdio / stdlib / string / time**

## 👩‍💻 Auteure

**Vanelle Stéphanie MANGOUA DJOUSSEU** — Recherche d'alternance en IA & Systèmes Embarqués
