#include <Eigen/Dense>
#include <chrono>
#include <cpr/cpr.h>
#include <iostream>
#include <nlohmann/json.hpp>
#include <stdexcept>
#include <string_view>
#include <thread>
#include <vector>

using Json = nlohmann::json;
using Clock = std::chrono::steady_clock;

class Task {
public:
    explicit Task(int size)
        : a(Eigen::MatrixXd::Random(size, size)),
          b(Eigen::VectorXd::Random(size)), x(Eigen::VectorXd::Zero(size)) {
        a.diagonal().array() += size;
    }

    explicit Task(const Json& data)
        : identifier(data.at("identifier").get<int>()),
          elapsed(data.at("time").get<double>()),
          a(data.at("size").get<int>(), data.at("size").get<int>()),
          b(a.rows()), x(a.rows()) {
        for (Eigen::Index i = 0; i < a.rows(); ++i) {
            for (Eigen::Index j = 0; j < a.cols(); ++j) {
                a(i, j) = data.at("a").at(i).at(j).get<double>();
            }
            b(i) = data.at("b").at(i).get<double>();
            x(i) = data.at("x").at(i).get<double>();
        }
    }

    void work(bool qr = false) {
        const auto start = Clock::now();
        if (qr) {
            x = a.householderQr().solve(b);
        } else {
            x = a.partialPivLu().solve(b);
        }
        elapsed = std::chrono::duration<double>(Clock::now() - start).count();
    }

    bool valid() const {
        return (a * x).isApprox(b, 1e-8);
    }

    Json to_json() const {
        std::vector<std::vector<double>> rows;
        for (Eigen::Index i = 0; i < a.rows(); ++i) {
            const Eigen::VectorXd row = a.row(i).transpose();
            rows.emplace_back(row.data(), row.data() + row.size());
        }
        return {
            {"identifier", identifier}, {"size", a.rows()}, {"a", rows},
            {"b", std::vector<double>(b.data(), b.data() + b.size())},
            {"x", std::vector<double>(x.data(), x.data() + x.size())},
            {"time", elapsed},
        };
    }

    int identifier = 0;
    double elapsed = 0;

private:
    Eigen::MatrixXd a;
    Eigen::VectorXd b;
    Eigen::VectorXd x;
};

void benchmark() {
    for (int size : {300, 1000}) {
        Task task(size);
        for (bool qr : {false, true}) {
            double total = 0;
            for (int trial = 0; trial < 5; ++trial) {
                task.work(qr);
                if (!task.valid()) {
                    throw std::runtime_error("Solution incorrecte");
                }
                total += task.elapsed;
            }
            std::cout << size << " " << (qr ? "QR" : "LU") << " "
                      << total * 1000 / 5 << " ms\n";
        }
    }
}

void run_minion() {
    std::cout << "Minion C++ pret." << std::endl;
    while (true) {
        const auto response = cpr::Get(
            cpr::Url{"http://127.0.0.1:8000/task_queue"}, cpr::Timeout{5000});
        if (response.status_code == 204) {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            continue;
        }
        if (response.status_code != 200) {
            throw std::runtime_error("Lecture impossible depuis le proxy");
        }
        Task task(Json::parse(response.text));
        task.work();
        const auto sent = cpr::Post(
            cpr::Url{"http://127.0.0.1:8000/result_queue"},
            cpr::Header{{"Content-Type", "application/json"}},
            cpr::Body{task.to_json().dump()}, cpr::Timeout{5000});
        if (sent.status_code != 204) {
            throw std::runtime_error("Envoi impossible vers le proxy");
        }
        std::cout << "Tache " << task.identifier << " calculee." << std::endl;
    }
}

int main(int argc, char** argv) {
    try {
        if (argc == 2 && std::string_view(argv[1]) == "--benchmark") {
            benchmark();
        } else {
            run_minion();
        }
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
