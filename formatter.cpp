#include "formatter.h"

std::vector<std::string> formatEvents(const std::vector<Event>& events) {
    std::vector<std::string> output;

    for (const auto& e : events) {
        std::string line;

        if (e.type == "ForkEvent") {
            line = "Forked " + e.repo;
        }
        else if (e.type == "CreateEvent") {
            line = "Created in " + e.repo;
        }
        else if (e.type == "PushEvent") {
            line = "Pushed to " + e.repo;
        }
        else {
            line = e.type + " -> " + e.repo;
        }

        output.push_back(line);
    }

    return output;
}