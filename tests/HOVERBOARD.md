# Fase 4 — Circuito em S (1.7.2)

Atalhos: Y no título ou X na pausa. B salta. A dança também leva à fase 4.

Mapa ampliado de 7.600 para 12.000 unidades de largura, com três percursos.
Turbo mantido em 2.500 unidades/s, duas faixas por andar e aproximação extra
para o loop. Rampas após os boosts e molas pequenas no chão impulsionam para cima.

No fim dos andares 1 e 2 há uma subida até um patamar. A mola lateral, de
60 pixels de altura, devolve Laura horizontalmente no mesmo andar. O jogador
aperta B ao retornar para alcançar a plataforma superior, apenas 100 pixels
acima do patamar. A placa indica o salto. Errar o salto não troca de andar
nem reinicia a fase; é possível voltar e tentar novamente.

O andar do meio tem um loop completo de raio 190, percorrido automaticamente
ao entrar pela esquerda do sentido de movimento (aproximação da direita).
A rotação do sprite usa os pés como pivô. A pista circular é preparada numa
textura única para evitar milhares de chamadas de desenho a cada quadro.

O rastro guarda posição mundial, instante, pose, orientação e rotação reais.
As cópias antigas são reprojetadas pela câmera atual, acompanhando saltos,
retornos e o loop. Ao reaparecer após queda, o histórico é limpo.

Validação:

    g++ -std=c++17 -Wall -Wextra tests/hoverboard_motion.cpp -o /tmp/hover-test
    /tmp/hover-test
    python3 tests/beach_falls.py
    python3 tests/stage2_layout.py

Testes cobrem rota completa, loop, dois saltos manuais de retorno, ausência de
troca automática sem salto, poses estáveis e amostras históricas do rastro.
Rota exercitada a 30, 60 e 120 FPS. Renderização verificada por SDL em software;
fluidez final e controles ainda precisam de validação no Switch.
