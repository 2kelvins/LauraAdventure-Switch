# Fase 4 — Circuito em S

A partir da versão 1.7.0, concluir a dança permite seguir para a fase 4.
Atalhos: Y no título ou X no menu de pausa. B salta.

Três percursos de aproximadamente 3.300 unidades, alternando direita,
esquerda e direita, sobem por duas molas automáticas. Cada trecho tem
uma faixa de turbo, um vão sinalizado e uma rampa. Cair retorna ao começo
do trecho atual. A bandeira no terceiro trecho conclui o circuito.

As poses finais parado (02), acelerando (04), freando (06) e andando (10)
ficam fixas. A virada ainda usa 11–14 uma vez. Somente o miolo circular
da roda gira em função da distância percorrida; nenhum arquivo PNG foi
redesenhado. Há histerese entre velocidades de entrada e saída do turbo.

Validação local:

    g++ -std=c++17 -Wall -Wextra tests/hoverboard_motion.cpp -o /tmp/hover-test
    /tmp/hover-test
    python3 tests/beach_falls.py
    python3 tests/stage2_layout.py

O teste cobre a rota completa a 30, 60 e 120 FPS, as duas transferências,
retorno após quedas nos três trechos e estabilidade da seleção de poses.
A fluidez visual e a dificuldade final ainda dependem do teste no Switch.
