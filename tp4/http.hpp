#pragma once

#include <chrono>
#include <cpr/cpr.h>
#include <nlohmann/json.hpp>
#include <stdexcept>
#include <string>
#include <thread>

using Json = nlohmann::json;

inline constexpr char proxy_url[] = "http://127.0.0.1:8000";
inline constexpr char task_queue[] = "/task_queue";
inline constexpr char result_queue[] = "/result_queue";

inline void send(const std::string& queue, const Json& data) {
    const auto response = cpr::Post(
        cpr::Url{proxy_url + queue},
        cpr::Header{{"Content-Type", "application/json"}},
        cpr::Body{data.dump()},
        cpr::Timeout{5000}
    );
    if (response.status_code != 204) {
        throw std::runtime_error("Envoi impossible vers " + queue);
    }
}

inline Json receive(const std::string& queue) {
    while (true) {
        const auto response = cpr::Get(cpr::Url{proxy_url + queue}, cpr::Timeout{5000});
        if (response.status_code != 200) {
            throw std::runtime_error("Lecture impossible depuis " + queue);
        }
        auto data = Json::parse(response.text);
        if (!data.is_null()) {
            return data;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}
