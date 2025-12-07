#include <iostream>
#include <fstream>
#include <string>
#include "designer.h"

using namespace std;

/// Construtor especifico
Designer::Designer(int Width, int Height):
  width(Width>=0 ? Width : 0), height(Height>=0 ? Height : 0), VS()
{}

/// Construtor por copia
Designer::Designer(const Designer& D):
  width(D.width), height(D.height), VS()
{
  // Copia todas as formas do Designer D
  for (auto forma : D.VS)
  {
    // Preciso criar uma copia da forma polimorficamente
    // Cada forma precisa ser copiada de acordo com seu tipo real
    
    // Tentativa de dynamic_cast para cada tipo possivel
    if (Line* pL = dynamic_cast<Line*>(forma))
    {
      VS.push_back(new Line(*pL));
    }
    else if (Circle* pC = dynamic_cast<Circle*>(forma))
    {
      VS.push_back(new Circle(*pC));
    }
    else if (Star* pS = dynamic_cast<Star*>(forma))
    {
      VS.push_back(new Star(*pS));
    }
    else if (Rectangle* pR = dynamic_cast<Rectangle*>(forma))
    {
      VS.push_back(new Rectangle(*pR));
    }
    else if (Rhombus* pRh = dynamic_cast<Rhombus*>(forma))
    {
      VS.push_back(new Rhombus(*pRh));
    }
    else if (Triangle* pT = dynamic_cast<Triangle*>(forma))
    {
      VS.push_back(new Triangle(*pT));
    }
  }
}

/// Construtor por movimento
Designer::Designer(Designer&& D):
  width(D.width), height(D.height), VS(move(D.VS))
{
  // Zera o Designer original
  D.width = D.height = 0;
}

/// Atribuicao por copia
Designer& Designer::operator=(const Designer& D)
{
  // Teste de autoatribuicao
  if (this==&D) return *this;

  // Limpa o conteudo atual
  clear();
  
  // Copia os dados
  width = D.width;
  height = D.height;
  
  // Copia todas as formas
  for (auto forma : D.VS)
  {
    if (Line* pL = dynamic_cast<Line*>(forma))
    {
      VS.push_back(new Line(*pL));
    }
    else if (Circle* pC = dynamic_cast<Circle*>(forma))
    {
      VS.push_back(new Circle(*pC));
    }
    else if (Star* pS = dynamic_cast<Star*>(forma))
    {
      VS.push_back(new Star(*pS));
    }
    else if (Rectangle* pR = dynamic_cast<Rectangle*>(forma))
    {
      VS.push_back(new Rectangle(*pR));
    }
    else if (Rhombus* pRh = dynamic_cast<Rhombus*>(forma))
    {
      VS.push_back(new Rhombus(*pRh));
    }
    else if (Triangle* pT = dynamic_cast<Triangle*>(forma))
    {
      VS.push_back(new Triangle(*pT));
    }
  }
  
  return *this;
}

/// Atribuicao por movimento
Designer& Designer::operator=(Designer&& D)
{
  // Teste de autoatribuicao
  if (this==&D) return *this;

  // Limpa o conteudo atual
  clear();
  
  // Move os dados
  width = D.width;
  height = D.height;
  VS = move(D.VS);
  
  // Zera o Designer original
  D.width = D.height = 0;
  
  return *this;
}

/// Limpa o desenho
void Designer::clear()
{
  width = height = 0;
  
  // Libera a memoria de todas as formas
  for (auto forma : VS)
  {
    delete forma;
  }
  
  // Limpa o vetor
  VS.clear();
}

