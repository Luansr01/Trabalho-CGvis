#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <iosfwd>
#include <string_view>

namespace steam {

struct PriceBand {
    std::string_view label;
    std::size_t games = 0;
    std::uint64_t reviews = 0;
    std::uint64_t positive = 0;
    long double sum_of_game_rates = 0;

    [[nodiscard]] double approval_per_game() const;
    [[nodiscard]] double approval_per_review() const;
};

struct Analysis {
    std::array<PriceBand, 5> bands{{
        {"£0"}, {"Mais de £0 a < £5"}, {"£5 a < £15"},
        {"£15 a < £30"}, {"£30 ou mais"},
    }};
    std::size_t games = 0;
    std::size_t unrated = 0;
    std::uint64_t reviews = 0;
};

[[nodiscard]] Analysis analyze(std::istream& csv);

}  // namespace steam
