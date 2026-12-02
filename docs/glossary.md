# Glossaire — Termes techniques & Acronymes

Ce glossaire explique en mots simples les termes matériels, logiciels et d'outillage rencontrés dans la décompilation de *Magical Starsign* sur Nintendo DS.

---

## 1. Matériel Nintendo DS

| Terme / Acronyme | Définition vulgarisée |
| :--- | :--- |
| **ROM** (*Read-Only Memory*) | Le fichier image complet de la cartouche du jeu. Il contient tout : le code exécutable, les graphismes, les musiques, les cartes et les textes. |
| **ARM9** | Le **processeur principal** de la Nintendo DS (architecture ARMv5TE). Il fait tourner quasiment tout le jeu : logique de gameplay, combats, menus, 3D, lecture des fichiers. C'est la cible principale de cette décompilation. |
| **ARM7** | Le **processeur secondaire** de la Nintendo DS (architecture ARMv4T). Il travaille en arrière-plan comme copilote pour l'audio, l'écran tactile, l'horloge interne et le sans-fil. |
| **RAM** (*Random Access Memory*) | La mémoire de travail principale de la console (**4 Mo**). C'est là que le jeu vit pendant une partie : code chargé, PV/PM de l'équipe, inventaire, position sur la carte, état des combats. |
| **ITCM** (*Instruction Tightly Coupled Memory*) | Une petite mémoire **ultra-rapide** (32 Ko) collée directement au processeur ARM9, dédiée au code critique qui doit tourner sans aucun ralentissement (par exemple le décodeur vidéo Mobiclip ou certaines routines temps réel). |
| **DTCM** (*Data Tightly Coupled Memory*) | L'équivalent d'ITCM pour les **données** (16 Ko) : tables d'accès très fréquent et pile d'exécution (*stack*) de l'ARM9. |
| **VRAM** (*Video RAM*) | La mémoire vidéo dédiée aux graphismes (décors 2D/3D, textures, tuiles et sprites affichés sur les deux écrans). |
| **OAM** (*Object Attribute Memory*) | La zone mémoire (2 Ko) qui décrit la liste des sprites affichés à l'écran (position X/Y, taille, palette, priorité). |
| **Registres I/O** (*Input/Output*) | Des adresses mémoire spéciales (`0x04000000+`) branchées directement sur le matériel de la console : état des boutons, réglages des écrans, transferts DMA, interruptions. |
| **DMA** (*Direct Memory Access*) | Un mécanisme matériel qui copie rapidement des blocs de mémoire (par exemple de la RAM vers la VRAM) sans occuper le processeur. |
| **BIOS / SWI** (*Software Interrupt*) | Des petites routines utilitaires gravées dans la console elle-même (décompression LZ77, attente de rafraîchissement d'écran `VBlank`, copie mémoire rapide `CpuSet`). |

---

## 2. Structure d'un jeu Nintendo DS

| Terme / Acronyme | Définition vulgarisée |
| :--- | :--- |
| **NitroSDK** | La « boîte à outils » logicielle officielle fournie par Nintendo aux studios DS (ici version **`3.0.30002`**). Elle regroupe les fonctions standard : système (`OS_*`), fichiers (`FS_*`), graphismes (`GX_*`), mémoire (`MI_*`), écran tactile (`TP_*`), horloge (`RTC_*`), communication ARM9↔ARM7 (`PXI_*`), etc. |
| **Actimagine VX (Mobiclip)** | Une bibliothèque vidéo tierce intégrée au jeu pour décoder et afficher les cinématiques sur les deux écrans de la DS. |
| **MSL** (*Metrowerks Standard Library*) | La bibliothèque C/C++ standard fournie avec le compilateur d'époque (fonctions de base comme `memcpy`, gestion des nombres flottants, initialisation des constructeurs C++). |
| **`crt0`** (*C Runtime 0*) | Le tout premier code exécuté au démarrage de la cartouche (`Entry`), avant même la fonction principale du jeu (`NitroMain`). Il remet la mémoire à zéro, copie `ITCM`/`DTCM` au bon endroit et initialise la bibliothèque C. |
| **Overlay** | Un **module de code interchangeable**. Comme la RAM de la DS ne fait que 4 Mo, le jeu ne peut pas charger tout son code en même temps. Il découpe donc les grands écrans (exploration, combat, menu, titre, vidéos…) en *overlays* chargés et déchargés à la volée au même emplacement mémoire. |
| **`.text`** | La section d'un binaire qui contient le **code exécutable** (les instructions machine). |
| **`.rodata`** | La section des **données constantes** en lecture seule (chemins de fichiers, tables de constantes). |
| **`.data`** | La section des **variables globales initialisées** (qui ont une valeur de départ précise). |
| **`.bss`** | La section des **variables globales initialisées à zéro**. Elles ne prennent pas de place sur la cartouche : la console réserve simplement leur espace en RAM et le met à zéro au démarrage. |
| **Symbole** | Un nom lisible donné à une adresse mémoire (une fonction comme `NitroMain` ou une variable globale). Les jeux commerciaux sont livrés sans symboles ; la décompilation consiste en partie à les retrouver. |
| **Relocation** | Une note qui indique à l'éditeur de liens comment mettre à jour une adresse dans le code quand un module ou une fonction bouge en mémoire. |
| **XREF** (*Cross-Reference*) | Une référence croisée : la liste de tous les endroits du code qui appellent une fonction ou lisent/modifient une variable donnée. |
| **Machine à états** (*State Machine*) | Un schéma de programmation classique dans les jeux vidéo où une variable indique l'état courant (titre, exploration, combat, menu…) et dirige la boucle principale vers le bon gestionnaire. |

---

## 3. Décompilation *matching* & Outillage

| Terme / Acronyme | Définition vulgarisée |
| :--- | :--- |
| **Décompilation *matching*** | Méthode consistant à réécrire un programme en C/C++ de sorte qu'une fois recompilé avec le compilateur d'époque, le binaire produit soit **strictement identique bit pour bit** à l'original. Cela garantit l'absence de bugs cachés. |
| **Ghidra** | Logiciel open-source de rétro-ingénierie qui désassemble le binaire en instructions ARM, propose une estimation en pseudo-C et permet d'annoter fonctions, types et XREFs. |
| **`ds-decomp` (`dsd`)** | Boîte à outils en ligne de commande dédiée à la décompilation Nintendo DS. Elle extrait la ROM, découpe les binaires en fichiers objets relogeables (`delink`), génère le script d'édition de liens (`lcf`), vérifie les empreintes de chaque module (`check modules`) et génère la configuration `objdiff`. |
| **Delink** | Opération inverse de l'édition de liens (*linking*) : on redécoupe un binaire complet en morceaux intermédiaires (`.o`) pour pouvoir ensuite remplacer un morceau à la fois par notre propre code C compilé. |
| **LCF** (*Linker Command File*) | Fichier de règles indiquant à l'éditeur de liens dans quel ordre exact et à quelles adresses mémoire assembler tous les modules du jeu. |
| **`mwccarm` / `mwldarm`** | Le compilateur C/C++ (`mwccarm`) et l'éditeur de liens (`mwldarm`) Metrowerks CodeWarrior ARM d'époque (version `2.0/sp1p5`). Indispensable pour retrouver exactement les mêmes instructions machine que les développeurs d'origine. |
| **`objdiff`** | Outil visuel qui compare côte à côte le code assembleur d'une fonction originale et celui de notre fonction recompilée en C, mettant en évidence la moindre différence d'instruction ou de registre. |
| **SHA-256** | Une empreinte cryptographique unique calculée sur un fichier. Si un seul bit change dans le binaire reconstruit, le SHA-256 change complètement : c'est la preuve mathématique d'un *match* parfait. |
