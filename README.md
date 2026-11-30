# tp-multithreading

TP KUSR9AC3. Résolution de systèmes `Ax = b` avec NumPy et Eigen.

Les commandes se lancent à la racine du dépôt. `uv run python -m unittest` lance les tests des TP1 et TP3.

## TP1 — NumPy

`Task.work()` résout le système et mesure le temps de calcul. Le test vérifie que `A @ x` vaut `b` à la précision numérique près.

## TP2 — Multiprocessing

Lancer le manager, deux minions et le boss dans quatre terminaux, dans cet ordre.

```bash
uv run python -m tp2.manager
uv run python -m tp2.minion
uv run python -m tp2.minion
uv run python -m tp2.boss
```

Les deux minions ont traité cinq tâches chacun. Le boss a validé les dix résultats.

![Manager, deux minions Python et résultats du boss](tp2/resultat.png)

## TP3 — JSON

`to_json()` convertit une `Task` en JSON et `from_json()` la reconstruit. Le test vérifie avec `__eq__` que les données sont conservées. Le proxy du TP4 utilise ce format pour échanger avec le minion C++.

Pour lancer ce test, utiliser `uv run python -m unittest tp3.test_task_json`.

## TP4 — Minion C++

`Task` se construit à partir d’une taille ou du JSON reçu via le proxy. Compilation avec CMake 3.24+, Ninja et un compilateur C++17.

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Lancer ces quatre commandes dans des terminaux séparés. Sous Windows, utiliser `./build/low_level.exe`.

```bash
uv run python -m tp2.manager
uv run --with flask python -m tp4.proxy
./build/low_level
uv run python -m tp4.boss
```

Le boss a validé les dix solutions du minion C++.

![Exécution du manager, du proxy, du minion C++ et du boss](tp4/resultat.gif)

### Performances

Temps de résolution, hors JSON et HTTP.

| Méthode | Taille 300 | Taille 1000 |
| --- | --- | --- |
| NumPy, 1 thread | 0,58 ms | 12,94 ms |
| NumPy, OpenBLAS par défaut | 14,81 ms | 28,98 ms |
| Eigen LU, 1 thread | 1,26 ms | 35,42 ms |
| Eigen QR, 1 thread | 2,93 ms | 72,33 ms |
| Eigen LU, OpenMP | 6,79 ms | 25,74 ms |
| Eigen QR, OpenMP | 2,39 ms | 71,89 ms |

En mono-thread, LU est environ deux fois plus rapide que QR, et NumPy est le plus rapide. OpenMP accélère LU à la taille 1000 et le ralentit à la taille 300. Son effet sur QR est faible. Le nombre de threads des mesures OpenMP du tableau reste à préciser.

Pour refaire la mesure Eigen, lancer `./build/low_level --benchmark`. Avec GCC ou Clang et OpenMP, ajouter `-DCMAKE_CXX_FLAGS=-fopenmp` à la configuration CMake, recompiler, puis comparer `OMP_NUM_THREADS=1` et `OMP_NUM_THREADS=4`.

Pour NumPy, remplacer `n=300` par `n=1000` pour la deuxième taille. Pour mesurer le réglage par défaut, remplacer `OPENBLAS_NUM_THREADS=1` par `--unset=OPENBLAS_NUM_THREADS`.

```bash
cmake -E env OPENBLAS_NUM_THREADS=1 uv run python -m timeit -n 5 -r 1 -s "import numpy as np; n=300; rng=np.random.default_rng(42); a=rng.random((n,n))+n*np.eye(n); b=rng.random(n)" "np.linalg.solve(a,b)"
```
