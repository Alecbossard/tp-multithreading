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

## TP4 — Proxy HTTP et minion C++

Le boss Python envoie les tâches au manager du TP2. Le proxy Flask donne au minion C++ un accès HTTP aux deux files du manager sur `127.0.0.1:8000`. Le minion lit les tâches sur `/task_queue`, les résout avec Eigen et renvoie les résultats sur `/result_queue`. Le boss récupère les solutions du manager et vérifie `Ax = b`.

La classe C++ `Task` peut créer un système à partir de sa taille ou le reconstruire à partir du JSON du TP3.

### Utilisation

On compile le minion avec CMake 3.24 ou plus, Ninja et une chaîne de compilation compatible C++17. CMake télécharge CPR, nlohmann/json et Eigen à la première configuration.

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

On démarre les quatre programmes dans des terminaux séparés.

1. Manager Python avec `uv run python -m tp2.manager`.
2. Proxy HTTP avec `uv run --with flask python -m tp4.proxy`.
3. Minion C++ avec `./build/low_level`.
4. Boss Python avec `uv run python -m tp4.boss`.

Sous Windows, on lance `./build/low_level.exe`. Après la réception des résultats, on arrête le minion, le proxy et le manager avec `Ctrl+C`.

### Résultats

Le boss valide les dix solutions calculées par le minion C++.

![Exécution du TP4 avec le manager Python, le proxy, le minion C++ et le boss Python](tp4/resultat.gif)

### Performances

`./build/low_level --benchmark` compare la décomposition LU à pivot partiel (`partialPivLu`) et la décomposition QR de Householder (`householderQr`). Pour chaque taille, le programme utilise le même système et calcule le temps moyen de cinq résolutions par méthode. Le temps mesuré couvre uniquement le calcul (hors sérialisation JSON et HTTP).

| Méthode | Taille 300 | Taille 1000 |
| --- | --- | --- |
| Eigen `partialPivLu` (1 thread) | 1.26 ms | 35.42 ms |
| Eigen `householderQr` (1 thread) | 2.93 ms | 72.33 ms |
| Eigen `partialPivLu` (`-fopenmp`) | 6.79 ms | 25.74 ms |
| Eigen `householderQr` (`-fopenmp`) | 2.39 ms | 71.89 ms |
| NumPy `np.linalg.solve` (`OPENBLAS_NUM_THREADS=1`) | 0.58 ms | 12.94 ms |
| NumPy `np.linalg.solve` (OpenBLAS par défaut) | 14.81 ms | 28.98 ms |

- **LU vs QR** : `partialPivLu()` est environ deux fois plus rapide que `householderQr()` pour les deux tailles ($\sim \frac{2}{3}n^3$ opérations contre $\sim \frac{4}{3}n^3$), tout en restant valide (`(A * x).isApprox(b, 1e-8)`) sur des matrices bien conditionnées.
- **Multithreading** : pour `size = 300`, le surcoût de synchronisation des threads pénalise nettement Eigen avec OpenMP (6.79 ms contre 1.26 ms) et NumPy/OpenBLAS par défaut (14.81 ms contre 0.58 ms avec `OPENBLAS_NUM_THREADS=1`). À `size = 1000`, le parallélisme devient rentable pour `partialPivLu` (25.74 ms avec OpenMP contre 35.48 ms avec `OMP_NUM_THREADS=1`), alors que `householderQr` ne bénéficie pas d'OpenMP (~72 ms dans les deux cas).
- **C++ vs Python** : sur la chaîne complète (`uv run python -m tp4.boss` avec `size = 300`), le calcul côté minion Eigen dure environ `0.0012 s` par tâche. NumPy en mono-thread (`OPENBLAS_NUM_THREADS=1`) reste plus rapide grâce aux noyaux BLAS/LAPACK vectorisés d'OpenBLAS.
