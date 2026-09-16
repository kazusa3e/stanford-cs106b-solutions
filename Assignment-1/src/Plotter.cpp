#include "Plotter.h"
#include <algorithm>
#include <cctype>
#include <istream>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <tuple>

struct PlotterState {
    double x {};
    double y {};
    bool isPenDown {};
    PenStyle style {1.0, "black"};

    auto moveTo(double nx, double ny) -> void {
        if (isPenDown) drawLine(x, y, nx, ny, style);
        x = nx; y = ny;
    }
};

struct PenUp {
    static constexpr std::string_view name = "penup";
    using Args = std::tuple<>;

    static auto execute(PlotterState &state) noexcept -> void {
        state.isPenDown = false;
    }
};

struct PenDown {
    static constexpr std::string_view name = "pendown";
    using Args = std::tuple<>;

    static auto execute(PlotterState &state) noexcept -> void {
        state.isPenDown = true;
    }
};

struct MoveAbs {
    static constexpr std::string_view name = "moveabs";
    using Args = std::tuple<double, double>;

    static auto execute(PlotterState &state, double x, double y) -> void {
        state.moveTo(x, y);
    }
};

struct MoveRel {
    static constexpr std::string_view name = "moverel";
    using Args = std::tuple<double, double>;

    static auto execute(PlotterState &state, double dx, double dy) -> void {
        state.moveTo(state.x + dx, state.y + dy);
    }
};

struct PenColor {
    static constexpr std::string_view name = "pencolor";
    using Args = std::tuple<std::string>;

    static auto execute(PlotterState &state, std::string color) noexcept -> void {
        state.style.color = color;
    }
};

struct PenWidth {
    static constexpr std::string_view name = "penwidth";
    using Args = std::tuple<double>;

    static auto execute(PlotterState &state, double w) noexcept -> void {
        state.style.width = w;
    }
};


template <typename Tuple>
auto readArgs(std::istream &is) -> std::optional<Tuple> {
    Tuple args {};
    bool hasError = false;
    std::apply([&](auto &... values) -> void {
        if (!(... && static_cast<bool>(is >> values))) {
            hasError = true;
        }
    }, args);
    return (hasError) ? std::nullopt : std::optional<Tuple> {args};
}

template <typename... Commands>
struct CommandSet {

    template <typename Command>
    static auto tryExecute(std::string_view name, std::istream &is, PlotterState &state) -> bool {
        if (name != Command::name) return false;
        const auto args = readArgs<typename Command::Args>(is);
        if (!args.has_value()) return false;
        std::apply([&](const auto &... values) -> void {
            Command::execute(state, values...);
        }, *args);
        return true;
    }

    static auto executeLine(const std::string &line, PlotterState &state) -> bool {
        std::istringstream iss {line};
        std::string name;
        if (!(iss >> name)) return false;

        std::transform(name.cbegin(), name.cend(), name.begin(), [](unsigned char ch) -> char {
            return static_cast<char>(std::tolower(ch));
        });

        const auto matched = (tryExecute<Commands>(name, iss, state) || ...);
        return matched;
    }
};

using PlotterCommands = CommandSet<PenUp, PenDown, MoveAbs, MoveRel, PenColor, PenWidth>;

void runPlotterScript(std::istream& input) {
    PlotterState state;
    for (std::string line; std::getline(input, line); ) {
        const auto res = PlotterCommands::executeLine(line, state);
        if (!res) throw std::runtime_error {"failed to execute: " + line};
    }
}
