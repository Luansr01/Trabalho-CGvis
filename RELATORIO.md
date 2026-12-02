# Relatório — O peso das avaliações na aprovação dos jogos da Steam

## Identificação

- **Nome:** Luan dos Santos Rodrigues 
- **Cartão UFRGS:** 00220594

## Dados utilizados

1. **[Steam Store Games](https://www.kaggle.com/datasets/nikdavis/steam-store-games/versions/3)** (05/2019) : Uma base de dados de jogos na plataforma Steam, que categoriza cada jogo com seus identificadores, preços (em libras) e contagens de avaliações positivas e negativas. 

## Código-fonte da visualização

O arquivo principal da aplicação é [`src/main.cpp`](src/main.cpp). Os demais arquivos de código-fonte estão no diretório [`src/`](src/).

## Imagem da visualização gerada

![Gráfico de pontos ligados que compara as taxas de aprovação por jogo e por avaliação em cinco faixas de preço na Steam](resultados/aprovacao-steam.png)

## Descrição da visualização

### Legenda (*caption*)

Cada linha na visualização representa uma faixa de preço (em libras). O eixo horizontal representa o índice de aprovação (entre 60% e 100%).
O círculo azul representa a média das taxas de aprovação dos jogos daquela faixa, com cada título tendo o mesmo peso.
O losango laranja representa a proporção de avaliações positivas entre todas as avaliações da faixa, ou seja, cada avaliação possui o mesmo peso.
O segmento liga as duas taxas para melhor visualização, e a coluna **Dif.** mostra a taxa por avaliação menos a taxa por jogo em pontos percentuais. O fundo verde destaca a maior diferença absoluta, e as duas últimas colunas informam quantos jogos e avaliações foram considerados em cada faixa.


### Conclusão demonstrada pela visualização

A faixa de **£15 a menos de £30** lidera quando cada jogo tem o mesmo peso (75,5%), mas quando cada *avaliação* tem o mesmo peso, a liderança passa para a faixa de **£5 a menos de £15** (87,8%).
Isso mostra que o volume de avaliações muda tanto a taxa quanto a faixa que aparece em primeiro lugar. A faixa com maior proporção de avaliações positivas não é necessariamente a faixa em que os jogos possuem a maior taxa de aprovação média.
