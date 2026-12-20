#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

struct EndpointStats {
    std::size_t hits = 0;
    std::size_t errors = 0;
    double total_latency_ms = 0.0;
    double max_latency_ms = 0.0;
};

struct LogSummary {
    std::size_t total_lines = 0;
    std::size_t malformed_lines = 0;
    std::unordered_map<std::string, std::size_t> level_counts;
    std::unordered_map<int, std::size_t> status_counts;
    std::unordered_map<std::string, EndpointStats> endpoint_stats;
};

bool parse_log_line(const std::string& line,
                    std::string& level,
                    std::string& endpoint,
                    int& status,
                    double& latency_ms) {
    std::istringstream iss(line);
    std::string timestamp;
    if (!(iss >> timestamp >> level >> endpoint >> status >> latency_ms)) {
        return false;
    }
    return latency_ms >= 0.0;
}

LogSummary analyze_stream(std::istream& input) {
    LogSummary summary;
    std::string line;
    std::string level;
    std::string endpoint;
    int status = 0;
    double latency_ms = 0.0;

    while (std::getline(input, line)) {
        if (line.empty()) {
            continue;
        }
        ++summary.total_lines;

        if (!parse_log_line(line, level, endpoint, status, latency_ms)) {
            ++summary.malformed_lines;
            continue;
        }

        ++summary.level_counts[level];
        ++summary.status_counts[status];

        auto& stats = summary.endpoint_stats[endpoint];
        ++stats.hits;
        if (status >= 400) {
            ++stats.errors;
        }
        stats.total_latency_ms += latency_ms;
        if (latency_ms > stats.max_latency_ms) {
            stats.max_latency_ms = latency_ms;
        }
    }

    return summary;
}

void print_summary(const LogSummary& summary, std::ostream& out) {
    out << "=== Server Log Analysis Report ===\n";
    out << "Total lines processed: " << summary.total_lines << "\n";
    out << "Malformed lines:       " << summary.malformed_lines << "\n\n";

    out << "--- Log Levels ---\n";
    for (const auto& [lvl, count] : summary.level_counts) {
        out << "  " << std::setw(6) << std::left << lvl << ": " << count << "\n";
    }

    out << "\n--- HTTP Status Codes ---\n";
    std::vector<std::pair<int, std::size_t>> statuses(
        summary.status_counts.begin(), summary.status_counts.end());
    std::sort(statuses.begin(), statuses.end(),
              [](const auto& a, const auto& b) { return a.first < b.first; });
    for (const auto& [code, count] : statuses) {
        out << "  " << code << ": " << count << "\n";
    }

    out << "\n--- Top Endpoints (by hit count) ---\n";
    std::vector<std::pair<std::string, EndpointStats>> endpoints(
        summary.endpoint_stats.begin(), summary.endpoint_stats.end());
    std::sort(endpoints.begin(), endpoints.end(),
              [](const auto& a, const auto& b) {
                  return a.second.hits > b.second.hits;
              });

    const std::size_t limit = std::min<std::size_t>(5, endpoints.size());
    out << std::fixed << std::setprecision(2);
    for (std::size_t i = 0; i < limit; ++i) {
        const auto& [ep, st] = endpoints[i];
        const double avg = st.hits > 0 ? st.total_latency_ms / static_cast<double>(st.hits) : 0.0;
        out << "  " << (i + 1) << ". " << std::setw(20) << std::left << ep
            << " | Hits: " << st.hits
            << " | Errors: " << st.errors
            << " | Avg: " << avg << " ms"
            << " | Max: " << st.max_latency_ms << " ms\n";
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <path-to-log-file>\n";
        return 1;
    }

    const std::string_view filepath(argv[1]);
    std::ifstream file{std::string(filepath)};
    if (!file.is_open()) {
        std::cerr << "Error: Could not open log file: " << filepath << "\n";
        return 1;
    }

    const LogSummary summary = analyze_stream(file);
    print_summary(summary, std::cout);
    return 0;
}
