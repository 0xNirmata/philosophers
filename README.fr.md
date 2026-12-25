# philosophers

[English](README.md) | Français

Une simulation en C du problème du dîner des philosophes, avec un thread par philosophe et un mutex par fourchette.

<!-- TODO(owner): capture d'une exécution dans le terminal, ou schéma des philosophes, des fourchettes et du thread moniteur -->

## Contexte

C'est un projet du cursus 42. Le programme s'utilise en ligne de commande et affiche chaque changement d'état d'un philosophe avec un horodatage en millisecondes.

## Fonctionnement

Chaque philosophe est un thread et chaque fourchette est un mutex. Un philosophe répète trois étapes : prendre deux fourchettes et manger, dormir, penser. Il s'arrête quand un philosophe est mort ou quand il a pris le nombre de repas demandé.

Un thread moniteur séparé parcourt les philosophes. Si plus de `time_to_die` millisecondes se sont écoulées depuis le début du dernier repas d'un philosophe, le moniteur lève le drapeau de fin et affiche la mort. Un philosophe qui a pris tous ses repas n'est plus contrôlé.

L'interblocage est évité par l'ordre de prise des fourchettes. Les philosophes pairs et impairs les prennent dans l'ordre inverse, donc ils ne peuvent pas tous tenir une fourchette en attendant la suivante.

Les délais passent par `ft_usleep`, qui dort pendant la moitié du temps restant, fait une attente active pendant la dernière milliseconde, et rend la main plus tôt si la simulation se termine.

## Dépendances

- Un compilateur C accessible sous le nom `cc`
- `make`
- Les threads POSIX

## Compilation et utilisation

```sh
make
```

`make clean` supprime les fichiers objets, `make fclean` supprime aussi l'exécutable, et `make re` recompile tout.

```
./philosophers number_of_philosophers time_to_die time_to_eat time_to_sleep [meals_per_philosopher]
```

| Argument                                      | Valeurs acceptées                                          |
| --------------------------------------------- | ---------------------------------------------------------- |
| `number_of_philosophers`                      | 0 à 200                                                    |
| `time_to_die`, `time_to_eat`, `time_to_sleep` | millisecondes, au moins 60                                 |
| `meals_per_philosopher`                       | optionnel ; sans lui la simulation tourne jusqu'à une mort |

Cinq philosophes, sept repas chacun. L'exécution se termine après 35 repas, sans mort.

```sh
./philosophers 5 800 200 200 7
```

Un `time_to_die` trop court pour l'alternance. Avec 4 philosophes, les voisins mangent à tour de rôle, donc les repas d'un même philosophe commencent à environ 400 ms d'intervalle, plus que `time_to_die`. Un philosophe meurt vers 310 ms.

```sh
./philosophers 4 310 200 100 5
```

Un philosophe seul n'a qu'une fourchette. Il meurt vers 800 ms.

```sh
./philosophers 1 800 200 200 5
```

Les lignes de sortie ressemblent à `801   1 died`. Le philosophe qui meurt et les horodatages exacts peuvent changer d'une exécution à l'autre.
