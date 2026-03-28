#include "parser.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;

std::vector<Event> parseEvents(const std::string& jsonData) {
    std::vector<Event> events;

    auto data = json::parse(jsonData);

    for (auto& item : data) {
        Event e;

        if (item.contains("type") && item["type"].is_string()) {
            e.type = item["type"].get<std::string>();
        }

        if (item.contains("repo") && item["repo"].is_object()) {
            if (item["repo"].contains("name") && item["repo"]["name"].is_string()) {
                e.repo = item["repo"]["name"].get<std::string>();
            }
        }

        events.push_back(e);
    }

    return events;
}