/// Inclusao de nova forma no desenho
void Designer::include(const Shape& S)
{
  // Preciso criar uma copia da forma polimorficamente
  // Usa dynamic_cast para descobrir o tipo real
  
  if (const Line* pL = dynamic_cast<const Line*>(&S))
  {
    VS.push_back(new Line(*pL));
  }
  else if (const Circle* pC = dynamic_cast<const Circle*>(&S))
  {
    VS.push_back(new Circle(*pC));
  }
  else if (const Star* pS = dynamic_cast<const Star*>(&S))
  {
    VS.push_back(new Star(*pS));
  }
  else if (const Rectangle* pR = dynamic_cast<const Rectangle*>(&S))
  {
    VS.push_back(new Rectangle(*pR));
  }
  else if (const Rhombus* pRh = dynamic_cast<const Rhombus*>(&S))
  {
    VS.push_back(new Rhombus(*pRh));
  }
  else if (const Triangle* pT = dynamic_cast<const Triangle*>(&S))
  {
    VS.push_back(new Triangle(*pT));
  }
}

/// Leitura de arquivo com as formas
void Designer::read(const string& fileName)
{
  ifstream arq(fileName);
  if (!arq.is_open())
  {
    string msg = "could not open file "+fileName;
    throw ios_base::failure(msg);
  }

  // Leh o cabecalho
  string texto;
  int W,H;
  arq >> texto >> W >> H;
  if (!arq.good() || texto!="DESIGNER" || W<=0 || H<=0)
    throw ios_base::failure("invalid file");

  // Cria um novo Designer temporario, inicialmente vazio (sem formas)
  Designer prov(W,H);

  // Laco de leitura das diversas formas do desenho.
  // Permanece ateh o fim do arquivo.
  bool arquivo_acabou = false;
  char tipo_forma;

  do
  {
    // Leh o tipo de forma (char)
    arq >> tipo_forma;
    // Testa se acabou o arquivo
    if (!arq.good())
    {
      arquivo_acabou = true;
      continue;
    }
    tipo_forma = toupper(tipo_forma);
    // Cria dinamicamente (aloca) a nova forma de acordo com o caractere lido.
    // Se o caractere nao for nenhum dos identificadores de formas,
    // ignora o restante da linha do arquivo
    
    pShape nova_forma = nullptr;
    
    switch(tipo_forma)
    {
      case '-':
        nova_forma = new Line();
        break;
      case 'C':
        nova_forma = new Circle();
        break;
      case 'S':
        nova_forma = new Star();
        break;
      case 'R':
        nova_forma = new Rectangle();
        break;
      case 'L':
        nova_forma = new Rhombus(); // L = losango (rhombus)
        break;
      case 'T':
        nova_forma = new Triangle();
        break;
      default:
        // Caractere nao reconhecido: ignora resto da linha
        arq.ignore(10000, '\n');
        break;
    }
    
    // Se a nova forma foi alocada (caractere corresponde a uma das formas):
    // - Leh a forma do arquivo
    // - Acrescenta a forma no Designer temporario (prov)
    if (nova_forma != nullptr)
    {
      try
      {
        nova_forma->read(arq);
        prov.VS.push_back(nova_forma);
      }
      catch(...)
      {
        // Se houve erro na leitura, libera a memoria e relanca a excecao
        delete nova_forma;
        throw;
      }
    }
  }
  while(!arquivo_acabou);

  // Testa o numero de formas lidas
  if (prov.getNumShapes() == 0) throw ios_base::failure("empty file");

  // Faz *this assumir o conteudo de prov
  *this = move(prov);
}

/// Salvamento do desenho em formato SVG
void Designer::save(const string& fileName) const
{
  // Nao exporta se o desenho for vazio
  if (getNumShapes()==0 || width<=0 || height<=0) throw logic_error("empty designer");

  // Abre o arquivo SVG para escrita
  ofstream arq(fileName);
  if (!arq.is_open())
  {
    string msg = "could not open file "+fileName;
    throw ios_base::failure(msg);
  }

  // Escreve o cabecalho inicial
  arq << "<svg"
      << " width=" << '"' << width << '"'
      << " height=" << '"' << height << '"'
      << " xmlns=" << '"' << "http://www.w3.org/2000/svg"  << '"'
      << ">\n";

  // Salva as formas
  for (auto S : VS)
  {
    S->save(arq);
    arq << endl;
  }

  // Escreve o rodapeh final
  arq << "</svg>" << endl;
}
