## Fase 1 — Preparação do ambiente
- [x] Criar o repositório Git.
- [x] Configurar o compilador G++.
- [x] Configurar a SDL3 no Windows.
- [x] Configurar a SDL3 no Fedora.
- [x] Criar o Makefile multiplataforma.
- [x] Criar a estrutura de diretórios.
- [x] Criar as cinco classes principais.
- [ ] Configurar o ambiente de testes.
- [x] Criar uma janela SDL3 de 160 × 144 pixels.

## Fase 2 — Cartucho e memória
- [ ] Implementar o carregamento de arquivos .gb.
- [ ] Interpretar o cabeçalho do cartucho.
- [ ] Identificar o tipo e tamanho da ROM.
- [ ] Implementar lerByte() e escreverByte().
- [ ] Implementar as regiões de memória.
- [ ] Implementar o espelhamento da WRAM.
- [ ] Testar os limites das regiões de memória.

## Fase 3 — Estrutura da CPU
- [ ] Implementar os registradores de 8 bits.
- [ ] Implementar os pares de registradores.
- [ ] Implementar PC e SP.
- [ ] Implementar os indicadores Z, N, H e C.
- [ ] Implementar buscarCodigoOperacao().
- [ ] Implementar a inicialização da CPU.
- [ ] Implementar o método executarPasso().

## Fase 4 — Instruções da CPU
- [ ] Implementar transferência de dados.
- [ ] Implementar operações aritméticas.
- [ ] Implementar operações lógicas.
- [ ] Implementar incrementos e decrementos.
- [ ] Implementar operações de pilha.
- [ ] Implementar desvios e chamadas.
- [ ] Implementar instruções prefixadas por CB.
- [ ] Validar os indicadores e os ciclos de execução.
- [ ] Executar testes de instruções.

## Fase 5 — Temporização
- [ ] Padronizar a contagem de ciclos.
- [ ] Implementar IF, IE e IME.
- [ ] Implementar tratamento de interrupções.
- [ ] Implementar DIV, TIMA, TMA e TAC.
- [ ] Implementar HALT, o comportamento anômalo de HALT e o atraso de EI.
- [ ] Implementar transferência OAM DMA.
- [ ] Validar a sincronização dos componentes.

## Fase 6 — PPU
- [ ] Implementar o buffer de imagem.
- [ ] Decodificar os blocos gráficos.
- [ ] Implementar as paletas.
- [ ] Renderizar o fundo.
- [ ] Implementar a rolagem.
- [ ] Renderizar a janela da PPU.
- [ ] Renderizar os objetos gráficos.
- [ ] Implementar os modos da PPU.
- [ ] Implementar LY, LYC e STAT.
- [ ] Implementar o apagamento vertical e as restrições de acesso à memória.

## Fase 7 — Tela e controle
- [ ] Criar a textura SDL3.
- [ ] Exibir o buffer de imagem.
- [ ] Implementar escala da janela.
- [ ] Mapear os controles do teclado.
- [ ] Implementar o registrador JOYP.
- [ ] Implementar controle da velocidade de execução.

## Fase 8 — Integração
- [ ] Integrar CPU e memória.
- [ ] Integrar CPU, temporizador e PPU.
- [ ] Integrar a tela e o controle.
- [ ] Executar a primeira ROM de teste.
- [ ] Executar o primeiro jogo compatível.
- [ ] Corrigir problemas de integração.

## Fase 9 — Validação
- [ ] Executar testes unitários.
- [ ] Executar as ROMs de teste de Blargg.
- [ ] Executar testes aplicáveis da Mooneye.
- [ ] Executar testes gráficos.
- [ ] Testar jogos compatíveis.
- [ ] Validar no Windows e Fedora.
- [ ] Registrar resultados e limitações.

## Fase 10 — Finalização
- [ ] Atualizar o diagrama de classes.
- [ ] Documentar as decisões de implementação.
- [ ] Elaborar tabelas de resultados.
- [ ] Escrever as conclusões.
- [ ] Finalizar o LEIA-ME.
- [ ] Preparar a apresentação e demonstração.
