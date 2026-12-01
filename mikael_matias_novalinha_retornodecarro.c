#include <stdio.h>
#include <stdlib.h>

void 
analisar_arquivo(const char *caminho_arquivo)
  {
  FILE *arquivo = fopen(caminho_arquivo, "rb");
  if (arquivo == NULL)
    {
    perror("Erro ao abrir o arquivo");
    exit(1);
    }

  unsigned long numero_linha = 1;
  unsigned long total_nova_linha = 0;
  unsigned long total_retorno_carro = 0;
  unsigned long total_retorno_nova_linha = 0;
  int possui_conteudo = 0;
  int caractere;

  while ((caractere = fgetc(arquivo)) != EOF)
  {
  if (caractere == '\r')
    {
    int proximo_caractere = fgetc(arquivo);
    if (proximo_caractere == '\n')
      {
      printf("Linha %lu: DOS/Windows\n", numero_linha);
      total_retorno_nova_linha++;
      } 
    else
      {
      printf("Linha %lu: Macintosh\n", numero_linha);
      total_retorno_carro++;
      if (proximo_caractere != EOF)
        {
        ungetc(proximo_caractere, arquivo);
        }
      }
    numero_linha++;
    possui_conteudo = 0;
    } 
    else if (caractere == '\n')
      {
      printf("Linha %lu: Unix/BSD/Linux\n", numero_linha);
      total_nova_linha++;
      numero_linha++;
      possui_conteudo = 0;
      } 
    else
      {
      possui_conteudo = 1;
      }
    }

  if (ferror(arquivo))
    {
    fprintf(stderr, "Erro durante a leitura do arquivo.\n");
    fclose(arquivo);
    exit(1);
    }

  fclose(arquivo);

  unsigned long total_linhas;
  if (possui_conteudo)
    {
    printf("Linha %lu: Sem quebra de linha (EOF)\n", numero_linha);
    total_linhas = numero_linha;
    } 
  else
    {
    total_linhas = numero_linha - 1;
    }

  printf("\n--- Resumo ---\n");
  printf("Total de linhas: %lu\n", total_linhas);
  printf("Unix/BSD/Linux: %lu\n", total_nova_linha);
  printf("Macintosh: %lu\n", total_retorno_carro);
  printf("DOS/Windows: %lu\n", total_retorno_nova_linha);
  }

int 
main(int quantidade_argumentos, char *argumentos[])
  {
  if (quantidade_argumentos != 2)
    {
    fprintf(stderr, "Uso: %s <caminho_do_arquivo>\n", argumentos[0]);
    return EXIT_FAILURE;
    }
  analisar_arquivo(argumentos[1]);
  }