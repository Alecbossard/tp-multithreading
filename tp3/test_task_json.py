import unittest

from .task import Task


class TestTaskJSON(unittest.TestCase):
    def test_json(self):
        task = Task(identifier=1, size=10)
        task.work()
        restored = Task.from_json(task.to_json())
        self.assertEqual(task, restored)
        self.assertIsNot(task, restored)
