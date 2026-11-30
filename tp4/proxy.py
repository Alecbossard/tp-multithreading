from queue import Empty

from flask import Flask, Response, request

from tp2.manager import QueueClient
from tp3.task import Task


def create_app(client):
    app = Flask(__name__)
    task_queue = client.get_task_queue()
    result_queue = client.get_result_queue()

    @app.get("/task_queue")
    def get_task():
        try:
            task = task_queue.get_nowait()
        except Empty:
            return "", 204
        return Response(task.to_json(), mimetype="application/json")

    @app.post("/result_queue")
    def put_result():
        result_queue.put(Task.from_json(request.get_data(as_text=True)))
        return "", 204

    return app


if __name__ == "__main__":
    create_app(QueueClient()).run(host="127.0.0.1", port=8000)
