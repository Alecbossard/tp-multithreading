from multiprocessing import Queue


class QueueManager:
    def __init__(self):
        self.task_queue = Queue()
        self.result_queue = Queue()


class QueueClient:
    def __init__(self, manager):
        self.task_queue = manager.task_queue
        self.result_queue = manager.result_queue
