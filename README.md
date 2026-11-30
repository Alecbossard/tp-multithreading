# tp-multithreading

TP du cours KUSR9AC3 à l’UPSSITECH. On part d’un calcul de résolution de système linéaire `Ax = b` avec NumPy, puis on répartit les calculs entre plusieurs processus. Le JSON permet ensuite d’échanger des tâches entre Python et C++.

Les commandes se lancent depuis la racine du dépôt.

## TP1 — Résolution avec NumPy

`Task` crée un système linéaire aléatoire. Sa méthode `work()` calcule la solution et mesure le temps de résolution.

### Utilisation

```bash
uv run python -m unittest tp1.test_task
```

### Résultats

Le test passe. Pour le système de taille 10 utilisé dans le test, le produit `A @ x` correspond à `b` à la précision numérique près.

## TP2 — Boss et minions en Python

Le `QueueManager` utilise `BaseManager` pour partager deux files. Le boss envoie les systèmes dans `task_queue`. Les minions les résolvent avec NumPy et déposent les solutions dans `result_queue`.

### Utilisation

On vérifie d’abord le projet avec `uv run python -m unittest`, puis on lance les commandes dans quatre terminaux.

1. On démarre le gestionnaire des deux files avec `uv run python -m tp2.manager`.
2. On lance `uv run python -m tp2.minion` dans chacun des deux terminaux suivants.
3. On lance `uv run python -m tp2.boss` dans le dernier terminal.

Une fois les résultats affichés, on arrête les minions et le gestionnaire avec `Ctrl+C`.

### Résultats

Sur la capture, chaque minion traite cinq tâches. Le boss a reçu et validé les dix solutions en vérifiant `Ax = b` avec les données d’origine.

![Manager, deux minions et boss après la vérification des dix résultats du TP2](tp2/resultat.png)

## TP3 — Sérialisation JSON

Le TP3 reprend la classe `Task` du TP1. On utilise `to_json()` pour exporter une tâche, `Task.from_json()` pour la reconstruire et `__eq__()` pour vérifier que les deux objets ont les mêmes données.

### Utilisation

```bash
uv run python -m unittest tp3.test_task_json
```

### Résultats

Le test passe. La tâche reconstruite conserve l’identifiant, la taille, la matrice `A`, le vecteur `b`, la solution `x` et le temps de calcul.

## TP4 — Proxy HTTP et clients C++

Le proxy Flask expose les deux files sur `127.0.0.1:8000`. Le boss C++ dépose les systèmes sur `/task_queue` et lit les solutions sur `/result_queue`. Le minion récupère les tâches, les résout avec Eigen et renvoie les solutions en JSON.

### Utilisation

On installe Flask et on compile les clients avec CMake 3.24 ou plus, Ninja et une chaîne de compilation compatible C++17. CMake télécharge CPR, nlohmann/json et Eigen à la première configuration.

```bash
python -m pip install flask
cmake -S tp4 -B tp4/build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build tp4/build
```

On démarre les trois programmes dans des terminaux séparés.

1. Proxy HTTP avec `python tp4/proxy.py`.
2. Minion avec `./tp4/build/minion`.
3. Boss avec `./tp4/build/boss`.

Sous Windows, on ajoute `.exe` aux noms des exécutables. On arrête le minion et le proxy avec `Ctrl+C` après la réception des résultats.

### Résultats

Le GIF montre le démarrage du proxy, puis du minion et du boss. Le minion traite les quatre tâches et le boss affiche leur temps de calcul.

![Exécution du TP4 dans trois terminaux avec le proxy Flask, le minion et le boss](tp4/resultat.gif)

On a aussi envoyé une tâche Python au minion C++ et vérifié avec NumPy que la solution renvoyée satisfait `Ax = b`.
