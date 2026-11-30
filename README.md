# TP2 — Boss et minions en Python

Le boss distribue dix systèmes linéaires à deux minions via les files partagées par le gestionnaire. Les minions calculent les solutions avec NumPy.

Depuis la racine du projet, on lance `uv run python -m unittest`, puis on ouvre quatre terminaux dans ce dossier.

1. On démarre le gestionnaire des deux files avec `uv run ./manager.py`.
2. On lance `uv run ./minion.py` dans chacun des deux terminaux suivants.
3. On lance `uv run ./boss.py` dans le dernier terminal.

Une fois les résultats affichés, on arrête les minions et le gestionnaire avec `Ctrl+C`.

Les deux minions se partagent les dix tâches. Pour chaque résultat, le boss vérifie que la solution satisfait `Ax = b` avec les données qu’il a envoyées.

![Manager, deux minions et boss après la vérification des dix résultats du TP2](tp2-terminaux.png)
