# Pcbox360

Cliente Moonlight/Sunshine para Xbox 360 (em construção).

## Aviso honesto
- Esta é a **base inicial**. Ainda **não** mostra vídeo do PC.
- O que já existe: tela de IP, controle, teste de conexão com o Sunshine.
- Usa **libxenon** (open source). O XDK oficial da Microsoft não é aberto.
- O resultado do build é `.elf32` (roda com XeLL, em console com RGH/JTAG).
  Converter para `.xex` precisa de outra ferramenta, depois.
- Decodificar vídeo H.264 no Xbox 360 é o maior desafio do projeto.

## Passo a passo (iniciante)
1. No GitHub, abra o repositório `Pcbox360`.
2. Clique em **Add file > Create new file** para cada arquivo.
3. Use o nome exato (com as pastas): `source/main.c` etc.
4. Rode este comando uma vez (no terminal ou Codespaces) para baixar a base:
   `git submodule add https://github.com/moonlight-stream/moonlight-common-c.git third_party/limelight-common-c`
5. Aba **Actions** > **Build Pcbox360** > **Run workflow**.
6. Quando terminar, baixe o arquivo em **Artifacts**.

## Controles na tela de IP
- Esquerda/Direita: troca o número do IP
- Cima/Baixo: muda o valor
- A: testar conexão
- Start: sair
