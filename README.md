# Inverseur-CNH-en-controleur-HID
Transformation d'un inverseur de transmission New Holland en contrôleur USB personnalisé pour PC

📌 Présentation du projet
L'objectif de ce projet est de détourner un inverseur de transmission d'origine New Holland AutoCommand afin de le transformer en contrôleur USB HID reconnu directement par un ordinateur.

La manette utilisée est une pièce d'origine portant les références suivantes :

Modèle : New Holland AutoCommand
Référence : 151SLB44A4A1015
Référence complémentaire : 48111822
Marquage : 04/19
Le projet consiste à effectuer le reverse engineering de cette manette afin de comprendre le fonctionnement de ses capteurs, d'identifier les différentes positions et de reproduire leur fonctionnement à l'aide d'un Arduino Leonardo.

L'objectif final est de pouvoir utiliser cette véritable commande de transmission agricole dans des jeux comme Farming Simulator, sans avoir besoin du tracteur d'origine.

🎯 Objectifs
Comprendre le fonctionnement électrique de l'inverseur d'origine.
Identifier les capteurs et leurs combinaisons selon les positions.
Effectuer le reverse engineering du câblage.
Développer un programme Arduino permettant de reproduire les commandes.
Transformer la manette en périphérique USB HID.
Créer un support mécanique adapté à une utilisation sur bureau.
Permettre une utilisation dans Farming Simulator et d'autres applications PC.
🔧 Matériel utilisé

Composant	Fonction
Inverseur New Holland AutoCommand	Manette d'origine
Arduino Leonardo	Interface USB HID
5 capteurs analogiques	Détection des positions
Résistances 10 kΩ	Adaptation électrique
Câblage électrique	Connexion des capteurs
Support conçu en CAO	Fixation sur un bureau
🔌 Reverse engineering et câblage
Une phase de reverse engineering a été nécessaire pour comprendre le fonctionnement de l'inverseur.

Les différentes positions sont détectées grâce à cinq entrées analogiques de l'Arduino Leonardo.

Affectation des broches

Entrée	Fonction
A0	Reculer 1
A1	Neutre
A2	Parking 1
A3	Reculer 2
A10	Parking 2
Combinaisons détectées
Parking : A2 + A10
Avancer : A0 + A10
Reculer : A0 + A3
Neutre : A1
Les positions nécessitant deux capteurs sont validées uniquement lorsque les deux sont actifs.

🖥️ Transformation en contrôleur HID
L'Arduino Leonardo utilise son interface USB native pour communiquer directement avec le PC.

La manette est ainsi reconnue comme un périphérique de commande capable d'envoyer des événements clavier et multimédias.

Mode transmission

Position	Commande USB
Avancer	F13
Neutre	F14
Reculer	F15
Parking activé	Pavé numérique .
Parking désactivé	Pavé numérique .
Chaque changement de position génère un seul appui clavier, même si la manette reste maintenue dans cette position.

Le neutre reste accessible lorsque le parking est activé.

🧩 Conception mécanique – Support de bureau
En complément de la partie électronique, j'ai conçu une pièce en CAO destinée à recevoir et maintenir l'inverseur sur un bureau.

L'objectif est de transformer une commande initialement prévue pour être intégrée dans un tracteur en une véritable manette de bureau ergonomique.

Cette pièce permet :

De maintenir solidement l'inverseur.
De faciliter son utilisation sur un bureau.
De disposer d'un ensemble compact et pratique.
De conserver la commande d'origine New Holland.
Les fichiers de conception CAO et les éventuels fichiers d'impression 3D pourront être ajoutés au dépôt.
