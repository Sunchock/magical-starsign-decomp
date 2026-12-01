# Magical Starsign — Décompilation Matching (NDS)

Projet de décompilation *matching* en C/C++ de **Magical Starsign** sur Nintendo DS (version européenne `AVCP` / `MAGICALVACA2`).

L'objectif est de reconstruire un code source propre et fidèle au binaire d'origine, compilable octet par octet avec le compilateur Metrowerks CodeWarrior ARM de l'époque. Aucun fichier propriétaire (ROM, BIOS, assets) n'est inclus dans ce dépôt.

---

## Informations techniques

| Élément | Valeur |
| :--- | :--- |
| **Jeu** | Magical Starsign (EU) — `MAGICALVACA2` (`AVCP`) |
| **SDK détecté** | NitroSDK `3.0.30002` (+ `Actimagine:VX`, `NINTENDO:BACKUP`) |
| **Compilateur cible** | Metrowerks CodeWarrior ARM (`mwccarm` `2.0/sp1p5`) |
| **Modules** | `arm9` (main), `itcm`, `dtcm`, 13 overlays (`ov000` à `ov012`) |
| **SHA-256 ROM cible** | `017088083D4F39449BF0620CAB40E90455F4846D5B7704827E3FFA408F20739B` |

---

## État d'avancement

* [x] **Phase 1 — Socle technique & Outillage** : extraction/rebuild SHA-256 validé, configuration `ds-decomp` générée (`arm9`, `itcm`, `dtcm`, 13 overlays), relink matching **16/16 modules OK** via `mwldarm` + `scripts/build.py`.
* [ ] **Phase 2 — Cartographie du binaire** : memory map NDS, identification des fonctions NitroSDK `3.0.30002`, cartographie du rôle des 13 overlays.
* [ ] **Phase 3 — Analyse dynamique & structures clés** : repérage des structures RAM et des systèmes principaux du jeu.
* [ ] **Phase 4 — Décompilation incrémentale en C** : réécriture et validation `objdiff` module par module.

---

## Structure du dépôt

* `config/` — Configuration `ds-decomp` (sections, symboles, relocations, delinks pour ARM9, ITCM, DTCM et overlays).
* `scripts/` — Scripts d'automatisation du build et de vérification (`scripts/build.py`).
* `docs/` — Documentation technique et guide d'installation ([docs/install.md](docs/install.md)).
* `src/` & `include/` — *(à venir)* Code source C/C++ et en-têtes décompilés.

---

## Démarrage rapide

Consulte le guide complet dans [docs/install.md](docs/install.md) pour installer les prérequis, extraire ta propre ROM légale et lancer la vérification :

```powershell
python scripts/build.py
```
