# Pcbox360

Cliente Moonlight/Sunshine para Xbox 360 (em construção).

## Aviso honesto
- Esta é a **base inicial**. Ainda **não** mostra vídeo do PC.
- O que já existe: tela de IP, controle, teste de conexão com o Sunshine.
- Usa **libxenon** (open source). O XDK oficial da Microsoft não é aberto.
- O resultado do build é `.elf32` (roda com XeLL, em console com RGH/JTAG).
  Converter para `.xex` precisa de outra ferramenta, depois.
- Decodificar vídeo H.264 no Xbox 360 é o maior desafio do projeto.

## Controles na tela de IP
- Esquerda/Direita: troca o número do IP
- Cima/Baixo: muda o valor
- A: testar conexão
- Start: sair
