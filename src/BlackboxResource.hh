// -*- mode: C++; indent-tabs-mode: nil; c-basic-offset: 2; -*-
// BlackboxResource.hh for Blackbox - an X11 Window manager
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

#ifndef   __BlackboxResource_hh
#define   __BlackboxResource_hh

#include "ScreenResource.hh"

#include <Timer.hh>
#include <Util.hh>

#include <memory>
#include <vector>

class Blackbox;

enum class FocusModel {
  Sloppy,
  ClickToFocus
};

enum class WindowPlacementPolicy {
  RowSmartPlacement = 400,
  ColSmartPlacement,
  CenterPlacement,
  CascadePlacement,
  LeftRight,
  RightLeft,
  TopBottom,
  BottomTop
};

struct Cursors {
  Cursor pointer;
  Cursor move;
  Cursor resize_top_left;
  Cursor resize_bottom_left;
  Cursor resize_top_right;
  Cursor resize_bottom_right;
};

class BlackboxResource: public bt::NoCopy {
private:
  std::vector<std::unique_ptr<ScreenResource>> screen_resources;

  Cursors _cursors;

  std::string menu_file, style_file, rc_file;
  Time double_click_interval;
  bt::timeval auto_raise_delay;

  FocusModel focus_model;
  int window_placement_policy;
  int row_direction, col_direction;
  bool ignore_shaded;
  bool auto_raise;
  bool click_raise;
  bool opaque_move;
  bool opaque_resize;
  bool full_max;
  bool focus_new_windows;
  bool focus_last_window_on_workspace;
  bool allow_scroll_lock;
  bool change_workspace_with_mouse_wheel;
  bool shade_window_with_mouse_wheel;
  bool toolbar_actions_with_mouse_wheel;
  unsigned int edge_snap_threshold;
  unsigned int window_snap_threshold;

public:
  BlackboxResource(const std::string& rc);
  ~BlackboxResource();

  void load(Blackbox& blackbox);
  void save(Blackbox& blackbox);

  inline ScreenResource &screenResource(unsigned int screen)
  { return *screen_resources[screen]; }

  inline const Cursors &cursors() const
  { return _cursors; }

  inline const char* rcFilename() const
  { return rc_file.c_str(); }
  inline const char* menuFilename() const
  { return menu_file.c_str(); }
  inline const char* styleFilename() const
  { return style_file.c_str(); }

  inline void saveStyleFilename(const std::string& name)
  { style_file = name; }

  inline Time doubleClickInterval() const
  { return double_click_interval; }
  inline const bt::timeval& autoRaiseDelay() const
  { return auto_raise_delay; }

  // window focus model
  inline FocusModel focusModel() const
  { return focus_model; }
  inline void setFocusModel(FocusModel fm)
  { focus_model = fm; }

  inline bool autoRaise() const
  { return auto_raise; }
  inline void setAutoRaise(bool b = true)
  { auto_raise = b; }

  inline bool clickRaise() const
  { return click_raise; }
  inline void setClickRaise(bool b = true)
  { click_raise = b; }

  // window placement
  inline int windowPlacementPolicy() const
  { return window_placement_policy; }
  inline void setWindowPlacementPolicy(int p)
  { window_placement_policy = p;    }

  inline int rowPlacementDirection() const
  { return row_direction; }
  inline void setRowPlacementDirection(int d)
  { row_direction = d; }

  inline int colPlacementDirection() const
  { return col_direction; }
  inline void setColPlacementDirection(int d)
  { col_direction = d;       }

  inline bool placementIgnoresShaded() const
  { return ignore_shaded; }
  inline void setPlacementIgnoresShaded(bool f)
  { ignore_shaded = f; }

  // other window options
  inline bool opaqueMove() const
  { return opaque_move; }
  inline void setOpaqueMove(bool b = true)
  { opaque_move = b; }

  inline bool opaqueResize() const
  { return opaque_resize; }
  inline void setOpaqueResize(bool b = true)
  { opaque_resize = b; }

  inline bool fullMaximization() const
  { return full_max; }
  inline void setFullMaximization(bool b = true)
  { full_max = b; }

  inline bool focusNewWindows() const
  { return focus_new_windows; }
  inline void setFocusNewWindows(bool b = true)
  { focus_new_windows = b; }

  inline bool focusLastWindowOnWorkspace() const
  { return focus_last_window_on_workspace; }
  inline void setFocusLastWindowOnWorkspace(bool b = true)
  { focus_last_window_on_workspace = b; }

  inline bool changeWorkspaceWithMouseWheel() const
  { return change_workspace_with_mouse_wheel; }
  inline void setChangeWorkspaceWithMouseWheel(bool b = true)
  { change_workspace_with_mouse_wheel = b; }

  inline bool shadeWindowWithMouseWheel() const
  { return shade_window_with_mouse_wheel; }
  inline void setShadeWindowWithMouseWheel(bool b = true)
  { shade_window_with_mouse_wheel = b; }

  inline bool toolbarActionsWithMouseWheel() const
  { return toolbar_actions_with_mouse_wheel; }
  inline void setToolbarActionsWithMouseWheel(bool b = true)
  { toolbar_actions_with_mouse_wheel = b; }

  inline bool allowScrollLock() const
  { return allow_scroll_lock; }
  inline void setAllowScrollLock(bool a)
  { allow_scroll_lock = a; }

  inline unsigned int edgeSnapThreshold() const
  { return edge_snap_threshold; }
  inline void setEdgeSnapThreshold(unsigned int t)
  { edge_snap_threshold = t; }

  inline unsigned int windowSnapThreshold() const
  { return window_snap_threshold; }
  inline void setWindowSnapThreshold(unsigned int t)
  { window_snap_threshold = t; }
};

#endif
