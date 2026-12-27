// -*- mode: C++; indent-tabs-mode: nil; c-basic-offset: 2; -*-
// Screen.hh for Blackbox - an X11 Window manager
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

#ifndef   __Screen_hh
#define   __Screen_hh

#include "StackingList.hh"
#include "blackbox.hh"

#include <Display.hh>
#include <EWMH.hh>
#include <EventHandler.hh>

#include <cstdio>

#include <list>
#include <memory>
#include <vector>

// forward declarations
class BlackboxWindow;
class Configmenu;
class Iconmenu;
class Rootmenu;
class Slit;
class Slitmenu;
class Toolbar;
class Toolbarmenu;
class Windowmenu;
class Workspace;
class Workspacemenu;

namespace bt {
  class ScreenInfo;
}


class BScreen : public bt::NoCopy, public bt::EventHandler {
private:
  bool managed, geom_visible;
  Pixmap geom_pixmap;
  Window geom_window;
  Window empty_window;
  Window no_focus_window;

  Atom wm_sn;
  Window wm_sn_owner;
  Window select_window;

  const bt::ScreenInfo& screen_info;
  Blackbox *_blackbox;
  std::unique_ptr<Configmenu> configmenu;
  std::unique_ptr<Iconmenu> _iconmenu;
  std::unique_ptr<Rootmenu> _rootmenu;
  std::unique_ptr<Slitmenu> _slitmenu;
  std::unique_ptr<Toolbarmenu> _toolbarmenu;
  std::unique_ptr<Windowmenu> _windowmenu;
  std::unique_ptr<Workspacemenu> _workspacemenu;

  using WindowList = std::list<std::unique_ptr<BlackboxWindow>>;
  WindowList windowList;
  StackingList _stackingList;
  unsigned int current_workspace;

  std::unique_ptr<Slit> _slit;
  std::unique_ptr<Toolbar> _toolbar;

  unsigned int geom_w, geom_h;

  bt::Rect usableArea;

  using StrutList = std::list<std::unique_ptr<bt::EWMH::Strut>>;
  StrutList strutList;
  using WorkspaceList = std::vector<std::unique_ptr<Workspace>>;
  WorkspaceList workspacesList;

  ScreenResource& _resource;

  void updateGeomWindow(void);

  bool parseMenuFile(FILE *file, Rootmenu *menu);

  void InitMenu(void);
  void LoadStyle(void);

  void manageWindow(Window w);
  void unmanageWindow(BlackboxWindow *win);
  bool focusFallback(const BlackboxWindow *win);

  void placeWindow(BlackboxWindow *win);
  bool cascadePlacement(bt::Rect& win, const bt::Rect& avail);
  bool centerPlacement(bt::Rect &win, const bt::Rect &avail);
  bool smartPlacement(unsigned int workspace, bt::Rect& win,
                      const bt::Rect& avail);
  unsigned int cascade_x, cascade_y;

  void updateAvailableArea(void);
  void updateWorkareaHint(void) const;

public:
  enum { Restart = 1, RestartOther, Exit, Shutdown, Execute, Reconfigure,
         SetStyle };

  BScreen(Blackbox *bb, unsigned int scrn);
  ~BScreen(void);

  inline bool isScreenManaged(void) const
  { return managed; }

  inline Window noFocusWindow() const
  { return no_focus_window; }

  inline Atom wmSelection() const
  { return wm_sn; }

  // information about the screen
  inline const bt::ScreenInfo &screenInfo(void) const
  { return screen_info; }
  inline unsigned int screenNumber(void) const
  { return screen_info.screenNumber(); }

  inline ScreenResource& resource(void)
  { return _resource; }
  inline void saveResource(void)
  { _blackbox->resource().save(*_blackbox); }

  inline Blackbox *blackbox(void) const
  { return _blackbox; }

  inline Rootmenu *rootmenu(void) const
  { return _rootmenu.get(); }
  inline Workspacemenu *workspacemenu(void) const
  { return _workspacemenu.get(); }
  inline Iconmenu *iconmenu(void) const
  { return _iconmenu.get(); }
  inline Slitmenu *slitmenu(void) const
  { return _slitmenu.get(); }
  inline Toolbarmenu *toolbarmenu(void) const
  { return _toolbarmenu.get(); }

  Windowmenu *windowmenu(BlackboxWindow *win);

  inline Slit *slit(void) const
  { return _slit.get(); }
  void createSlit(void);
  void destroySlit(void);

  inline Toolbar *toolbar(void) const
  { return _toolbar.get(); }
  void createToolbar(void);
  void destroyToolbar(void);

  Workspace *findWorkspace(unsigned int index) const;

  inline unsigned int workspaceCount(void) const
  { return workspacesList.size(); }
  inline unsigned int currentWorkspace(void) const
  { return current_workspace; }
  void setCurrentWorkspace(unsigned int id);
  void nextWorkspace(void);
  void prevWorkspace(void);

  const bt::Rect& availableArea(void);
  void addStrut(bt::EWMH::Strut *strut);
  void removeStrut(bt::EWMH::Strut *strut);
  void updateStrut(void);

  void updateClientListHint(void) const;
  void updateClientListStackingHint(void) const;
  void updateDesktopNamesHint(void) const;
  void readDesktopNames(void);

  void addWorkspace(void);
  void removeLastWorkspace(void);

  void addWindow(Window w);
  void releaseWindow(BlackboxWindow *win);
  BlackboxWindow* window(unsigned int workspace, unsigned int id);

  void raiseWindow(StackEntity *entity);
  void lowerWindow(StackEntity *entity);

  inline StackingList &stackingList()
  { return _stackingList; }
  void restackWindows(void);

  void addIcon(BlackboxWindow *win);
  void removeIcon(BlackboxWindow *win);
  BlackboxWindow *icon(unsigned int id);

  void nextFocus(void);
  void prevFocus(void);
  void raiseFocus(void);

  void propagateWindowName(const BlackboxWindow * const win);

  void reconfigure(void);
  void toggleFocusModel(FocusModel model);
  void rereadMenu(void);
  void shutdown(void);

  enum class GeometryType { Position, Size };
  void showGeometry(GeometryType type, const bt::Rect &rect);
  void hideGeometry(void);

  void clientMessageEvent(const XClientMessageEvent * const event) override;
  void buttonPressEvent(const XButtonEvent * const event) override;
  void propertyNotifyEvent(const XPropertyEvent * const event) override;
  void unmapNotifyEvent(const XUnmapEvent * const event) override;
};

#endif // __Screen_hh
