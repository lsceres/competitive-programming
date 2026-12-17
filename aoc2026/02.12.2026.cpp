#include <fstream>
#include <sstream>
#include <algorithm>
#include <string>
#include <iostream>
using namespace std;

typedef long long ll;

std::string read_file_sstream(const std::string& path)
{
    std::ifstream in(path, std::ios::binary);
    if (!in) {
        return {};
    }
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

int main()
{
    string input = read_file_sstream("./inputs/02.12.2026.in");

    std::string waypoints = "roygbv";

    auto get_waypoint = [&waypoints](ll i) {
        return waypoints[i % waypoints.size()];
    };

    auto it = input.begin();
    for (char target : std::string("rvbgyo")) {
        it = std::partition(it, input.end(),
                            [target](char c) { return c == target; });
    }

    ll result = 0;
    for (auto command : input) {
        if (!isalpha(command)) {
            continue;
        }
        do {
            result++;
        } while (get_waypoint(result) != command);
    }

    cout << result << "\n";
}
