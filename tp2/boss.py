import numpy as np

from tp1.task import Task

from .manager import QueueClient


class Boss(QueueClient):
    def run(self, tasks):
        self.tasks = list(tasks)
        pending = {task.identifier: task for task in self.tasks}
        if len(pending) != len(self.tasks):
            raise ValueError("Les identifiants des tâches doivent être uniques.")

        task_queue = self.get_task_queue()
        result_queue = self.get_result_queue()
        for task in self.tasks:
            task_queue.put(task)

        results = []
        for _ in self.tasks:
            result = result_queue.get()
            task = pending.pop(result.identifier)
            np.testing.assert_allclose(
                task.a @ result.x,
                task.b,
                rtol=1e-7,
                atol=1e-10,
                err_msg=f"Résultat incorrect pour la tâche {result.identifier}",
            )
            results.append(result)
        return results


def main(task_type=Task):
    boss = Boss()
    tasks = [task_type(identifier=i, size=300) for i in range(10)]
    results = boss.run(tasks)
    for result in results:
        print(f"Tâche {result.identifier} terminée en {result.time:.4f} s")
    print(f"{len(results)} résultats vérifiés.")


if __name__ == "__main__":
    main()
