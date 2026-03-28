#include <iostream>
#include "fetcher.h"
#include "parser.h"
#include "formatter.h"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "Usage: ./DevtrackCLI <username>" << std::endl;
        return 1;
    }

    std::string username = argv[1];

    std::string data = fetchUserActivity(username);

    auto events = parseEvents(data);
    auto formatted = formatEvents(events);

    std::cout << "\nUser Activity:\n";

    for (auto& line : formatted) {
        std::cout << "- " << line << std::endl;
    }

    return 0;
}
