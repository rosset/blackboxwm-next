// test/BlackboxWindow.hh — minimal stub so test.cc can compile
// src/StackingList.cc (which dynamic_casts to BlackboxWindow in
// print_entity/dump) without dragging in the whole Window.cc →
// Screen.cc → Blackbox.cc dependency chain.
#ifndef __Window_hh
#define __Window_hh

#include "StackingList.hh"
#include <Unicode.hh>

class BlackboxWindow : public StackEntity {
public:
  // key function (defined out-of-line in BlackboxWindow.cc): emits
  // typeinfo/vtable so dynamic_cast<BlackboxWindow> in StackingList.cc's
  // print_entity() links without src/Window.cc.
  virtual ~BlackboxWindow(void);
  Window clientWindow(void) const { return windowID(); }
  bt::ustring title(void) const { return bt::ustring(); }
};

#endif // __Window_hh