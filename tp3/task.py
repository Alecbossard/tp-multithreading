import json

import numpy as np

from tp1.task import Task as BaseTask


class Task(BaseTask):
    def to_json(self) -> str:
        return json.dumps(
            {
                "identifier": self.identifier,
                "size": int(self.size),
                "a": self.a.tolist(),
                "b": self.b.tolist(),
                "x": self.x.tolist(),
                "time": self.time,
            }
        )

    @staticmethod
    def from_json(text: str) -> "Task":
        data = json.loads(text)
        task = Task.__new__(Task)
        task.identifier = data["identifier"]
        task.size = data["size"]
        task.a = np.array(data["a"], dtype=float)
        task.b = np.array(data["b"], dtype=float)
        task.x = np.array(data["x"], dtype=float)
        task.time = data["time"]
        return task

    def __eq__(self, other: "Task") -> bool:
        if not isinstance(other, Task):
            return NotImplemented
        return (
            self.identifier == other.identifier
            and self.size == other.size
            and np.array_equal(self.a, other.a)
            and np.array_equal(self.b, other.b)
            and np.array_equal(self.x, other.x)
            and self.time == other.time
        )
