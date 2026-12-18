# Miaou Miaou

Un contrôleur pour la borne d'arcade Axis, fait avec deux objets détournés : une pédale de machine à coudre, qu'on enfonce avec le pied, et une pompe à ballon, qu'on actionne avec les bras pour faire tourner une hélice.

La carte envoie deux valeurs au jeu : l'enfoncement de la pédale (`pedal`) et la rotation de l'hélice (`pump`).

## Matériel

- 1 carte Arduino Uno, branchée en USB sur la borne
- 1 pédale de machine à coudre : on utilise son potentiomètre linéaire de 1 MΩ. Les pistes du circuit secteur ont été coupées.
- 1 pompe à ballon, fixée face à une hélice imprimée en 3D
- 1 petit moteur à courant continu, qui porte l'hélice et sert de dynamo
- 2 résistances de 10 kΩ
- 1 demi-perfboard, sur laquelle le montage est soudé

## Câblage

| Pièce | Fil | Va vers |
|---|---|---|
| Pédale | violet | 5V |
| Pédale | bleu, le curseur | A0 |
| Pédale | blanc | résistance de 10 kΩ, puis GND |
| Moteur de l'hélice | rouge | résistance de 10 kΩ, puis A1 |
| Moteur de l'hélice | noir | GND |

## Connexion à la borne

Port série à 115200 bauds. Au démarrage, et à chaque `type:ping` de la borne, la carte répond :

```
type:ready__controller:miaoumiaou
```

## Messages

Toutes les 50 ms, la carte envoie deux lignes :

```
type:alternative__key:pedal__value:<valeur>
type:alternative__key:pump__value:<valeur>
```

| Clé | Valeurs mesurées | Ce que c'est |
|---|---|---|
| `pedal` | environ 125 à 1000 | L'enfoncement de la pédale : environ 125 relâchée, 500 à mi-course, 1000 enfoncée à fond. Elle revient seule au repos grâce à son ressort. |
| `pump` | 0 à environ 200 | La rotation de l'hélice : 0 à l'arrêt, la valeur monte quand on pompe et retombe quand on arrête. L'hélice ne compte que dans un sens. |

Les valeurs sont brutes : l'Arduino ne fait aucun calcul, aucun lissage, aucun seuil. Tout se règle dans le jeu.

## Téléverser le code

1. Installer l'Arduino IDE. Aucune bibliothèque n'est nécessaire.
2. Ouvrir `EcosystemAxisTest.ino`.
3. Choisir Outils → Carte → Arduino Uno, et le bon port.
4. Cliquer sur Téléverser.

Pour tester sans la borne : passer `PLOTTER` à `true` et ouvrir le Traceur série (115200 bauds). Le remettre à `false` avant de jouer.

## Équipe

Maeva (créa) et Thalia (tech), Gobelins, Master 1 ECNI, décembre 2026.
