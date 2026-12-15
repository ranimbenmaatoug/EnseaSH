# Ensea in the Shell

## Présentation du projet

Ce projet consiste à développer un mini-shell en langage C, dans le cadre du TP de synthèse de programmation système de l'ENSEA.

L'objectif est de comprendre le fonctionnement d'un interpréteur de commandes simple sous Linux, notamment la lecture des commandes, la création de processus et leur exécution.

## Question 1 – Message d'accueil et affichage du prompt

Pour commencer, nous avons créé un programme qui affiche un message de bienvenue ainsi qu'une indication expliquant comment quitter le shell.

Nous avons utilisé la fonction write() pour afficher les différents messages dans le terminal en utilisant la sortie principale stdout (1)

Le prompt enseash % permet ensuite à l'utilisateur de savoir que le shell est prêt à recevoir une commande.

*Fonctions utilisées :*
- write() : affiche du texte dans le terminal.

L'exécution du code est présenté dans la capture ci-dessous :

<img width="821" height="110" alt="image" src="https://github.com/user-attachments/assets/eedbca7e-9ce4-4f4e-a61f-c30a1b1b7b0b" />

## Question 2 – Lecture et exécution d'une commande simple

Dans cette deuxième étape, nous avons ajouté la possibilité de lire une commande saisie par l'utilisateur et de l'exécuter.

Pour cela, nous avons utilisé plusieurs fonctions système :

- read() : récupère la commande saisie au clavier.
- fork() : crée un processus fils.
- execlp() : remplace le processus fils par le programme correspondant à la commande.
- waitpid() : permet au processus père d'attendre la fin du processus fils.

Nous avons également utilisé un tableau de caractères pour stocker la commande saisie.

Après chaque exécution, le shell revient au prompt afin de permettre à l'utilisateur de saisir une nouvelle commande.

Ci-dessous, une capture d'écran de l'exécution du code :

<img width="813" height="246" alt="image" src="https://github.com/user-attachments/assets/89024d5e-3ae3-4500-a2e6-de2b0c0b024e" />

## Question 3 – Gestion de la sortie du shell

Dans cette étape, nous avons ajouté deux possibilités pour quitter le mini-shell :

- La saisie de la commande exit.
- L'utilisation de Ctrl+D, qui provoque un retour de read() égal à 0 lorsque le terminal est en attente d'une saisie.

Pour reconnaître la commande exit, nous avons utilisé la fonction strncmp().

Lorsque l'une de ces deux conditions est détectée, le programme affiche un message d'au revoir puis quitte la boucle principale avec l'instruction break.

Le programme se termine ensuite avec return 0.

L'image suivante montre l'exécution code :

<img width="814" height="208" alt="image" src="https://github.com/user-attachments/assets/56cb875c-493f-4590-8c21-015edf283ba6" />

## Question 4 – Affichage du code de retour

L'objectif de cette question est d'afficher le résultat de l'exécution de la dernière commande.

Pour cela, nous avons utilisé waitpid() afin de récupérer le statut de terminaison du processus fils.

Nous avons ensuite utilisé deux macros :

- WIFEXITED(status) : permet de vérifier si le processus s'est terminé normalement.
- WEXITSTATUS(status) : permet de récupérer son code de retour.

Nous avons également utilisé :

- WIFSIGNALED(status) : permet de vérifier si le processus a été interrompu par un signal.
- WTERMSIG(status) : permet de récupérer le numéro du signal.

Enfin, snprintf() permet de convertir le résultat en chaîne de caractères, puis write() l'affiche dans le terminal.

*Exemples de résultats :*
- La commande ls renvoie généralement exit:0.
- La commande false renvoie exit:1.
- Une commande inconnue renvoie exit:127.

Ci-dessous, une capture d'écran de l'exécution du code:
 
  <img width="815" height="206" alt="image" src="https://github.com/user-attachments/assets/57a501c4-d907-43b3-82db-b549623bf2a8" />

## Question 5 – Mesure du temps d'exécution

L'objectif de cette question est de mesurer le temps d'exécution de chaque commande lancée par notre shell.

Pour réaliser cette mesure, nous avons utilisé la fonction clock_gettime() avec l'horloge CLOCK_MONOTONIC.

Nous avons effectué les étapes suivantes :

