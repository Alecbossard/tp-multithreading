from .manager import QueueClient


class Minion(QueueClient):
    def run(self):
        task_queue = self.get_task_queue()
        result_queue = self.get_result_queue()
        while True:
            self.task = task_queue.get()
            self.task.work()
            result_queue.put(self.task)
            print(f"Tâche {self.task.identifier} calculée.", flush=True)


if __name__ == "__main__":
    minion = Minion()
    print("Minion prêt.", flush=True)
    try:
        minion.run()
    except KeyboardInterrupt:
        pass
