# Mini Shell

## Description

Mini Shell est un projet Epitech de programmation système en **C**, regroupant deux étapes :
- **Minishell 1** : création d'un interpréteur de commandes UNIX basique inspiré de TCSH
- **Minishell 2** : enrichissement du shell avec la gestion des pipes, redirections et séparateurs

L'objectif final est de disposer d'un shell fonctionnel, étape clé vers le projet **42sh**.

---

## Objectifs

- Implémenter un interpréteur de commandes UNIX en C
- Gérer l'environnement, le PATH et les builtins
- Ajouter la gestion des pipes, redirections et séparateurs
- Gérer correctement les priorités d'exécution et les codes de retour

---

## Fonctionnalités

### Minishell 1 — Base du shell
- Affichage d'un prompt et attente de saisie utilisateur
- Exécution de commandes via le `PATH` ou chemin absolu
- Gestion de l'environnement (copie et restauration de l'env initial)
- Code de retour identique à la commande exécutée
- Gestion des erreurs sur la sortie d'erreur (exit code `84`)

**Builtins implémentés :**

| Builtin     | Description                              |
|-------------|------------------------------------------|
| `cd`        | Changement de répertoire                 |
| `setenv`    | Définition d'une variable d'environnement|
| `unsetenv`  | Suppression d'une variable d'env         |
| `env`       | Affichage de l'environnement             |
| `exit`      | Quitter le shell                         |

### Minishell 2 — Fonctionnalités avancées
- Gestion des **séparateurs** (`;`)
- Gestion des **pipes** (`|`)
- Gestion des **redirections** :
  - `>` — redirection sortie standard
  - `<` — redirection entrée standard
  - `>>` — redirection en append
  - `<<` — here-doc
- Gestion des **priorités** d'exécution

---

## Utilisation

```bash
./mysh                          # Lancement interactif
echo "commande" | ./mysh        # Mode non-interactif
```

### Exemples

```bash
# Minishell 1
$> pwd
/tmp
$> cd test
$> pwd
/tmp/test

# Minishell 2 — pipes et séparateurs
$> ls -l; ls -l | wc -l
$> mkdir test ; cd test ; ls -a ; ls | cat | wc -c > tutu ; cat tutu
```
---

## Langage & Fonctions autorisées

| Élément       | Détail                                                                                      |
|---------------|---------------------------------------------------------------------------------------------|
| Langage       | C                                                                                           |
| Binaire       | `mysh`                                                                                      |
| Compilation   | Makefile                                                                                    |
| Minishell 1   | `malloc`, `free`, `fork`, `execve`, `wait`, `signal`, `getcwd`, `chdir`, `getline`, ...    |
| Minishell 2   | + `pipe`, `dup`, `dup2`                                                                     |

---

## Gestion des erreurs

- Les messages d'erreur sont écrits sur la **sortie d'erreur** (`stderr`)
- Le programme retourne le code `84` en cas d'erreur interne
- Le code de retour correspond à celui de la dernière commande exécutée

---

## Références

- [TCSH Documentation](https://www.tcsh.org/)
- [GNU C Library](https://www.gnu.org/software/libc/manual/)
- [UNIX Shell Specification](https://pubs.opengroup.org/onlinepubs/9699919799/)

---

## Auteurs

Projet réalisé dans le cadre du cursus **Epitech**.