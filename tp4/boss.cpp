#include "http.hpp"

#include <iostream>
#include <random>
#include <vector>

Json make_task(int identifier, int size, std::mt19937& generator) {
    std::uniform_real_distribution<double> random(0.0, 1.0);
    std::vector<std::vector<double>> a(size, std::vector<double>(size));
    std::vector<double> b(size);
    for (int i = 0; i < size; ++i) {
        for (auto& value : a[i]) {
            value = random(generator);
        }
        a[i][i] += size;
        b[i] = random(generator);
    }

    return {
        {"identifier", identifier},
        {"size", size},
        {"a", a},
        {"b", b},
        {"x", std::vector<double>(size, 0.0)},
        {"time", 0.0},
    };
}

int main() {
    try {
        constexpr int count = 4;
        std::mt19937 generator(42);
        for (int i = 0; i < count; ++i) {
            send(task_queue, make_task(i, 100, generator));
        }
        for (int i = 0; i < count; ++i) {
            const auto result = receive(result_queue);
            std::cout << "Tache " << result.at("identifier")
                      << " terminee en " << result.at("time").get<double>()
                      << " s" << std::endl;
        }
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
