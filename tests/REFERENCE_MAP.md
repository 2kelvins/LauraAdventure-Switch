# Fase 4 — prévia do mapa de referência (1.8.0)

A imagem enviada pelo usuário (`assets/reference/stage4-layout.png`, 10240x1280)
substitui o circuito abstrato em S nesta prévia. É exibida em escala 2x.
As fases 1–3, música, controles, rodas e rastro foram preservados.

A arte foi dividida em 353 tiles únicos de 16x16. O gerador usa somente a
biblioteca padrão do Python; na inicialização, o jogo monta blocos 512x256.
Somente blocos visíveis são desenhados (não há uma textura de 20 mil pixels).

`reference_geometry.h` contém pisos extraídos da grama com suporte de terreno,
com interrupções curtas fechadas e plataformas isoladas filtradas. O script
opcional `tools/trace_reference_geometry.py` recria esses dados (Pillow/NumPy).
A colisão diferencia pisos em alturas diferentes e usa subpassos de 1/240 s.

O loop fechado e as três curvas abertas têm trajetórias próprias. Uma mola
na rota inferior ajuda a alcançar o loop. Boosts e molas adicionais são
indicados sobre os pisos. Quedas voltam ao último ponto seguro; fim à direita.

Validação automatizada:

    g++ -std=c++17 -Wall -Wextra tests/reference_motion.cpp -o /tmp/reference-test
    /tmp/reference-test
    python3 tests/beach_falls.py
    python3 tests/stage2_layout.py

O controlador de teste chega ao fim a 30, 60 e 120 FPS usando checkpoints
(1–2 retornos conforme FPS). Loop e cada curva são exercitados separadamente.
Isso verifica conclusão e recuperação, não comprova todas as rotas alternativas
nem a dificuldade ideal dos saltos. A prévia precisa de teste no Switch antes
da finalização artística e de um ajuste fino das rotas secundárias.

Y no título / X na pausa abrem a fase 4. B salta; direção controla o hoverboard.
