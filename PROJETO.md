# Aprovação de jogos na Steam

O programa gera um gráfico SVG em português brasileiro a partir do CSV da Steam. A execução é local e não precisa de acesso à rede ou bibliotecas de terceiros.

## Compilar e executar

Requisitos: CMake 3.16 ou posterior e compilador com suporte a C++17. Na raiz do repositório:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/steam_aprovacao dados/steam.csv resultados/aprovacao-steam.svg
```

Em geradores com múltiplas configurações, como o Visual Studio, compile com `cmake --build build --config Release` e execute o binário da pasta `build/Release`.

O [SVG](resultados/aprovacao-steam.svg) pode ser aberto diretamente no navegador. Para regenerar o [PNG](resultados/aprovacao-steam.png), use o comando `rsvg-convert`, do pacote librsvg:

```sh
rsvg-convert resultados/aprovacao-steam.svg --output resultados/aprovacao-steam.png
```

## Entrada e cálculo

- `dados/steam.csv` é o arquivo original de [Steam Store Games, versão 3](https://www.kaggle.com/datasets/nikdavis/steam-store-games/versions/3), publicado por Nik Davis sob licença [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). A coleta ocorreu por volta de maio de 2019. [Coleta](https://nik-davis.github.io/posts/2019/steam-data-collection/) e [limpeza](https://nik-davis.github.io/posts/2019/steam-data-cleaning/) foram documentadas pelo autor.
- Colunas utilizadas: `appid` (identificador único), `price` (preço registrado em libras esterlinas), `positive_ratings` e `negative_ratings` (contagens do SteamSpy).
- Em cada faixa, a taxa **por jogo** é a média das frações `positivas / total` de cada jogo. A taxa **por avaliação** é `soma das positivas / soma dos totais`. A diferença em pontos percentuais usa os valores antes do arredondamento.
- Jogos sem avaliações são excluídos de ambos os cálculos. Os preços são convertidos em centavos de libra para definir as faixas sem arredondamento de ponto flutuante.
- O gráfico descreve o recorte histórico; as avaliações acumuladas não informam quanto cada avaliador pagou.
