#include "http.hpp"

#include <Eigen/Dense>
#include <iostream>
#include <vector>

void work(Json& task) {
    const int size = task.at("size").get<int>();
    if (size <= 0) {
        throw std::runtime_error("Taille de tache invalide");
    }
    Eigen::MatrixXd a(size, size);
    Eigen::VectorXd b(size);
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            a(i, j) = task.at("a").at(i).at(j).get<double>();
        }
        b(i) = task.at("b").at(i).get<double>();
    }

    const auto start = std::chrono::steady_clock::now();
    const Eigen::VectorXd x = a.partialPivLu().solve(b);
    const std::chrono::duration<double> elapsed = std::chrono::steady_clock::now() - start;
    task["x"] = std::vector<double>(x.data(), x.data() + x.size());
    task["time"] = elapsed.count();
}

int main() {
    try {
        std::cout << "Minion pret." << std::endl;
        while (true) {
            auto task = receive(task_queue);
            work(task);
            send(result_queue, task);
            std::cout << "Tache " << task.at("identifier") << " calculee." << std::endl;
        }
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
