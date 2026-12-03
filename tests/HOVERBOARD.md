# Fase 4 — Circuito em S

A partir da versão 1.7.1, concluir a dança permite seguir para a fase 4.
Atalhos: Y no título ou X no menu de pausa. B salta.

Três percursos de aproximadamente 7.000 unidades, alternando direita,
esquerda e direita, sobem por duas molas laterais nas paredes. Cada trecho tem
duas faixas de turbo, um vão sinalizado e rampas curtas após os boosts. Cair retorna ao começo
do trecho atual. A bandeira no terceiro trecho conclui o circuito.

Turbo: 2.500 unidades/s (antes 1.740); duração de 1,6 s.
O rastro rosa/lilás aprovado aparece durante a aceleração, com pulso curto
na entrada. A mola inverte a velocidade horizontal e lança em arco
balístico até a plataforma superior. Segurar a direção anterior não desfaz
o impulso. A câmera antecipa a direção e acompanha a altura do salto.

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
