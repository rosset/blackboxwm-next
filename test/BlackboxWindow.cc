// test/BlackboxWindow.cc — key function for the test stub BlackboxWindow
// (see test/Window.hh).  Out-of-line virtual dtor so the compiler emits
// typeinfo for BlackboxWindow, which StackingList.cc's dynamic_cast needs.
#include "Window.hh"

BlackboxWindow::~BlackboxWindow(void) { }