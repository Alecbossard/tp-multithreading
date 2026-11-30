from queue import Empty, Queue

from flask import Flask, abort, jsonify, request

app = Flask(__name__)
queues = {"task_queue": Queue(), "result_queue": Queue()}


@app.route("/<name>", methods=["GET", "POST"])
def exchange(name):
    if name not in queues:
        abort(404)
    queue = queues[name]
    if request.method == "POST":
        queue.put(request.get_json())
        return "", 204
    try:
        return jsonify(queue.get_nowait())
    except Empty:
        return jsonify(None)


if __name__ == "__main__":
    app.run(host="127.0.0.1", port=8000)
