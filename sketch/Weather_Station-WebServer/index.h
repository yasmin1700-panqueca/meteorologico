#ifndef INDEX_H
#define INDEX_H

const char MAIN_page[] PROGMEM = R"rawliteral(

<!-- Define que o documento segue o padrão HTML5 e configura o idioma como Português do Brasil -->
<!DOCTYPE html>
<html lang="pt-br">

<!-- BLOCO 1: CABEÇALHO DE CONFIGURAÇÃO (INVISÍVEL NA TELA) -->
<head>
    <!-- Define a codificação de caracteres (permite acentos e símbolos como °C) -->
    <meta charset="utf-8">
    <!-- Ajusta a escala da página para funcionar corretamente em celulares e tablets (responsividade) -->
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <!-- Título que aparece na aba do navegador -->
    <title>Monitoramento</title>

    
    <!-- Vincula o arquivo CSS externo que controla cores, tamanhos e o layout da página -->
    <link rel="stylesheet" href="css/main.css">
</head>

<!-- BLOCO 2: CORPO DA PÁGINA (TUDO QUE É VISÍVEL AO USUÁRIO) -->
<body>

    <!-- Botão flutuante no canto (ícone ☰) que chama a função JS 'toggleMenu()' para abrir/fechar o histórico -->
    <button class="menu-btn" onclick="toggleMenu()" title="Histórico (10 dias)">☰</button>

    <!-- BLOCO 3: MENU LATERAL (GAVETA DE HISTÓRICO) -->
    <div id="sidebar" class="sidebar">
        <!-- Botão 'X' para fechar o menu lateral -->
        <a href="javascript:void(0)" class="close-btn" onclick="toggleMenu()">&times;</a>
        <h2>Histórico - Últimos 10 Dias</h2>
        <!-- Botão que aciona a função JS para registrar os dados atuais na tabela -->
        <button class="btn-salvar" onclick="salvarLeituraHoje()">+ Salvar Leitura Atual</button>

        <!-- Estrutura da tabela que exibe os registros salvos -->
        <div class="tabela-container">
            <table class="tabela-historico">
                <thead> <!-- Cabeçalho fixo das colunas -->
                    <tr>
                        <th>Data</th>
                        <th>Temp. (°C)</th>
                        <th>Umid. (%)</th>
                        <th>Vento (Km/h)</th>
                        <th>Chuva (%)</th>
                    </tr>
                </thead>
                <tbody id="corpo-historico">
                    <!-- Corpo vazio: o JavaScript insere as linhas de dados aqui dinamicamente -->
                </tbody>
            </table>
        </div>
    </div>

    <!-- Título principal exibido no topo do painel -->
    <h1 class="titulo-principal">Estação de monitoramento</h1>

    <!-- BLOCO 4: PAINEL DE MEDIDORES ANALÓGICOS (GAUGES) -->
    <!-- Organiza os 4 relógios em uma grade (2 colunas x 2 linhas) -->
    <table class="tabela-medidores">

       
<!-- Primeira linha: Temperatura e Umidade -->
<tr>
    <td>
        <!-- Temperatura: tons de rosa e vermelho -->
        <canvas id="an_gauge_1" data-title="Temperatura" data-units="&deg;C" width="230" height="230" data-major-ticks="-20 -10 0 10 20 30 40 50 60 70" data-type="canv-gauge" data-min-value="-20" data-max-value="70" data-highlights="-20 0 #FFC0CB, 0 10 #FF91A4, 10 30 #FF647C, 30 40 #F12B46, 40 70 #A50021">
        </canvas>
    </td>
    <td>
        <!-- Umidade: diferentes tons de azul -->
        <canvas id="an_gauge_2" data-title="Umidade" data-units="%" width="230" height="230" data-major-ticks="0 10 20 30 40 50 60 70 80 90" data-type="canv-gauge" data-min-value="0" data-max-value="90" data-highlights="0 12 #D6F4FF, 12 20 #A4E6FF, 20 30 #69CFFF, 30 40 #2BA9ED, 40 60 #1671CC, 60 90 #102C86">
        </canvas>
    </td>
</tr>

<!-- Segunda linha: Vento e Probabilidade de Chuva -->
<tr>
    <td>
        <!-- Vento: diferentes tons de verde -->
        <canvas id="an_gauge_3" data-title="Vento" data-units="Km/h" width="230" height="230" data-major-ticks="0 10 20 30 40 50 60 70 80 90" data-type="canv-gauge" data-min-value="0" data-max-value="90" data-highlights="0 20 #B7F7B7, 20 40 #66DD83, 40 60 #22A957, 60 90 #086B3B">
        </canvas>
    </td>
    <td>
        <!-- Probabilidade de Chuva: tons de lilas e roxo -->
       
<!-- BLOCO 4: PREVISÃO DE CHUVA - OPEN-METEO -->
<div class="indicador-chuva" id="indicador-chuva">

    <div class="circulo-chuva" id="circulo-chuva">

        <div class="conteudo-chuva">

            <span class="titulo-chuva">
                Previsão de Chuva
            </span>

            <span class="porcentagem-chuva" id="probabilidade-chuva">
                --%
            </span>

            <span class="milimetros-chuva" id="precipitacao-mm">
                -- mm
            </span>

            <span class="fonte-chuva">
                Open-Meteo
            </span>

        </div>

    </div>

</div>

    </td>
</tr>
</table>


    <!-- BLOCO 5: RODAPÉ E SCRIPTS -->
    <!-- Espaço reservado onde o JavaScript exibe o relógio e a data em tempo real -->
    <div class="data-hora"><span id="datetime"></span></div>

    <!-- Carrega o arquivo JavaScript responsável por desenhar os ponteiros, atualizar a hora e gerenciar o histórico -->
    <script src="js/script.js"></script>
</body>

</html>

)rawliteral";

#endif