1. Déclarer deux variables de type struct timespec : start et end.
2. Enregistrer le temps de début avec clock_gettime(CLOCK_MONOTONIC, &start).
3. Attendre la fin du processus fils avec waitpid().
4. Enregistrer le temps de fin avec clock_gettime(CLOCK_MONOTONIC, &end).
5. Calculer la différence entre les deux instants pour obtenir la durée d'exécution en secondes.

Le calcul prend en compte les secondes (tv_sec) et les nanosecondes (tv_nsec).

Nous utilisons ensuite snprintf() pour afficher le code de retour de la commande ainsi que son temps d'exécution, avec trois chiffres après la virgule.

Ci-dessous, une capture d'écran de l'exécution du code:

<img width="815" height="206" alt="image" src="https://github.com/user-attachments/assets/cc9c33de-5d23-4c44-9072-d871d64dd29d" />
## Question 6 : Exécution des commandes avec arguments

### Objectif
L'objectif de cette question est de permettre au shell d'exécuter des commandes accompagnées d'arguments.

### Implémentation
Pour exécuter des commandes avec arguments, nous utilisons :

- `strtok()` : permet de séparer la commande et ses différents arguments.
- `execvp()` : permet d'exécuter la commande avec ses arguments.
- `fork()` : permet de créer un processus fils.
- `waitpid()` : permet au processus père d'attendre la fin du processus fils.

Les arguments sont stockés dans un tableau de chaînes de caractères appelé `args`.

### Test effectué

Nous avons testé le shell avec la commande suivante :

```bash
ls -l
```

La commande s'est exécutée correctement et a affiché la liste détaillée des fichiers et des dossiers du répertoire courant.
<img width="820" height="504" alt="image" src="https://github.com/user-attachments/assets/d7f939a3-e6a3-42b4-84c1-fba56f9700f0" />


### Résultat
Le shell peut maintenant exécuter des commandes avec arguments, contrairement aux questions précédentes où seules les commandes simples sans arguments étaient prises en charge.

## Question 7 : Redirection des entrées et des sorties

### Objectif

L'objectif de cette question est de permettre au shell de gérer les redirections des entrées et des sorties standard à l'aide des opérateurs `>` et `<`.

### Implémentation

Pour réaliser les redirections, nous utilisons les fonctions suivantes :

- `open()` : ouvre un fichier en lecture ou en écriture.
- `dup2()` : redirige l'entrée ou la sortie standard vers un fichier.
- `close()` : ferme le descripteur de fichier après la redirection.
- `execvp()` : exécute la commande après la mise en place des redirections.

Les redirections sont effectuées dans le processus fils, avant l'exécution de la commande.

### Tests effectués

**1. Redirection de la sortie avec `>`**

```bash
ls -l > essai.txt
```
<img width="716" height="490" alt="image" src="https://github.com/user-attachments/assets/bf5978b5-c977-40bd-b5ec-eb3dd384e277" />

Cette commande redirige le résultat de `ls -l` vers le fichier `essai.txt`.

Le fichier contient alors la liste détaillée des fichiers et des dossiers du répertoire courant.

**2. Redirection de l'entrée avec `<`**

```bash
wc -c < essai.txt

```
<img width="716" height="126" alt="image" src="https://github.com/user-attachments/assets/7826e143-9f7e-461f-aa0c-db0021bbedad" />


Cette commande utilise le fichier `essai.txt` comme entrée standard de `wc -c`.

Le résultat obtenu est :

```text
870
```

Cela signifie que le fichier contient 870 octets.

Nous avons également vérifié le contenu du fichier avec :

```bash
cat essai.txt
```

### Résultat

Le shell prend désormais en charge les redirections simples des entrées et des sorties standard.

Il est possible d'enregistrer le résultat d'une commande dans un fichier avec `>` et d'utiliser le contenu d'un fichier comme entrée d'une commande avec `<`.

## Conclusion

Les cinq premières questions nous ont permis de mettre en place les bases de notre mini-shell.

Nous avons appris à afficher des informations dans le terminal, à lire et exécuter des commandes simples grâce à la création de processus, ainsi qu'à gérer la sortie du programme avec la commande `exit` ou le raccourci Ctrl+D.

Nous avons ensuite ajouté l'affichage du code de retour des commandes exécutées, puis la mesure de leur temps d'exécution à l'aide de la fonction `clock_gettime()`.

Ces fonctionnalités constituent une base solide pour notre mini-shell et nous permettent d'aborder les prochaines étapes, qui consistent à gérer des commandes plus complexes, notamment avec des arguments, des redirections et des tubes.
