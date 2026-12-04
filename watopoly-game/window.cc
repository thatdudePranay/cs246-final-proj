module;
#include <X11/Xlib.h>
export module xwindow;
import <iostream>;
import <string>;

export class Xwindow {
  Display *d;
  Window w;
  int s;
  GC gc;
  XFontStruct *smallFont = nullptr;
  XFontStruct *mediumFont = nullptr;
  XFontStruct *largeFont = nullptr;
  
  static constexpr int ColourCount = 24;
  unsigned long colours[ColourCount];
  

  // dont wanna use del-youknow what to get the bonus so we have the unwanted big 5 in private here
  // See cppreference, "The rule of three/five/zero", Rule of three: https://en.cppreference.com/cpp/language/rule_of_three
  // "Classes that manage non-copyable resources through copyable handles may have 
  //      to declare copy assignment and copy constructor private and not provide their definitions"
  Xwindow(const Xwindow&);
  Xwindow &operator=(const Xwindow&);

 public:
  Xwindow(int width=500, int height=500);  // Constructor, displays the window
  ~Xwindow();                              // Destructor, destroys the window

  // Available colours.
  static constexpr int White = 0;
  static constexpr int Black = 1;
  static constexpr int Red = 2;
  static constexpr int Green = 3;
  static constexpr int Blue = 4;
  static constexpr int Cyan = 5;
  static constexpr int Yellow = 6;
  static constexpr int Magenta = 7;
  static constexpr int Orange = 8;
  static constexpr int Brown = 9;
  static constexpr int BoardGreen = 10;
  static constexpr int TileCream = 11;
  static constexpr int Charcoal = 12;
  static constexpr int Gold = 13;
  static constexpr int ForestGreen = 14;
  static constexpr int MortgageRed = 15;
  
  // colours for player pieces
  static constexpr int LightGreen = 16;
  static constexpr int LightBlue = 17;
  static constexpr int LightRed = 18;
  static constexpr int LightOrange = 19;
  static constexpr int LightPurple = 20;
  static constexpr int LightYellow = 21;
  static constexpr int LightCyan = 22;
  static constexpr int LightBrown = 23;

  // Draws a rectangle
  void fillRectangle(int x, int y, int width, int height, int colour=Black);

  // Draws a string
  void drawString(int x, int y, std::string msg);
  void drawString(int x, int y, std::string msg, int colour, int fontSize);
  void flush();
};

