# Laura Adventure para Nintendo Switch

Continue o jogo na branch **desenvolvimento**. O arquivo [`VERSION`](VERSION) define a versão usada no título da janela e no nome do download.

## Ponto de retomada

O [build #82](https://github.com/2kelvins/CuboSimulator-Switch/actions/runs/42326595422) compilou a versão 1.2.1 no commit `1376722`, com as fases da vila e das nuvens, o menu de pausa e os quadros de animação da água. Esta branch parte desse commit.

| Branch | Conteúdo |
| --- | --- |
| `desenvolvimento` | Trabalho atual no jogo |
| `visual-pause-menu` | Ponto de partida desta branch e histórico da integração do menu e dos gráficos |
| `fase-2` | Trabalho anterior da segunda fase |
| `backup-pre-texturas-fase1` | Cópia anterior às texturas da primeira fase |
| `main` | Base anterior do projeto |

## Builds e versões

Na aba [Actions](https://github.com/2kelvins/CuboSimulator-Switch/actions/workflows/build.yml?query=branch%3Adesenvolvimento), escolha um build verde de `desenvolvimento`. Em **Artifacts**, o ZIP segue o padrão `LauraAdventure-v<VERSÃO>-Switch-build<NÚMERO>`. O número do build identifica a compilação. Dentro do ZIP, os próximos builds trazem `Laura Adventure v<VERSÃO>.nro`.

Ao preparar uma nova versão do jogo, atualize `VERSION`. Use o último número para correções (por exemplo, `1.2.2`) e o do meio para uma nova fase ou funcionalidade (por exemplo, `1.3.0`). Os números em `ALTERACOES_*.txt` e nos pacotes de arte pertencem ao histórico daqueles arquivos.
