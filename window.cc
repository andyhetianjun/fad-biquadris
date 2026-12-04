module;
#include <X11/Xlib.h>
export module xwindow;
import <iostream>;
import <string>;

const int NUMCOLOURS = 10;

export class Xwindow {
  Display *d;
  Window w;
  int s;
  GC gc;
  unsigned long colours[NUMCOLOURS];

  // copying a window not allowed, Xwindow owns display ptr d and dtor closes it 
  // a copy would be shallow so both windows would close same display causing crash
  // need to make our own copy ctor and copy assignment so compiler doesnt make one
  

  //private so nothing outside can call 
  // done so we can get bonus
  Xwindow(const Xwindow&);
  Xwindow &operator=(const Xwindow&);

 public:
  Xwindow(int width=500, int height=500);  // Constructor; displays the window.
  ~Xwindow();                              // Destructor; destroys the window.

  // Available colours.
  enum {White=0, Black, Red, Green, Blue, Cyan, Yellow, Magenta, Orange, Brown};

  // Draws a rectangle
  void fillRectangle(int x, int y, int width, int height, int colour=Black);

  // Draws a string
  void drawString(int x, int y, std::string msg);

  // added method: sends all pending drawing requests to X11 at once
  void flush();
};

