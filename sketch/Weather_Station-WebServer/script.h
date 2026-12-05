#ifndef SCRIPT_H
#define SCRIPT_H

const char SCRIPT_page[] PROGMEM = R"rawliteral(

 


// ==================================================
// BLOCO 1 - CRIACAO DO MEDIDOR (GAUGE)
// ==================================================
// var: declara uma variavel.
// function: cria uma funcao.
// Gauge: nome do objeto que representa o medidor.
// b: recebe as configuracoes do instrumento.
// O medidor sera desenhado em um Canvas HTML.

// <!-- Gauge Code Starts -->
    var Gauge = function (b) {

      // ============================================
      // BLOCO 2 - FUNCOES INTERNAS
      // ============================================
      // l(): copia as configuracoes dos objetos.
      // q(): configura as dimensoes do Canvas.
      // v(): controla o tempo das animacoes.
      // k(): movimenta o ponteiro.
      // e(): converte graus para radianos.
      // g(): cria um degrade de cores.
      //
      // for: estrutura de repeticao.
      // typeof: identifica o tipo de um valor.
      // setInterval(): executa repetidamente.
      // clearInterval(): interrompe a repeticao.
      // getContext("2d"): permite desenhar no Canvas.
      // translate(): desloca a origem do desenho.
      // save(): salva o estado grafico.
      // Math.PI: constante matematica PI.

      function l(a, b) {for (var c in b) "object" == typeof b[c] && "[object Array]" !== Object.prototype.toString.call(b[c]) && "renderTo" != c ? ("object" != typeof a[c] && (a[c] = {}), l(a[c], b[c])) : a[c] = b[c]} function q() {z.width = b.width; z.height = b.height; A = z.cloneNode(!0); B = A.getContext("2d"); C = z.width; D = z.height; t = C / 2; u = D / 2; f = t < u ? t : u; A.i8d = !1; B.translate(t, u); B.save(); a.translate(t, u); a.save()} function v(a) {
        var b = new Date; G = setInterval(function () {
          var c = (new Date - b) / a.duration; 1 < c && (c = 1); var f = ("function" ==
            typeof a.delta ? a.delta : M[a.delta])(c); a.step(f); 1 == c && clearInterval(G)
        }, a.delay || 10)
      } function k() {G && clearInterval(G); var a = I - n, h = n, c = b.animation; v({delay: c.delay, duration: c.duration, delta: c.fn, step: function (b) {n = parseFloat(h) + a * b; E.draw()}})} function e(a) {return a * Math.PI / 180} function g(b, h, c) {c = a.createLinearGradient(0, 0, 0, c); c.addColorStop(0, b); c.addColorStop(1, h); return c}

      // ============================================
      // BLOCO 3 - DESENHO DO FUNDO DO MEDIDOR
      // ============================================
      // p(): desenha a estrutura circular.
      //
      // beginPath(): inicia um desenho.
      // arc(): desenha arcos ou circulos.
      // fillStyle: define a cor de preenchimento.
      // fill(): preenche a figura.
      // shadowBlur: intensidade da sombra.
      // shadowColor: cor da sombra.
      // restore(): recupera o estado grafico salvo.
      // rgba(): representa uma cor com transparencia.

      function p() {
        var m = 93 * (f / 100), h = f - m, c = 91 * (f / 100), e = 88 * (f / 100), d = 85 * (f / 100); a.save(); b.glow && (a.shadowBlur = h, a.shadowColor =
          "rgba(0, 0, 0, 0.5)"); a.beginPath(); a.arc(0, 0, m, 0, 2 * Math.PI, !0); a.fillStyle = g("#ddd", "#aaa", m); a.fill(); a.restore(); a.beginPath(); a.arc(0, 0, c, 0, 2 * Math.PI, !0); a.fillStyle = g("#fafafa", "#ccc", c); a.fill(); a.beginPath(); a.arc(0, 0, e, 0, 2 * Math.PI, !0); a.fillStyle = g("#eee", "#f0f0f0", e); a.fill(); a.beginPath(); a.arc(0, 0, d, 0, 2 * Math.PI, !0); a.fillStyle = b.colors.plate; a.fill(); a.save()
      }

      // ============================================
      // BLOCO 4 - FORMATACAO DOS NUMEROS
      // ============================================
      // w(): formata os numeros da escala.
      //
      // Math.round(): arredonda um numero.
      // toString(): converte para texto.
      // toFixed(): define as casas decimais.
      // indexOf(): procura um caractere no texto.
      // replace(): substitui parte de um texto.
      // return: devolve o resultado da funcao.

      function w(a) {
        var h = !1; a = 0 === b.majorTicksFormat.dec ? Math.round(a).toString() : a.toFixed(b.majorTicksFormat.dec); return 1 < b.majorTicksFormat["int"] ?
          (h = -1 < a.indexOf("."), -1 < a.indexOf("-") ? "-" + (b.majorTicksFormat["int"] + b.majorTicksFormat.dec + 2 + (h ? 1 : 0) - a.length) + a.replace("-", "") : "" + (b.majorTicksFormat["int"] + b.majorTicksFormat.dec + 1 + (h ? 1 : 0) - a.length) + a) : a
      }

      // ============================================
      // BLOCO 5 - MARCACOES PRINCIPAIS
      // ============================================
      // d(): desenha as marcas maiores da escala.
      //
      // majorTicks: marcacoes principais.
      // minValue: menor valor da escala.
      // maxValue: maior valor da escala.
      // rotate(): gira o desenho.
      // moveTo(): posiciona o ponto inicial.
      // lineTo(): desenha uma linha.
      // stroke(): desenha o contorno.
      // push(): adiciona um elemento ao vetor.

      function d() {
        var m = 81 * (f / 100); a.lineWidth = 2; a.strokeStyle = b.colors.majorTicks; a.save(); if (0 === b.majorTicks.length) {for (var h = (b.maxValue - b.minValue) / 5, c = 0; 5 > c; c++)b.majorTicks.push(w(b.minValue + h * c)); b.majorTicks.push(w(b.maxValue))} for (c = 0; c < b.majorTicks.length; ++c)a.rotate(e(45 + c * (270 / (b.majorTicks.length -
          1)))), a.beginPath(), a.moveTo(0, m), a.lineTo(0, m - 15 * (f / 100)), a.stroke(), a.restore(), a.save(); b.strokeTicks && (a.rotate(e(90)), a.beginPath(), a.arc(0, 0, m, e(45), e(315), !1), a.stroke(), a.restore(), a.save())
      }

      // ============================================
      // BLOCO 6 - MARCACOES SECUNDARIAS
      // ============================================
      // J(): desenha as pequenas divisoes.
      //
      // minorTicks: quantidade de subdivisoes.
      // lineWidth: espessura da linha.
      // strokeStyle: cor das marcacoes.

      function J() {var m = 81 * (f / 100); a.lineWidth = 1; a.strokeStyle = b.colors.minorTicks; a.save(); for (var h = b.minorTicks * (b.majorTicks.length - 1), c = 0; c < h; ++c)a.rotate(e(45 + c * (270 / h))), a.beginPath(), a.moveTo(0, m), a.lineTo(0, m - 7.5 * (f / 100)), a.stroke(), a.restore(), a.save()}

      // ============================================
      // BLOCO 7 - NUMEROS DO MOSTRADOR
      // ============================================
      // s(): escreve os numeros ao redor da escala.
      //
      // font: define a fonte e o tamanho.
      // textAlign: alinhamento do texto.
      // fillText(): escreve no Canvas.
      // F(): calcula a posicao de cada numero.

      function s() {
        for (var m = 55 * (f / 100), h = 0; h < b.majorTicks.length; ++h) {
          var c =
            F(m, e(45 + h * (270 / (b.majorTicks.length - 1)))); a.font = 20 * (f / 200) + "px Arial"; a.fillStyle = b.colors.numbers; a.lineWidth = 0; a.textAlign = "center"; a.fillText(b.majorTicks[h], c.x, c.y + 3)
        }
      }

      // ============================================
      // BLOCO 8 - FORMATACAO DO VALOR DIGITAL
      // ============================================
      // x(): formata o numero do visor digital.
      //
      // parseFloat(): converte para numero decimal.
      // Math.abs(): retorna o valor absoluto.
      // split(): divide uma string em partes.
      // valueFormat: configuracao da apresentacao.
      // dec: numero de casas decimais.
      // int: quantidade minima de digitos inteiros.

      function x(a) {var h = b.valueFormat.dec, c = b.valueFormat["int"]; a = parseFloat(a); var f = 0 > a; a = Math.abs(a); if (0 < h) {a = a.toFixed(h).toString().split("."); h = 0; for (c -= a[0].length; h < c; ++h)a[0] = "0" + a[0]; a = (f ? "-" : "") + a[0] + "." + a[1]} else {a = Math.round(a).toString(); h = 0; for (c -= a.length; h < c; ++h)a = "0" + a; a = (f ? "-" : "") + a} return a}

      // ============================================
      // BLOCO 9 - CALCULO DAS COORDENADAS
      // ============================================
      // F(): calcula coordenadas X e Y.
      //
      // Math.sin(): calcula o seno.
      // Math.cos(): calcula o cosseno.
      // x: coordenada horizontal.
      // y: coordenada vertical.

      function F(a, b) {
        var c =
          Math.sin(b), f = Math.cos(b); return {x: 0 * f - a * c, y: 0 * c + a * f}
      }

      // ============================================
      // BLOCO 10 - FAIXAS COLORIDAS
      // ============================================
      // N(): desenha os intervalos coloridos.
      //
      // highlights: lista de faixas do medidor.
      // from: valor inicial.
      // to: valor final.
      // color: cor da faixa.
      // closePath(): fecha o contorno da figura.

      function N() {
        a.save(); for (var m = 81 * (f / 100), h = m - 15 * (f / 100), c = 0, g = b.highlights.length; c < g; c++) {
          var d = b.highlights[c], r = (b.maxValue - b.minValue) / 270, k = e(45 + (d.from - b.minValue) / r), r = e(45 + (d.to - b.minValue) / r); a.beginPath(); a.rotate(e(90)); a.arc(0, 0, m, k, r, !1); a.restore(); a.save(); var l = F(h, k), p = F(m, k); a.moveTo(l.x, l.y); a.lineTo(p.x, p.y); var p = F(m, r), n = F(h, r); a.lineTo(p.x, p.y); a.lineTo(n.x, n.y); a.lineTo(l.x, l.y); a.closePath(); a.fillStyle = d.color; a.fill();
          a.beginPath(); a.rotate(e(90)); a.arc(0, 0, h, k - 0.2, r + 0.2, !1); a.restore(); a.closePath(); a.fillStyle = b.colors.plate; a.fill(); a.save()
        }
      }

      // ============================================
      // BLOCO 11 - PONTEIRO DO MEDIDOR
      // ============================================
      // K(): desenha e posiciona o ponteiro.
      //
      // n: valor usado para posicionar o ponteiro.
      // rotate(): aplica a rotacao.
      // needle.start: cor inicial do ponteiro.
      // needle.end: cor final do ponteiro.
      // shadowOffsetX: deslocamento horizontal da sombra.
      // shadowOffsetY: deslocamento vertical da sombra.

      function K() {
        var m = 12 * (f / 100), h = 8 * (f / 100), c = 77 * (f / 100), d = 20 * (f / 100), k = 4 * (f / 100), r = 2 * (f / 100), l = function () {a.shadowOffsetX = 2; a.shadowOffsetY = 2; a.shadowBlur = 10; a.shadowColor = "rgba(188, 143, 143, 0.45)"}; l(); a.save(); n = 0 > n ? Math.abs(b.minValue - n) : 0 < b.minValue ? n - b.minValue : Math.abs(b.minValue) + n; a.rotate(e(45 + n / ((b.maxValue - b.minValue) / 270))); a.beginPath(); a.moveTo(-r, -d); a.lineTo(-k,
          0); a.lineTo(-1, c); a.lineTo(1, c); a.lineTo(k, 0); a.lineTo(r, -d); a.closePath(); a.fillStyle = g(b.colors.needle.start, b.colors.needle.end, c - d); a.fill(); a.beginPath(); a.lineTo(-0.5, c); a.lineTo(-1, c); a.lineTo(-k, 0); a.lineTo(-r, -d); a.lineTo(r / 2 - 2, -d); a.closePath(); a.fillStyle = "rgba(255, 255, 255, 0.2)"; a.fill(); a.restore(); l(); a.beginPath(); a.arc(0, 0, m, 0, 2 * Math.PI, !0); a.fillStyle = g("#f0f0f0", "#ccc", m); a.fill(); a.restore(); a.beginPath(); a.arc(0, 0, h, 0, 2 * Math.PI, !0); a.fillStyle = g("#e8e8e8", "#f5f5f5", h); a.fill()
      }

      // ============================================
      // BLOCO 12 - VISOR DIGITAL
      // ============================================
      // L(): desenha o visor numerico.
      //
      // measureText(): mede a largura do texto.
      // quadraticCurveTo(): desenha curvas.
      // createRadialGradient(): cria um degrade radial.
      // fillText(): apresenta o valor numerico.
      // "Led": nome da fonte digital utilizada.

      function L() {
        a.save(); a.font = 40 * (f / 200) + "px Led"; var b = x(y), h = a.measureText("-" + x(0)).width, c = f - 33 * (f / 100), g = 0.12 * f; a.save(); var d = -h / 2 - 0.025 * f, e = c - g - 0.04 * f, h = h + 0.05 * f, g = g + 0.07 * f, k = 0.025 * f; a.beginPath(); a.moveTo(d + k, e); a.lineTo(d + h - k, e); a.quadraticCurveTo(d + h, e, d + h, e + k); a.lineTo(d + h, e + g - k); a.quadraticCurveTo(d + h, e + g, d + h - k, e + g); a.lineTo(d + k, e + g); a.quadraticCurveTo(d, e + g, d, e + g - k); a.lineTo(d, e + k); a.quadraticCurveTo(d, e, d + k, e); a.closePath(); d = a.createRadialGradient(0, c - 0.12 * f - 0.025 * f + (0.12 * f + 0.045 * f) /
          2, f / 10, 0, c - 0.12 * f - 0.025 * f + (0.12 * f + 0.045 * f) / 2, f / 5); d.addColorStop(0, "#888"); d.addColorStop(1, "#666"); a.strokeStyle = d; a.lineWidth = 0.05 * f; a.stroke(); a.shadowBlur = 0.012 * f; a.shadowColor = "rgba(0, 0, 0, 1)"; a.fillStyle = "#babab2"; a.fill(); a.restore(); a.shadowOffsetX = 0.004 * f; a.shadowOffsetY = 0.004 * f; a.shadowBlur = 0.012 * f; a.shadowColor = "rgba(0, 0, 0, 0.3)"; a.fillStyle = "#444"; a.textAlign = "center"; a.fillText(b, -0, c); a.restore()
      }

      // ============================================
      // BLOCO 13 - CONFIGURACOES DO GAUGE
      // ============================================
      // Gauge.Collection.push(this):
      // registra o medidor na colecao.
      //
      // renderTo: Canvas onde sera desenhado.
      // width: largura em pixels.
      // height: altura em pixels.
      // title: titulo do instrumento.
      // maxValue: valor maximo.
      // minValue: valor minimo.
      // majorTicks: marcacoes principais.
      // minorTicks: marcacoes secundarias.
      // strokeTicks: exibe a linha da escala.
      // units: unidade de medida.
      // valueFormat: formato do valor digital.
      // glow: efeito de sombra.
      // animation: configuracao da animacao.
      // colors: cores do instrumento.
      // highlights: intervalos coloridos.

      Gauge.Collection.push(this); this.config = {
        renderTo: null, width: 200, height: 200, title: !1,
        maxValue: 100, minValue: 0, majorTicks: [], minorTicks: 10, strokeTicks: !0, units: !1, valueFormat: {"int": 2, dec: 2}, majorTicksFormat: {"int": 1, dec: 0}, glow: !0, animation: {delay: 10, duration: 250, fn: "cycle"}, colors: {plate: "#fff", majorTicks: "#444", minorTicks: "#666", title: "#888", units: "#888", numbers: "#444", needle: {start: "rgba(240, 128, 128, 1)", end: "rgba(255, 160, 122, .9)"}}, highlights: [{from: 20, to: 60, color: "#eee"}, {from: 60, to: 80, color: "#ccc"}, {from: 80, to: 100, color: "#999"}]
      };

      // ============================================
      // BLOCO 14 - CONTROLE DOS VALORES
      // ============================================
      // y: valor apresentado no visor.
      // E: referencia ao medidor atual.
      // n: posicao do ponteiro.
      // I: valor final da animacao.
      // H: controle de inicializacao.
      //
      // setValue(): atualiza o valor com animacao.
      // setRawValue(): atualiza diretamente.
      // clear(): reinicia o medidor.
      // getValue(): consulta o valor atual.
      // onready(): executa apos a inicializacao.
      // updateConfig(): atualiza as configuracoes.
      //
      // throw Error(): gera uma mensagem de erro.
      // getElementById(): localiza um elemento HTML.

      var y = 0, E = this, n = 0, I = 0, H = !1; this.setValue =
        function (a) {n = b.animation ? y : a; var d = (b.maxValue - b.minValue) / 100; I = a > b.maxValue ? b.maxValue + d : a < b.minValue ? b.minValue - d : a; y = a; b.animation ? k() : this.draw(); return this}; this.setRawValue = function (a) {n = y = a; this.draw(); return this}; this.clear = function () {y = n = I = this.config.minValue; this.draw(); return this}; this.getValue = function () {return y}; this.onready = function () { }; l(this.config, b); this.config.minValue = parseFloat(this.config.minValue); this.config.maxValue = parseFloat(this.config.maxValue); b = this.config; n =
          y = b.minValue; if (!b.renderTo) throw Error("Canvas element was not specified when creating the Gauge object!"); var z = b.renderTo.tagName ? b.renderTo : document.getElementById(b.renderTo), a = z.getContext("2d"), A, C, D, t, u, f, B; q(); this.updateConfig = function (a) {l(this.config, a); q(); this.draw(); return this};

      // ============================================
      // BLOCO 15 - TIPOS DE ANIMACAO
      // ============================================
      // M: objeto com funcoes de animacao.
      //
      // linear: movimento linear.
      // quad: movimento quadratico.
      // quint: movimento de quinta potencia.
      // cycle: movimento suavizado.
      // bounce: movimento com efeito de quique.
      // elastic: movimento elastico.
      //
      // Math.pow(): calcula potencias.
      // Math.sin(): calcula o seno.
      // Math.cos(): calcula o cosseno.
      // Math.acos(): calcula o arco cosseno.

      var M = {
            linear: function (a) {return a}, quad: function (a) {return Math.pow(a, 2)}, quint: function (a) {return Math.pow(a, 5)}, cycle: function (a) {return 1 - Math.sin(Math.acos(a))}, bounce: function (a) {
              a: {
                a = 1 - a; for (var b = 0,
                  c = 1; ; b += c, c /= 2)if (a >= (7 - 4 * b) / 11) {a = -Math.pow((11 - 6 * b - 11 * a) / 4, 2) + Math.pow(c, 2); break a} a = void 0
              } return 1 - a
            }, elastic: function (a) {a = 1 - a; return 1 - Math.pow(2, 10 * (a - 1)) * Math.cos(30 * Math.PI / 3 * a)}
          }, G = null;

      // ============================================
      // BLOCO 16 - DESENHO COMPLETO DO MEDIDOR
      // ============================================
      // lineCap = "round": arredonda as linhas.
      // draw(): desenha ou atualiza o Gauge.
      //
      // clearRect(): limpa uma area do Canvas.
      // drawImage(): copia o fundo desenhado.
      //
      // As funcoes chamadas representam:
      // p(): fundo.
      // N(): faixas coloridas.
      // J(): marcas secundarias.
      // d(): marcas principais.
      // s(): numeros da escala.
      // L(): visor digital.
      // K(): ponteiro.
      //
      // b.title: titulo do instrumento.
      // b.units: unidade de medida.
      // Gauge.initialized: estado de inicializacao.

      a.lineCap = "round"; this.draw = function () {
            if (!A.i8d) {
              B.clearRect(-t, -u, C, D); B.save(); var g = {ctx: a}; a = B; p(); N(); J(); d(); s(); b.title && (a.save(), a.font = 24 * (f / 200) + "px Arial", a.fillStyle = b.colors.title, a.textAlign = "center", a.fillText(b.title, 0, -f / 4.25), a.restore()); b.units && (a.save(), a.font = 22 * (f / 200) + "px Arial",
                a.fillStyle = b.colors.units, a.textAlign = "center", a.fillText(b.units, 0, f / 3.25), a.restore()); A.i8d = !0; a = g.ctx; delete g.ctx
            } a.clearRect(-t, -u, C, D); a.save(); a.drawImage(A, -t, -u, C, D); if (Gauge.initialized) L(), K(), H || (E.onready && E.onready(), H = !0); else var e = setInterval(function () {Gauge.initialized && (clearInterval(e), L(), K(), H || (E.onready && E.onready(), H = !0))}, 10); return this
          }
    };

    // ==============================================
    // BLOCO 17 - CARREGAMENTO DA FONTE DIGITAL
    // ==============================================
    // Gauge.initialized = false:
    // indica que a inicializacao nao terminou.
    //
    // document: representa a pagina HTML.
    // getElementsByTagName("head"): localiza o cabecalho.
    // navigator.userAgent: identifica o navegador.
    // @font-face: regra CSS para carregar fontes.
    // createElement("style"): cria uma tag de estilo.
    // appendChild(): adiciona um elemento ao HTML.
    // setTimeout(): executa apos determinado tempo.
    //
    // Fonte utilizada:
    // fonts/digital-7-mono.ttf
    //
    // O codigo tambem contem compatibilidade
    // com navegadores Internet Explorer antigos.

    Gauge.initialized = !1;
    (function () {
      var b = document, l = b.getElementsByTagName("head")[0], q = -1 != navigator.userAgent.toLocaleLowerCase().indexOf("msie"), v = "@font-face {font-family: 'Led';src: url('fonts/digital-7-mono." + (q ? "eot" : "ttf") + "');}", k = b.createElement("style"); k.type = "text/css"; if (q) l.appendChild(k), l = k.styleSheet, l.cssText = v; else {try {k.appendChild(b.createTextNode(v))} catch (e) {k.cssText = v} l.appendChild(k); l = k.styleSheet ? k.styleSheet : k.sheet || b.styleSheets[b.styleSheets.length - 1]} var g = setInterval(function () {
        if (b.body) {
          clearInterval(g);
          var e = b.createElement("div"); e.style.fontFamily = "Led"; e.style.position = "absolute"; e.style.height = e.style.width = 0; e.style.overflow = "hidden"; e.innerHTML = "."; b.body.appendChild(e); setTimeout(function () {Gauge.initialized = !0; e.parentNode.removeChild(e)}, 250)
        }
      }, 1)
    })();

    // ==============================================
    // BLOCO 18 - COLECAO DE MEDIDORES
    // ==============================================
    // Gauge.Collection: armazena os medidores.
    // Gauge.Collection.get(): procura um medidor.
    //
    // typeof: verifica o tipo de um valor.
    // "string": identifica um texto.
    // "number": identifica um numero.
    // getAttribute("id"): consulta o ID do elemento.
    //
    // Permite localizar um medidor pelo seu ID
    // ou pela sua posicao na colecao.

    Gauge.Collection = [];
    Gauge.Collection.get = function (b) {if ("string" == typeof b) for (var l = 0, q = this.length; l < q; l++) {if ((this[l].config.renderTo.tagName ? this[l].config.renderTo : document.getElementById(this[l].config.renderTo)).getAttribute("id") == b) return this[l]} else return "number" == typeof b ? this[b] : null};

    // ==============================================
    // BLOCO 19 - CARREGAMENTO DA PAGINA
    // ==============================================
    // domReady(): aguarda a pagina estar pronta.
    //
    // window: representa a janela do navegador.
    // addEventListener(): registra um evento.
    // DOMContentLoaded: HTML carregado e interpretado.
    // attachEvent(): alternativa para navegadores antigos.

    function domReady(b) {window.addEventListener ? window.addEventListener("DOMContentLoaded", b, !1) : window.attachEvent("onload", b)}

    // ==============================================
    // BLOCO 20 - IDENTIFICACAO DOS CANVAS
    // ==============================================
    // Procura elementos <canvas> no HTML.
    //
    // canvas: area de desenho do navegador.
    // data-type="canv-gauge": identifica um medidor.
    // getAttribute(): le atributos HTML.
    // parseInt(): converte texto para inteiro.
    // toLowerCase(): converte texto para minusculas.
    // toUpperCase(): converte texto para maiusculas.
    // split(): divide uma string.
    // substr(): extrai parte de uma string.
    //
    // Os atributos HTML sao convertidos em
    // configuracoes para criar os medidores.

    domReady(function () {
      function b(b) {for (var e = b[0], d = 1, g = b.length; d < g; d++)e += b[d].substr(0, 1).toUpperCase() + b[d].substr(1, b[d].length - 1); return e} for (var l = document.getElementsByTagName("canvas"), q = 0, v = l.length; q < v; q++)if ("canv-gauge" == l[q].getAttribute("data-type")) {
        var k = l[q], e = {}, g, p = parseInt(k.getAttribute("width"), 10), w = parseInt(k.getAttribute("height"), 10); e.renderTo = k; p && (e.width = p); w && (e.height = w); p = 0; for (w = k.attributes.length; p < w; p++)if (g = k.attributes.item(p).nodeName, "data-type" != g && "data-" ==
          g.substr(0, 5)) {
            var d = g.substr(5, g.length - 5).toLowerCase().split("-"); if (g = k.getAttribute(g)) switch (d[0]) {

              // ======================================
              // BLOCO 21 - CONFIGURACAO DAS CORES
              // ======================================
              // case "colors": identifica atributos
              // relacionados as cores.
              //
              // needle: configuracao do ponteiro.
              // start: cor inicial.
              // end: cor final.
              // shift(): remove o primeiro item do vetor.
              // break: encerra este caso do switch.

              case "colors": d[1] && (e.colors || (e.colors = {}), "needle" == d[1] ? (d = g.split(/\s+/), e.colors.needle = d[0] && d[1] ? {start: d[0], end: d[1]} : g) : (d.shift(), e.colors[b(d)] = g)); break;

              // ======================================
              // BLOCO 22 - FAIXAS COLORIDAS
              // ======================================
              // case "highlights": identifica as faixas.
              //
              // match(): procura padroes em uma string.
              // replace(): substitui partes de um texto.
              // split(): separa o texto em partes.
              // from: valor inicial da faixa.
              // to: valor final da faixa.
              // color: cor utilizada.
              // push(): adiciona a faixa ao vetor.
              //
              // A expressao regular identifica
              // os valores e as cores informados.

              case "highlights": e.highlights || (e.highlights = []); g = g.match(/(?:(?:-?\d*\.)?(-?\d+){1,2} ){2}(?:(?:#|0x)?(?:[0-9A-F|a-f]){3,8}|rgba?\(.*?\))/g); for (var d = 0, J = g.length; d < J; d++) {
                var s = g[d].replace(/^\s+|\s+$/g, "").split(/\s+/), x = {};
                s[0] && "" != s[0] && (x.from = s[0]); s[1] && "" != s[1] && (x.to = s[1]); s[2] && "" != s[2] && (x.color = s[2]); e.highlights.push(x)
              } break;

              // ======================================
              // BLOCO 23 - CONFIGURACAO DA ANIMACAO
              // ======================================
              // case "animation": identifica parametros
              // relacionados ao movimento do ponteiro.
              //
              // fn: funcao de animacao.
              // eval(): interpreta uma string como codigo.
              // test(): verifica um padrao de texto.
              //
              // Observacao: eval() exige cuidado
              // quando recebe conteudo nao confiavel.

              case "animation": d[1] && (e.animation || (e.animation = {}), "fn" == d[1] && /^\s*function\s*\(/.test(g) && (g = eval("(" + g + ")")), e.animation[d[1]] = g); break;

              // ======================================
              // BLOCO 24 - OUTRAS CONFIGURACOES
              // ======================================
              // default: executa quando nenhum dos
              // casos anteriores corresponde.
              //
              // onready: evento de inicializacao.
              // majorTicks: marcacoes principais.
              // strokeTicks: contorno da escala.
              // glow: efeito de sombra.
              // valueFormat: formato dos numeros.
              // continue: passa para a proxima iteracao.

              default: d = b(d); if ("onready" == d) continue; if ("majorTicks" == d) g = g.split(/\s+/); else if ("strokeTicks" == d || "glow" == d) g = "true" == g ? !0 : !1; else if ("valueFormat" == d) if (g = g.split("."), 2 == g.length) g = {"int": parseInt(g[0], 10), dec: parseInt(g[1], 10)}; else continue;
                e[d] = g
            }
        }

        // ==========================================
        // BLOCO 25 - CRIACAO E INICIALIZACAO
        // ==========================================
        // new Gauge(e): cria o medidor.
        // data-value: valor inicial do instrumento.
        // setRawValue(): define o valor diretamente.
        // data-onready: codigo executado quando pronto.
        // draw(): desenha o medidor no Canvas.

        e = new Gauge(e); k.getAttribute("data-value") && e.setRawValue(parseFloat(k.getAttribute("data-value"))); k.getAttribute("data-onready") && (e.onready = function () {eval(this.config.renderTo.getAttribute("data-onready"))}); e.draw()
      }
    });

    // ==============================================
    // BLOCO 26 - DISPONIBILIZACAO GLOBAL
    // ==============================================
    // window.Gauge = Gauge:
    // disponibiliza o construtor Gauge globalmente,
    // permitindo seu uso por outros scripts da pagina.

    window.Gauge = Gauge;

    // <!-- Gauge Code Ends -->


   // Exibe e atualiza em tempo real o dia da semana, data e hora no elemento HTML com id="datetime"
function DisplayCurrentTime() {
      // Obtém a data e hora atual do sistema
      var dt = new Date();
      
      // Cria um array mapeando os índices numéricos (0 a 6) para os dias da semana em português
      var weekday = new Array(7);
      weekday[0] = "Domingo";
      weekday[1] = "Segunda-Feira";
      weekday[2] = "Terça-Feira";
      weekday[3] = "Quarta-Feira";
      weekday[4] = "Quinta-Feira";
      weekday[5] = "Sexta-Feira";
      weekday[6] = "Sábado";
      
      // Pega o nome do dia da semana correspondente à data atual
      var dow = weekday[dt.getDay()];
      
      // Insere o dia da semana + data e hora formatadas dentro do elemento "datetime"
      document.getElementById("datetime").innerHTML = (dow) + " " + (dt.toLocaleString());
      
      // Agenda a própria função para rodar novamente após 1000ms (1 segundo), criando um relógio ao vivo
      setTimeout('DisplayCurrentTime()', 1000);
    }

    

    // Aguarda o carregamento completo da estrutura HTML (DOM) e inicia o relógio e a leitura dos sensores do Arduino
    document.addEventListener('DOMContentLoaded', function () {
    DisplayCurrentTime();
    lerSensoresXML();
}, false);

    /* ==========================================================================
   CÓDIGO DO MENU HAMBÚRGUER, HISTÓRICO (10 DIAS) E 4 MEDIDORES
   Cole este bloco no FINAL do seu arquivo js/script.js
   ========================================================================== */

let tempAtual = 27, umidAtual = 56, ventoAtual = 10, chuvaAtual = 20;

// 1. ABRE E FECHA O MENU HAMBÚRGUER
function toggleMenu() {
  const sidebar = document.getElementById("sidebar");
  if (sidebar.style.width === "450px") {
    sidebar.style.width = "0";
  } else {
    sidebar.style.width = "450px";
    renderizarHistorico();
  }
}

// 2. SALVA O HISTÓRICO DE ATÉ 10 DIAS NO NAVEGADOR
function salvarLeituraHoje() {
  let historico = JSON.parse(localStorage.getItem("historicoEstacao")) || [];
  const hoje = new Date().toLocaleDateString('pt-BR');

  const novoRegistro = {
    data: hoje,
    temp: tempAtual,
    umid: umidAtual,
    vento: ventoAtual,
    chuva: chuvaAtual
  };

  // Se já existe registro hoje, atualiza; senão, adiciona no topo
  const indexHoje = historico.findIndex(item => item.data === hoje);
  if (indexHoje !== -1) {
    historico[indexHoje] = novoRegistro;
  } else {
    historico.unshift(novoRegistro);
  }

  // Limita o histórico a no máximo 10 dias
  if (historico.length > 10) {
    historico = historico.slice(0, 10);
  }

  localStorage.setItem("historicoEstacao", JSON.stringify(historico));
  renderizarHistorico();
}

// 3. DESENHA A TABELA DENTRO DO MENU HAMBÚRGUER
function renderizarHistorico() {
  const tbody = document.getElementById("corpo-historico");
  let historico = JSON.parse(localStorage.getItem("historicoEstacao")) || [];
  tbody.innerHTML = "";

  if (historico.length === 0) {
    tbody.innerHTML = "<tr><td colspan='5'>Nenhum registro salvo ainda.</td></tr>";
    return;
  }

  historico.forEach(item => {
    const tr = `<tr>
      <td>${item.data}</td>
      <td>${item.temp} °C</td>
      <td>${item.umid} %</td>
      <td>${item.vento} Km/h</td>
      <td>${item.chuva} %</td>
    </tr>`;
    tbody.innerHTML += tr;
  });
}

// 4. ATUALIZA DATA E HORA NO RODAPÉ
function atualizarDataHora() {
  const agora = new Date();
  const opcoes = { weekday: 'long', year: 'numeric', month: '2-digit', day: '2-digit' };
  const dataFormatada = agora.toLocaleDateString('pt-BR', opcoes);
  const horaFormatada = agora.toLocaleTimeString('pt-BR');
  const elementoData = document.getElementById("datetime");
  if (elementoData) {
    elementoData.innerText = `${dataFormatada}, ${horaFormatada}`;
  }
}

// 5. LÊ OS 4 SENSORES DO ESP32 (/readADC) E ATUALIZA OS PONTEIROS
function lerSensoresXML() {
  const xhttp = new XMLHttpRequest();
  xhttp.onreadystatechange = function() {
    if (this.readyState == 4 && this.status == 200) {
      const xmlDoc = this.responseXML;
      if (!xmlDoc) return;
      
      const valores = xmlDoc.getElementsByTagName("analog");
      
      if (valores.length >= 3) {
        tempAtual  = parseFloat(valores[0].childNodes[0].nodeValue);
        umidAtual  = parseFloat(valores[1].childNodes[0].nodeValue);
        ventoAtual = parseFloat(valores[2].childNodes[0].nodeValue);
       
        // Atualiza os 4 medidores na tela
        if (typeof Gauge !== "undefined" && Gauge.Collection) {
          if (Gauge.Collection.get('an_gauge_1')) Gauge.Collection.get('an_gauge_1').setValue(tempAtual);
          if (Gauge.Collection.get('an_gauge_2')) Gauge.Collection.get('an_gauge_2').setValue(umidAtual);
          if (Gauge.Collection.get('an_gauge_3')) Gauge.Collection.get('an_gauge_3').setValue(ventoAtual);
            }

        
      }
    }
  };
  xhttp.open("GET", "/readADC", true);
  xhttp.send();
}

// Atualiza os sensores a cada 3 segundos
setInterval(() => {
  lerSensoresXML();
}, 3000);

const fecharTodosMedidores = () => {
    document.querySelectorAll('.tabela-medidores td.ativo').forEach(celula => {
        celula.classList.remove('ativo');
       const medidor = celula.querySelector('canvas, .indicador-chuva');

if (medidor) {
    medidor.style.transform = 'translate(0px, 0px) scale(1)';
}
    });
    document.body.classList.remove('modo-foco');
};


    window.addEventListener('load', () => {
    document.querySelectorAll('.tabela-medidores td').forEach(celula => {

    // Identifica tanto os medidores analógicos quanto o indicador de chuva
    const canvas = celula.querySelector('canvas');
    const indicador = celula.querySelector('.indicador-chuva');

    // Seleciona o elemento que será ampliado
    const medidor = canvas || indicador;

    if (!medidor) return;

    medidor.addEventListener('click', (e) => {
        e.stopPropagation();

        // Se o medidor clicado já estiver aberto, fecha e volta ao lugar
        if (celula.classList.contains('ativo')) {
            fecharTodosMedidores();
            return;
        }

        // Fecha qualquer outro medidor antes de abrir o novo
        fecharTodosMedidores();

        // Calcula o deslocamento exato até o centro da tela
       const rect = medidor.getBoundingClientRect();
        const centroAtualX = rect.left + rect.width / 2;
        const centroAtualY = rect.top + rect.height / 2;
        const deltaX = (window.innerWidth / 2) - centroAtualX;
        const deltaY = (window.innerHeight / 2) - centroAtualY;

        celula.classList.add('ativo');
        document.body.classList.add('modo-foco');
       medidor.style.transform = `translate(${deltaX}px, ${deltaY}px) scale(1.45)`;
          });
    });
});

// Fecha ao clicar em qualquer lugar fora do medidor
document.addEventListener('click', fecharTodosMedidores);

// Fecha ao pressionar a tecla Esc
document.addEventListener('keydown', (e) => {
    if (e.key === 'Escape') {
        fecharTodosMedidores();
    }
});

// ==========================================================
// BLOCO 9 - PREVISÃO DE CHUVA - OPEN-METEO
// ==========================================================

async function atualizarPrevisaoChuva() {

    const url = "https://api.open-meteo.com/v1/forecast?latitude=-20.737&longitude=-48.915&hourly=precipitation_probability,precipitation&timezone=America%2FSao_Paulo&forecast_days=2";

    try {
        const resposta = await fetch(url);

        if (!resposta.ok) {
            throw new Error("Erro ao consultar Open-Meteo");
        }

        const dados = await resposta.json();

        // Obtém a hora atual no fuso de Olímpia
        const agora = new Date();

        // Obtém a data e hora atuais de Olímpia
const horarioAtual = new Intl.DateTimeFormat("en-CA", {
    timeZone: "America/Sao_Paulo",
    year: "numeric",
    month: "2-digit",
    day: "2-digit",
    hour: "2-digit",
    hourCycle: "h23"
}).formatToParts(agora);

// Organiza os componentes da data
const partes = {};

horarioAtual.forEach(parte => {
    partes[parte.type] = parte.value;
});

// Monta o horário no mesmo formato utilizado pelo Open-Meteo
const horarioFormatado =
    `${partes.year}-${partes.month}-${partes.day}T${partes.hour}:00`;

// Localiza a previsão correspondente à hora atual
const indice = dados.hourly.time.indexOf(horarioFormatado);

        if (indice === -1) {
            throw new Error("Previsão da hora atual não encontrada");
        }

        const probabilidade = dados.hourly.precipitation_probability[indice];
        const precipitacao = dados.hourly.precipitation[indice];

        // Atualiza os números do indicador
        document.getElementById("probabilidade-chuva").textContent =
            probabilidade + "%";

        document.getElementById("precipitacao-mm").textContent =
            Number(precipitacao).toFixed(2).replace(".", ",") + " mm";

        // Atualiza o preenchimento do anel roxo
        document.getElementById("circulo-chuva").style.setProperty(
            "--probabilidade",
            probabilidade + "%"
        );

        // Mantém o valor disponível para o histórico
        chuvaAtual = probabilidade;

    } catch (erro) {
        console.error("Erro na previsão de chuva:", erro);
    }
}

// Primeira consulta ao carregar a página
atualizarPrevisaoChuva();

// Atualiza a previsão automaticamente a cada 10 minutos
setInterval(atualizarPrevisaoChuva, 600000);
)rawliteral";

#endif