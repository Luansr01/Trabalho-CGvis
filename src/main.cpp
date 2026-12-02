#include "analysis.hpp"
#include "chart.hpp"

#include <exception>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <locale>
#include <stdexcept>
#include <string>
#include <string_view>

int main(int argc, char* argv[]) {
    constexpr std::string_view usage = "Uso: steam_aprovacao <entrada.csv> <saída.svg>\n";
    if (argc == 2 && std::string_view(argv[1]) == "--help") {
        std::cout << usage;
        return 0;
    }
    if (argc != 3) {
        std::cerr << usage;
        return 2;
    }

    try {
        const std::filesystem::path input_path = argv[1];
        const std::filesystem::path output_path = argv[2];
        std::ifstream input(input_path, std::ios::binary);
        if (!input) {
            throw std::runtime_error("não foi possível abrir " + input_path.string());
        }
        if (std::filesystem::exists(output_path)
            && std::filesystem::equivalent(input_path, output_path)) {
            throw std::runtime_error("entrada e saída apontam para o mesmo arquivo");
        }
        const auto analysis = steam::analyze(input);

        std::ofstream output(output_path, std::ios::binary);
        output.imbue(std::locale::classic());
        if (!output) {
            throw std::runtime_error("não foi possível criar " + output_path.string());
        }
        steam::write_chart(output, analysis);
        output.close();
        if (!output) {
            throw std::runtime_error("falha ao gravar " + output_path.string());
        }
        std::cout << "SVG gerado: " << output_path.string() << '\n';
    } catch (const std::exception& error) {
        std::cerr << "Erro: " << error.what() << '\n';
        return 1;
    }
}
