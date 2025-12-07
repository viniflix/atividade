#include <iostream>
#include "designer.h"

using namespace std;

/// Programa para desenhar a bandeira da Grecia
int main(void)
{
  const int ALTURA_FAIXA = 60;
  const int largura_bandeira = 810;  // 27 unidades * 30 pixels
  const int altura_bandeira = 540;   // 18 unidades * 30 pixels
  
  // Cores
  const int azul_r = 13, azul_g = 94, azul_b = 175;
  const int branco_r = 255, branco_g = 255, branco_b = 255;
  
  Designer X(largura_bandeira, altura_bandeira);
  
  // Desenha as 9 faixas horizontais (azul-branco alternadas)
  for (int i = 0; i < 9; ++i)
  {
    if (i % 2 == 0)  // Faixas impares: AZUL
    {
      X.include(Rectangle(azul_r, azul_g, azul_b, 1, true,
                          0, largura_bandeira-1,
                          i*ALTURA_FAIXA, (i+1)*ALTURA_FAIXA-1));
    }
    else  // Faixas pares: BRANCO
    {
      X.include(Rectangle(branco_r, branco_g, branco_b, 1, true,
                          0, largura_bandeira-1,
                          i*ALTURA_FAIXA, (i+1)*ALTURA_FAIXA-1));
    }
  }
  
  // Desenha o quadrado azul da cruz (5 faixas x 5 faixas = 300x300)
  X.include(Rectangle(azul_r, azul_g, azul_b, 1, true,
                      0, 5*ALTURA_FAIXA-1,
                      0, 5*ALTURA_FAIXA-1));
  
  // Desenha a cruz branca
  // Barra vertical (do topo ate o fim do quadrado)
  X.include(Rectangle(branco_r, branco_g, branco_b, 1, true,
                      2*ALTURA_FAIXA, 3*ALTURA_FAIXA-1,
                      0, 5*ALTURA_FAIXA-1));
  
  // Barra horizontal (da esquerda ate o fim do quadrado)
  X.include(Rectangle(branco_r, branco_g, branco_b, 1, true,
                      0, 5*ALTURA_FAIXA-1,
                      2*ALTURA_FAIXA, 3*ALTURA_FAIXA-1));
  
  const string arquivo = "grecia.svg";
  X.save(arquivo);
  cout << "Arquivo " << arquivo << " salvo!\n";
  
  return 0;
}
