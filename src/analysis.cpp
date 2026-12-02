#include "analysis.hpp"

#include <algorithm>
#include <charconv>
#include <istream>
#include <limits>
#include <stdexcept>
#include <string>
#include <unordered_set>
#include <vector>

namespace steam {
namespace {

class CsvReader {
public:
    explicit CsvReader(std::istream& input) : input_(input) {}

    bool next(std::vector<std::string>& row) {
        enum class State { start, plain, quoted, closed };
        State state = State::start;
        row.assign(1, {});

        for (int ch; (ch = input_.get()) != std::char_traits<char>::eof();) {
            if (state == State::quoted) {
                if (ch == '"') {
                    state = State::closed;
                } else {
                    row.back() += static_cast<char>(ch);
                }
                continue;
            }

            if (ch == ',') {
                row.emplace_back();
                state = State::start;
            } else if (ch == '\n' || ch == '\r') {
                if (ch == '\r' && input_.peek() == '\n') {
                    input_.get();
                }
                return true;
            } else if (ch == '"' && state == State::closed) {
                row.back() += '"';
                state = State::quoted;
            } else if (ch == '"' && state == State::start) {
                state = State::quoted;
            } else if (ch == '"' || state == State::closed) {
                throw std::runtime_error("aspas inválidas no CSV");
            } else {
                row.back() += static_cast<char>(ch);
                state = State::plain;
            }
        }

        if (!input_.eof() || input_.bad()) {
            throw std::runtime_error("falha na leitura do CSV");
        }
        if (state == State::quoted) {
            throw std::runtime_error("campo entre aspas sem fechamento");
        }
        return state != State::start || row.size() > 1;
    }

private:
    std::istream& input_;
};

std::size_t column_index(const std::vector<std::string>& header, std::string_view name) {
    const auto position = std::find(header.begin(), header.end(), name);
    if (position == header.end() || std::find(position + 1, header.end(), name) != header.end()) {
        throw std::runtime_error("esperada uma única coluna '" + std::string(name) + "'");
    }
    return static_cast<std::size_t>(position - header.begin());
}

std::uint64_t parse_unsigned(std::string_view value, std::string_view column) {
    std::uint64_t number = 0;
    const auto end = value.data() + value.size();
    const auto [position, error] = std::from_chars(value.data(), end, number);
    if (error != std::errc{} || position != end) {
        throw std::runtime_error("valor inválido na coluna '" + std::string(column) + "'");
    }
    return number;
}

std::uint64_t price_in_pence(std::string_view value) {
    const auto point = value.find('.');
    const auto pounds = parse_unsigned(value.substr(0, point), "price");
    std::uint64_t pence = 0;
    if (point != std::string_view::npos) {
        const auto fraction = value.substr(point + 1);
        if (fraction.empty() || fraction.size() > 2) {
            throw std::runtime_error("esperadas uma ou duas casas decimais em 'price'");
        }
        pence = parse_unsigned(fraction, "price");
        if (fraction.size() == 1) {
            pence *= 10;
        }
    }
    if (pounds > (std::numeric_limits<std::uint64_t>::max() - pence) / 100) {
        throw std::runtime_error("preço fora do intervalo suportado");
    }
    return pounds * 100 + pence;
}

std::size_t band_index(std::uint64_t pence) {
    constexpr std::array<std::uint64_t, 4> upper_bounds{1, 500, 1500, 3000};
    const auto band = std::upper_bound(upper_bounds.begin(), upper_bounds.end(), pence);
    return static_cast<std::size_t>(band - upper_bounds.begin());
}

std::uint64_t add_reviews(std::uint64_t left, std::uint64_t right) {
    if (right > std::numeric_limits<std::uint64_t>::max() - left) {
        throw std::runtime_error("total de avaliações fora do intervalo suportado");
    }
    return left + right;
}

}  // namespace

double PriceBand::approval_per_game() const {
    return static_cast<double>(100 * sum_of_game_rates / games);
}

double PriceBand::approval_per_review() const {
    return static_cast<double>(100.0L * positive / reviews);
}

Analysis analyze(std::istream& csv) {
    // Aceita CSV UTF-8 com BOM, inclusive se o primeiro campo estiver entre aspas.
    if (csv.peek() == 0xef) {
        csv.get();
        if (csv.get() != 0xbb || csv.get() != 0xbf) {
            throw std::runtime_error("BOM UTF-8 inválido");
        }
    }
    CsvReader reader(csv);
    std::vector<std::string> row;
    if (!reader.next(row)) {
        throw std::runtime_error("CSV vazio");
    }

    const auto fields = row.size();
    const auto appid = column_index(row, "appid");
    const auto price = column_index(row, "price");
    const auto positive = column_index(row, "positive_ratings");
    const auto negative = column_index(row, "negative_ratings");

    Analysis result;
    std::unordered_set<std::uint64_t> seen;
    for (std::size_t record = 2;; ++record) {
        try {
            if (!reader.next(row)) {
                break;
            }
            if (row.size() == 1 && row.front().empty()) {
                continue;
            }
            if (row.size() != fields) {
                throw std::runtime_error("número de campos diferente do cabeçalho");
            }
            const auto id = parse_unsigned(row[appid], "appid");
            if (!seen.insert(id).second) {
                throw std::runtime_error("appid duplicado: " + row[appid]);
            }
            auto& band = result.bands[band_index(price_in_pence(row[price]))];
            const auto likes = parse_unsigned(row[positive], "positive_ratings");
            const auto dislikes = parse_unsigned(row[negative], "negative_ratings");
            const auto reviews = add_reviews(likes, dislikes);
            if (reviews == 0) {
                ++result.unrated;
                continue;
            }

            result.reviews = add_reviews(result.reviews, reviews);
            band.reviews += reviews;
            band.positive += likes;
            band.sum_of_game_rates += static_cast<long double>(likes) / reviews;
            ++band.games;
            ++result.games;
        } catch (const std::runtime_error& error) {
            throw std::runtime_error("registro " + std::to_string(record) + ": " + error.what());
        }
    }
    if (result.games == 0) {
        throw std::runtime_error("nenhum jogo com avaliações");
    }
    return result;
}

}  // namespace steam
