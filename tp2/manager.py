from multiprocessing.managers import BaseManager
from queue import Queue

ADDRESS = ("127.0.0.1", 50000)
AUTHKEY = b"tp2"


class QueueManager(BaseManager):
    task_queue = Queue()
    result_queue = Queue()


QueueManager.register("get_task_queue", callable=lambda: QueueManager.task_queue)
QueueManager.register("get_result_queue", callable=lambda: QueueManager.result_queue)


class QueueClient:
    def __init__(self):
        manager = QueueManager(address=ADDRESS, authkey=AUTHKEY)
        manager.connect()
        self.task_queue = manager.get_task_queue()
        self.result_queue = manager.get_result_queue()

    def get_task_queue(self):
        return self.task_queue

    def get_result_queue(self):
        return self.result_queue


if __name__ == "__main__":
    manager = QueueManager(address=ADDRESS, authkey=AUTHKEY)
    server = manager.get_server()
    print("Manager prêt.", flush=True)
    server.serve_forever()
