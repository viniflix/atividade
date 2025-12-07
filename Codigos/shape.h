#ifndef _SHAPE_H_
#define _SHAPE_H_

#include <iostream>

class Shape;
typedef Shape* pShape;

/// Classe base de todas as formas
class Shape
{
public:
  // Construtor (especifico e default)
  Shape(int R=0, int G=0, int B=0, int W=1):
    r(R),
    g(G),
    b(B),
    width(W)
  {}

  // Destrutor virtual (necessario para polimorfismo com delete)
  virtual ~Shape() {}

  // Leh uma forma generica de uma stream.
  // Leh a cor da forma e a largura do contorno.
  virtual void read(std::istream& X);

  // Salva a cor da forma e a largura do contorno em formato SVG
  virtual void save(std::ostream& X) const;

protected:
  // A cor da forma.
  // Precisa ser consultado pela FilledShape (por isso eh protegido).
  int r,g,b;

private:
  // Largura do contorno da forma
  int width=1;
};

/// Classe base de todas as formas que podem ser preenchidas ou nao
class FilledShape: public Shape
{
public:
  // Construtor (especifico e default)
  FilledShape(int R=0, int G=0, int B=0, int W=1, bool F=true):
    Shape(R,G,B,W),
    filled(F)
  {}

  // Leh uma forma preenchivel generica de uma stream.
  // Leh cor e largura (usando Shape::read) e depois se eh preenchida ou nao.
  virtual void read(std::istream& X);

  // Salva a forma preenchivel em formato SVG.
  // Salva a cor e largura (usando Shape::save) e o depois se eh preenchida ou nao.
  virtual void save(std::ostream& X) const;

private:
  // forma preenchida ou nao
  bool filled=false;
};

/// Classe que representa linhas
class Line: public Shape
{
public:
  // Construtor (especifico e default)
  Line(int R=0, int G=0, int B=0, int W=1,
       int X1=0, int Y1=0, int X2=0, int Y2=0):
    Shape(R,G,B,W), x1(X1), y1(Y1), x2(X2), y2(Y2)
  {}

  // Leh uma linha de uma stream
  void read(std::istream& X);

  // Salva uma linha em formato SVG
  void save(std::ostream& X) const;

private:
  int x1, y1, x2, y2;
};

/// Classe que representa circulos
class Circle: public FilledShape
{
public:
  // Construtor (especifico e default)
  Circle(int R=0, int G=0, int B=0, int W=1, bool F=true,
         int XC=0, int YC=0, int RAD=0):
    FilledShape(R,G,B,W,F), xc(XC), yc(YC), raio(RAD)
  {}

  // Leh um circulo de uma stream
  void read(std::istream& X);

  // Salva um circulo em formato SVG
  void save(std::ostream& X) const;

private:
  int xc, yc, raio;
};

/// Classe que representa estrelas
class Star: public FilledShape
{
public:
  // Construtor (especifico e default)
  Star(int R=0, int G=0, int B=0, int W=1, bool F=true,
       int XC=0, int YC=0, int RAD=0):
    FilledShape(R,G,B,W,F), xc(XC), yc(YC), raio(RAD)
  {}

  // Leh uma estrela de uma stream
  void read(std::istream& X);

  // Salva uma estrela em formato SVG
  void save(std::ostream& X) const;

private:
  int xc, yc, raio;
};

/// Classe que representa retangulos
class Rectangle: public FilledShape
{
public:
  // Construtor (especifico e default)
  Rectangle(int R=0, int G=0, int B=0, int W=1, bool F=true,
            int XMIN=0, int XMAX=0, int YMIN=0, int YMAX=0):
    FilledShape(R,G,B,W,F), xmin(XMIN), xmax(XMAX), ymin(YMIN), ymax(YMAX)
  {}

  // Leh um retangulo de uma stream
  void read(std::istream& X);

  // Salva um retangulo em formato SVG
  void save(std::ostream& X) const;

private:
  int xmin, xmax, ymin, ymax;
};

/// Classe que representa losangos
class Rhombus: public FilledShape
{
public:
  // Construtor (especifico e default)
  Rhombus(int R=0, int G=0, int B=0, int W=1, bool F=true,
          int XMIN=0, int XMAX=0, int YMIN=0, int YMAX=0):
    FilledShape(R,G,B,W,F), xmin(XMIN), xmax(XMAX), ymin(YMIN), ymax(YMAX)
  {}

  // Leh um losango de uma stream
  void read(std::istream& X);

  // Salva um losango em formato SVG
  void save(std::ostream& X) const;

private:
  int xmin, xmax, ymin, ymax;
};

/// Classe que representa triangulos
class Triangle: public FilledShape
{
public:
  // Construtor (especifico e default)
  Triangle(int R=0, int G=0, int B=0, int W=1, bool F=true,
           int X1=0, int Y1=0, int X2=0, int Y2=0, int X3=0, int Y3=0):
    FilledShape(R,G,B,W,F), x1(X1), y1(Y1), x2(X2), y2(Y2), x3(X3), y3(Y3)
  {}

  // Leh um triangulo de uma stream
  void read(std::istream& X);

  // Salva um triangulo em formato SVG
  void save(std::ostream& X) const;

private:
  int x1, y1, x2, y2, x3, y3;
};

#endif // _SHAPE_H_
