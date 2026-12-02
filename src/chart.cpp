#include "chart.hpp"
#include "analysis.hpp"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <locale>
#include <ostream>
#include <sstream>
#include <string>
#include <string_view>

namespace steam {
namespace {

std::string grouped(std::uint64_t number) {
    auto digits = std::to_string(number);
    for (auto position = digits.size(); position > 3;) {
        position -= 3;
        digits.insert(position, 1, '.');
    }
    return digits;
}

std::string decimal(double value, bool signed_value = false) {
    std::ostringstream number;
    number.imbue(std::locale::classic());
    if (signed_value && std::abs(value) < 0.05) {
        value = 0;
    }
    if (signed_value && value != 0) {
        number << std::showpos;
    }
    number << std::fixed << std::setprecision(1) << value;
    auto label = number.str();
    std::replace(label.begin(), label.end(), '.', ',');
    if (label.front() == '-') {
        label.replace(0, 1, "−");
    }
    return label;
}

void text(std::ostream& out, double x, double y, std::string_view style,
          std::string_view label) {
    out << "<text x=\"" << x << "\" y=\"" << y << "\" class=\"" << style << "\">";
    for (const char ch : label) {
        if (ch == '&') {
            out << "&amp;";
        } else if (ch == '<') {
            out << "&lt;";
        } else {
            out << ch;
        }
    }
    out << "</text>\n";
}

void line(std::ostream& out, double x1, double y1, double x2, double y2,
          std::string_view style) {
    out << "<line x1=\"" << x1 << "\" y1=\"" << y1 << "\" x2=\"" << x2
        << "\" y2=\"" << y2 << "\" class=\"" << style << "\"/>\n";
}

void circle(std::ostream& out, double x, double y) {
    out << "<circle cx=\"" << x << "\" cy=\"" << y << "\" r=\"5.5\" class=\"game marker\"/>\n";
}

void diamond(std::ostream& out, double x, double y) {
    out << "<path d=\"M " << x << ' ' << y - 7 << " l 7 7 -7 7 -7 -7 Z\""
        << " class=\"review marker\"/>\n";
}

}  // namespace

void write_chart(std::ostream& out, const Analysis& analysis) {
    constexpr int plot_left = 305;
    constexpr int plot_right = 795;
    constexpr int row_top = 252;
    constexpr int row_height = 59;
    constexpr int plot_bottom = row_top + row_height * 5;
    constexpr int gap_x = 881;
    constexpr int games_x = 1011;
    constexpr int reviews_x = 1131;

    const PriceBand* largest_gap = nullptr;
    double max_gap = 0;
    double min_rate = 60;
    for (const auto& band : analysis.bands) {
        if (band.games == 0) {
            continue;
        }
        const auto per_game = band.approval_per_game();
        const auto per_review = band.approval_per_review();
        min_rate = std::min({min_rate, per_game, per_review});
        const auto gap = std::abs(per_review - per_game);
        if (gap > max_gap) {
            max_gap = gap;
            largest_gap = &band;
        }
    }
    const auto axis_min = static_cast<int>(std::floor(min_rate / 10)) * 10;
    const auto scale = [axis_min](double rate) {
        return plot_left + (rate - axis_min) * (plot_right - plot_left) / (100 - axis_min);
    };

    out << R"svg(<?xml version="1.0" encoding="UTF-8"?>
<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 1200 690" width="1200" height="690"
     role="img" aria-labelledby="title description" xml:lang="pt-BR">
<title id="title">Quanto muda a aprovação na Steam quando cada avaliação tem o mesmo peso?</title>
<desc id="description">Gráfico de pontos ligados em cinco faixas de preço em libras. Círculos mostram
a média das taxas de aprovação dos jogos. Losangos mostram a proporção de avaliações positivas
entre todas as avaliações de cada faixa. À direita estão a diferença e os totais.</desc>
<style>
  text { font-family: 'DejaVu Sans', Arial, sans-serif; fill: #152638; }
  .eyebrow { fill: #006452; font-size: 14px; font-weight: bold; letter-spacing: 2px; }
  .title { font-size: 42px; font-weight: bold; letter-spacing: -1px; }
  .subtitle { font-size: 18px; fill: #40566b; }
  .legend { font-size: 15px; font-weight: bold; }
  .legend-note { font-size: 14px; fill: #40566b; }
  .heading { font-size: 14px; font-weight: bold; fill: #40566b; }
  .band { font-size: 16px; font-weight: bold; }
  .value { font-size: 13px; font-weight: bold; }
  .count { font-size: 16px; }
  .axis, .note { font-size: 13px; fill: #40566b; }
  .middle { text-anchor: middle; }
  .end { text-anchor: end; }
  .game { fill: #214e8f; }
  .review { fill: #9b420c; }
  .marker { stroke: white; stroke-width: 1.25; }
  .grid { stroke: #dae3ec; }
  .rule { stroke: #d2dde7; }
  .range { stroke: #7d8ea0; stroke-width: 3; stroke-linecap: round; }
  .gap { fill: #164c40; font-size: 16px; font-weight: bold; }
</style>
<rect width="1200" height="690" fill="#f1f5fa"/>
<rect x="48" y="28" width="24" height="4" rx="2" fill="#007561"/>
<rect x="48" y="190" width="1104" height="415" rx="15" fill="white" stroke="#d2dde7"/>
)svg";
    text(out, 82, 35, "eyebrow", "STEAM  /  MAIO DE 2019");
    text(out, 48, 87, "title", "O peso das avaliações na aprovação dos jogos");
    text(out, 48, 121, "subtitle", "Duas formas de medir aprovação por faixa de preço  •  "
        + grouped(analysis.games) + " jogos  •  " + grouped(analysis.reviews) + " avaliações");

    circle(out, 55, 158);
    text(out, 69, 163, "legend game", "Por jogo");
    text(out, 146, 163, "legend-note", "Média das taxas de aprovação dos jogos");
    diamond(out, 515, 158);
    text(out, 530, 163, "legend review", "Por avaliação");
    text(out, 651, 163, "legend-note", "Percentual positivo no total de avaliações");

    text(out, 72, 229, "heading", "PREÇO REGISTRADO");
    text(out, plot_left, 229, "heading", "APROVAÇÃO (%)");
    text(out, gap_x, 229, "heading middle", "DIF. (p.p.)");
    text(out, games_x, 229, "heading end", "JOGOS");
    text(out, reviews_x, 229, "heading end", "AVALIAÇÕES");

    if (largest_gap != nullptr) {
        const auto index = largest_gap - analysis.bands.data();
        const auto y = row_top + index * row_height;
        out << "<rect x=\"61\" y=\"" << y + 2
            << "\" width=\"1078\" height=\"55\" rx=\"8\" fill=\"#e7f5ef\"/>\n";
    }
    for (int tick = axis_min; tick <= 100; tick += 10) {
        const auto x = scale(tick);
        line(out, x, row_top, x, plot_bottom, "grid");
        text(out, x, 578, "axis middle", std::to_string(tick));
    }
    for (std::size_t index = 0; index < analysis.bands.size(); ++index) {
        const auto& band = analysis.bands[index];
        const auto y = row_top + static_cast<int>(index) * row_height;
        const auto center = y + row_height / 2;
        line(out, 72, y, reviews_x, y, "rule");
        text(out, 72, center + 5, "band", band.label);
        text(out, games_x, center + 5, "count end", grouped(band.games));
        text(out, reviews_x, center + 5, "count end", grouped(band.reviews));
        if (band.games == 0) {
            text(out, (plot_left + plot_right) / 2, center + 5, "axis middle", "Sem dados");
            text(out, gap_x, center + 5, "count middle", "—");
            continue;
        }
        const auto per_game = band.approval_per_game();
        const auto per_review = band.approval_per_review();
        const auto game_x = scale(per_game);
        const auto review_x = scale(per_review);
        // Mantém os símbolos distinguíveis mesmo quando as taxas coincidem.
        line(out, game_x, center - 7, review_x, center + 7, "range");
        circle(out, game_x, center - 7);
        diamond(out, review_x, center + 7);
        text(out, game_x, center - 17, "value middle game", decimal(per_game));
        text(out, review_x, center + 26, "value middle review", decimal(per_review));
        text(out, gap_x, center + 5, "gap middle", decimal(per_review - per_game, true));
    }
    line(out, 72, plot_bottom, reviews_x, plot_bottom, "rule");

    std::string difference_note = "Dif. = taxa por avaliação − taxa por jogo, em pontos percentuais.";
    if (largest_gap != nullptr) {
        difference_note += " A faixa sombreada tem a maior diferença em valor absoluto.";
    }
    text(out, 48, 631, "note", difference_note);
    text(out, 48, 657, "note", "Fonte: Steam Store Games (Nik Davis; Steam e SteamSpy). Valores em GBP. "
         + grouped(analysis.unrated) + " jogos sem avaliações excluídos.");
    out << "</svg>\n";
}

}  // namespace steam
