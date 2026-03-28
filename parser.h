#pragma once
#include <string>
#include <vector>

struct Event {
    std::string type;
    std::string repo;
};

std::vector<Event> parseEvents(const std::string& jsonData);