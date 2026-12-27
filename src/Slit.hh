// -*- mode: C++; indent-tabs-mode: nil; c-basic-offset: 2; -*-
// Slit.hh for Blackbox - an X11 Window manager
// Copyright (c) 2001 - 2005 Sean 'Shaleh' Perry <shaleh@debian.org>
// Copyright (c) 1997 - 2000, 2002 - 2005
//         Bradley T Hughes <bhughes at trolltech.com>
//
// Permission is hereby granted, free of charge, to any person obtaining a
// copy of this software and associated documentation files (the "Software"),
// to deal in the Software without restriction, including without limitation
// the rights to use, copy, modify, merge, publish, distribute, sublicense,
// and/or sell copies of the Software, and to permit persons to whom the
// Software is furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL
// THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
// FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
// DEALINGS IN THE SOFTWARE.

#ifndef   __Slit_hh
#define   __Slit_hh

#include <Util.hh>

#include <list>
#include <memory>

#include "BlackboxResource.hh"
#include "Screen.hh"

class Slit : public StackEntity, public bt::TimeoutHandler,
             public bt::EventHandler, public bt::NoCopy
{
public:
  struct SlitClient {
    Window window;
    Window client_window;
    Window icon_window;
    bt::Rect rect;
  };

private:
  using SlitClientList = std::list<std::unique_ptr<SlitClient>>;

  bool hidden;
  Display *display;

  Blackbox *blackbox;
  BScreen *screen;
  std::unique_ptr<bt::Timer> timer;
  bt::EWMH::Strut strut;

  SlitClientList clientList;

  struct SlitFrame {
    Pixmap pixmap;
    Window window;

    int x_hidden, y_hidden;
    bt::Rect rect;
  } frame;

  void updateStrut(void);

public:
  Slit(BScreen *scr);
  virtual ~Slit(void);

  bool isHidden(void) const { return hidden; }

  // StackEntity interface
  Window windowID(void) const override { return frame.window; }

  unsigned int exposedWidth(void) const;
  unsigned int exposedHeight(void) const;

  void addClient(Window w);
  void removeClient(SlitClient *client, bool remap = True);
  void removeClient(Window w, bool remap = True);
  void reconfigure(void);
  void updateSlit(void);
  void reposition(void);
  void shutdown(void);
  void toggleAutoHide(void);

  // EventHandler interface
  void buttonPressEvent(const XButtonEvent * const event) override;
  void enterNotifyEvent(const XCrossingEvent * const /*unused*/) override;
  void leaveNotifyEvent(const XCrossingEvent * const /*unused*/) override;
  void configureRequestEvent(const XConfigureRequestEvent * const event);
  void unmapNotifyEvent(const XUnmapEvent * const event) override;
  void reparentNotifyEvent(const XReparentEvent * const event) override;
  void exposeEvent(const XExposeEvent * const event) override;

  void timeout(bt::Timer *) override;

  enum class Direction { Vertical = 1, Horizontal };
  enum class Placement { TopLeft = 1, CenterLeft, BottomLeft,
                         TopCenter, BottomCenter,
                         TopRight, CenterRight, BottomRight };

  Direction direction(void) const;
  Placement placement(void) const;
};

#endif // __Slit_hh
