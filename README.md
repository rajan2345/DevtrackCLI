# DevtrackCLI

`DevtrackCLI` is a lightweight C++ command-line tool that fetches a GitHub user's public event activity and prints a readable activity summary.

## Overview

The application:
- calls the GitHub Events API (`/users/{username}/events`) using `libcurl`
- parses the returned JSON payload with `nlohmann/json`
- formats common event types into human-friendly output

## Features

- Simple one-argument CLI interface
- Real-time fetch of public user activity from GitHub
- Friendly formatting for:
  - `PushEvent`
  - `CreateEvent`
  - `ForkEvent`
- Fallback formatting for other GitHub event types

## Tech Stack

- Language: C++ (C++11-compatible code style)
- Networking: `libcurl`
- JSON parsing: `nlohmann/json` (single-header library)

## Project Structure

```text
.
├── main.cpp         # CLI entry point
├── fetcher.*        # GitHub API request logic (libcurl)
├── parser.*         # JSON to internal Event model
├── formatter.*      # Event model to display strings
└── README.md
```

## Prerequisites

Install:
- a C++ compiler (`g++` or `clang++`)
- `libcurl` development package
- `nlohmann/json` header

Example packages (Debian/Ubuntu):

```bash
sudo apt-get update
sudo apt-get install -y g++ libcurl4-openssl-dev nlohmann-json3-dev
```

## Build

```bash
g++ -std=c++17 main.cpp fetcher.cpp parser.cpp formatter.cpp -lcurl -o DevtrackCLI
```

## Usage

```bash
./DevtrackCLI <github_username>
```

Example:

```bash
./DevtrackCLI torvalds
```

Sample output:

```text
User Activity:
- Pushed to torvalds/linux
- Created in torvalds/subsurface
- Forked someone/project
```

## How It Works

1. `main.cpp` validates the CLI argument (`username`).
2. `fetchUserActivity()` retrieves public events from GitHub.
3. `parseEvents()` extracts `type` and `repo.name` into an `Event` list.
4. `formatEvents()` converts each event into a readable line.
5. The CLI prints the formatted activity report.

## Current Limitations

- Only public activity is supported.
- No pagination support (GitHub may return partial recent activity only).
- No authentication token support (rate limits are stricter for unauthenticated requests).
- Invalid usernames or non-JSON responses can cause parsing failure.
- Error handling is minimal and currently focused on cURL transport errors.

## Roadmap Ideas

- Add robust HTTP status handling and JSON parse guards
- Support GitHub token authentication via environment variable
- Add pagination and `--limit` filtering
- Provide output modes (`text`, `json`)
- Add unit tests for parser/formatter modules
