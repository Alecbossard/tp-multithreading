from multiprocessing import Process

from manager import QueueClient, QueueManager
from minion import Minion
from task import Task


class Boss(QueueClient):
    def __init__(self, manager, minion_count=2):
        super().__init__(manager)
        self.minion = Minion(manager)
        self.minion_count = minion_count

    def run(self, tasks):
        tasks = list(tasks)
        processes = [
            Process(target=self.minion.run) for _ in range(self.minion_count)
        ]
        for process in processes:
            process.start()

        for task in tasks:
            self.task_queue.put(task)

        # Chaque minion reçoit un signal d'arrêt après les tâches.
        for _ in processes:
            self.task_queue.put(None)

        results = [self.result_queue.get() for _ in tasks]
        for process in processes:
            process.join()
        return results


if __name__ == "__main__":
    boss = Boss(QueueManager())
    tasks = [Task(identifier=i, size=300) for i in range(4)]
    for result in boss.run(tasks):
        print(f"Tâche {result.identifier} terminée en {result.time:.4f} s")
