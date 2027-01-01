# Access Log Analyzer

A small C++17 CLI tool that reads HTTP server logs, prints request/error stats, and flags IP bursts.

## What it does
- Parses log lines manually using `.find()` and `.substr()` instead of `std::regex`
- Counts total requests and HTTP status codes (`unordered_map`)
- Ranks the top 5 endpoints with 4xx/5xx errors
- Detects IPs making more than 10 requests in a 60-second window using a `std::deque` sliding window (fires one alert per burst)
- Times how long processing takes with `<chrono>`

## Build and run

```powershell
g++ -std=c++17 -O2 main.cpp -o main
.\main.exe Sample.log
```

## 1M-line test

`generate_log.cpp` creates a 1,000,000-line log file (`big_test.log`) with 20 inserted intentional bursts from `203.84.122.32`.

```powershell
g++ -std=c++17 -O2 generate_log.cpp -o generate_log
.\generate_log.exe
.\main.exe big_test.log
```

On my machine (compiled with `-O2`):
- 1,000,000 requests parsed in 6.79s (~147,320 lines/sec)
- Status codes: 200 (666,667), 401 (111,111), 404 (111,111), 500 (111,111)
- 25 burst alerts (20 injected from `203.84.122.32`, plus 5 from the baseline IPs crossing the threshold)

## Files
- `main.cpp` - log parser, stats, burst detector, timer
- `generate_log.cpp` - generates `big_test.log` for testing
- `Sample.log` - small sample file