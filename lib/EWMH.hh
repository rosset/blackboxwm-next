// -*- mode: C++; indent-tabs-mode: nil; c-basic-offset: 2; -*-
// EWMH.hh for Blackbox - an X11 Window manager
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

#ifndef __EWMH_hh
#define __EWMH_hh

#include "Display.hh"
#include "Unicode.hh"
#include "Util.hh"

#include <string>
#include <vector>

namespace bt {

  class EWMH: public NoCopy {
  public:
    explicit EWMH(const Display &_display);

    using AtomList = std::vector<Atom>;
    using WindowList = std::vector<Window>;

    struct Strut {
      unsigned int left, right, top, bottom;
      inline Strut()
        : left(0), right(0), top(0), bottom(0)
      { }
    };

    struct StrutPartial {
      unsigned int left, right, top, bottom;
      unsigned int   left_start,   left_end;
      unsigned int  right_start,  right_end;
      unsigned int    top_start,    top_end;
      unsigned int bottom_start, bottom_end;
      inline StrutPartial()
        : left(0u), right(0u), top(0u), bottom(0u),
          left_start(0u),   left_end(0u),
          right_start(0u),  right_end(0u),
          top_start(0u),    top_end(0u),
          bottom_start(0u), bottom_end(0u)
      { }
    };

    inline Atom utf8String() const
    { return utf8_string; }

    // root window properties
    inline Atom supported() const
    { return net_supported; }
    inline Atom clientList() const
    { return net_client_list; }
    inline Atom clientListStacking() const
    { return net_client_list_stacking; }
    inline Atom numberOfDesktops() const
    { return net_number_of_desktops; }
    inline Atom desktopGeometry() const
    { return net_desktop_geometry; }
    inline Atom desktopViewport() const
    { return net_desktop_viewport; }
    inline Atom currentDesktop() const
    { return net_current_desktop; }
    inline Atom desktopNames() const
    { return net_desktop_names; }
    inline Atom activeWindow() const
    { return net_active_window; }
    inline Atom workarea() const
    { return net_workarea; }
    inline Atom supportingWMCheck() const
    { return net_supporting_wm_check; }
    inline Atom virtualRoots() const
    { return net_virtual_roots; }
    inline Atom desktopLayout() const
    { return net_desktop_layout; }
    inline Atom showingDesktop() const
    { return net_showing_desktop; }
    inline Atom wmFullPlacement() const
    { return net_wm_full_placement; }

    void setSupported(Window target, Atom atoms[], unsigned int count) const;
    bool readSupported(Window target, AtomList& atoms) const;
    void setClientList(Window target, WindowList& windows) const;
    bool readClientList(Window target, WindowList& windows) const;
    void setClientListStacking(Window target, WindowList& windows) const;
    bool readClientListStacking(Window target, WindowList& windows) const;
    void setNumberOfDesktops(Window target, unsigned int count) const;
    bool readNumberOfDesktops(Window target, unsigned int* number) const;
    void setDesktopGeometry(Window target,
                            unsigned int width, unsigned int height) const;
    bool readDesktopGeometry(Window target,
                             unsigned int* width, unsigned int* height) const;
    void setDesktopViewport(Window target, int x, int y) const;
    bool readDesktopViewport(Window target, int *x, int *y) const;
    void setCurrentDesktop(Window target, unsigned int number) const;
    bool readCurrentDesktop(Window target, unsigned int* number) const;
    void setDesktopNames(Window target,
                         const std::vector<bt::ustring> &names) const;
    bool readDesktopNames(Window target,
                          std::vector<bt::ustring> &names) const;
    void setShowingDesktop(Window target, bool flag) const;
    void setActiveWindow(Window target, Window data) const;
    void setWorkarea(Window target, unsigned long workareas[],
                     unsigned int count) const;
    void setSupportingWMCheck(Window target, Window data) const;
    bool readSupportingWMCheck(Window target, Window* window) const;
    void setVirtualRoots(Window target, WindowList &windows) const;
    bool readVirtualRoots(Window target, WindowList &windows) const;
    // void setDesktopLayout(Window target, ...) const;
    // void readDesktopLayout(Window target, ...) const;

    // other root messages
    inline Atom closeWindow() const
    { return net_close_window; }
    inline Atom moveresizeWindow() const
    { return net_moveresize_window; }
    inline Atom wmMoveResize() const
    { return net_wm_moveresize; }
    inline Atom restackWindow() const
    { return net_restack_window; }
    inline Atom requestFrameExtents() const
    { return net_request_frame_extents; }
    inline Atom startupID() const
    { return net_startup_id; }
    inline Atom startupInfo() const
    { return net_startup_info; }
    inline Atom startupInfoBegin() const
    { return net_startup_info_begin; }
    inline Atom systemTrayMessageData() const
    { return net_system_tray_message_data; }
    inline Atom systemTrayOpcode() const
    { return net_system_tray_opcode; }
    inline Atom systemTrayOrientation() const
    { return net_system_tray_orientation; }
    inline Atom systemtrayVisual() const
    { return net_system_tray_visual; }

    // application properties
    inline Atom wmName() const
    { return net_wm_name; }
    inline Atom wmVisibleName() const
    { return net_wm_visible_name; }
    inline Atom wmIconName() const
    { return net_wm_icon_name; }
    inline Atom wmVisibleIconName() const
    { return net_wm_visible_icon_name; }
    inline Atom wmDesktop() const
    { return net_wm_desktop; }

    inline Atom wmWindowType() const
    { return net_wm_window_type; }
    inline Atom wmWindowTypeCombo() const
    { return net_wm_window_type_combo; }
    inline Atom wmWindowTypeDesktop() const
    { return net_wm_window_type_desktop; }
    inline Atom wmWindowTypeDialog() const
    { return net_wm_window_type_dialog; }
    inline Atom wmWindowTypeDnd() const
    { return net_wm_window_type_dnd; }
    inline Atom wmWindowTypeDock() const
    { return net_wm_window_type_dock; }
    inline Atom wmWindowTypeDropdownMenu() const
    { return net_wm_window_type_dropdown_menu; }
    inline Atom wmWindowTypeMenu() const
    { return net_wm_window_type_menu; }
    inline Atom wmWindowTypeNormal() const
    { return net_wm_window_type_normal; }
    inline Atom wmWindowTypeNotification() const
    { return net_wm_window_type_notification; }
    inline Atom wmWindowTypePopupMenu() const
    { return net_wm_window_type_popup_menu; }
    inline Atom wmWindowTypeSplash() const
    { return net_wm_window_type_splash; }
    inline Atom wmWindowTypeToolbar() const
    { return net_wm_window_type_toolbar; }
    inline Atom wmWindowTypeTooltip() const
    { return net_wm_window_type_tooltip; }
    inline Atom wmWindowTypeUtility() const
    { return net_wm_window_type_utility; }

    inline Atom wmState() const
    { return net_wm_state; }
    inline Atom wmStateModal() const
    { return net_wm_state_modal; }
    inline Atom wmStateSticky() const
    { return net_wm_state_sticky; }
    inline Atom wmStateMaximizedVert() const
    { return net_wm_state_maximized_vert; }
    inline Atom wmStateMaximizedHorz() const
    { return net_wm_state_maximized_horz; }
    inline Atom wmStateShaded() const
    { return net_wm_state_shaded; }
    inline Atom wmStateSkipTaskbar() const
    { return net_wm_state_skip_taskbar; }
    inline Atom wmStateSkipPager() const
    { return net_wm_state_skip_pager; }
    inline Atom wmStateHidden() const
    { return net_wm_state_hidden; }
    inline Atom wmStateFullscreen() const
    { return net_wm_state_fullscreen; }
    inline Atom wmStateAbove() const
    { return net_wm_state_above; }
    inline Atom wmStateBelow() const
    { return net_wm_state_below; }
    inline Atom wmStateDemandsAttention() const
    { return net_wm_state_demands_attention; }
    inline Atom wmStateFocused() const
    { return net_wm_state_focused; }
    inline Atom wmStateRemove() const
    { return 0; }
    inline Atom wmStateAdd() const
    { return 1; }
    inline Atom wmStateToggle() const
    { return 2; }

    inline Atom wmAllowedActions() const
    { return net_wm_allowed_actions; }
    inline Atom wmActionAbove() const
    { return net_wm_action_above; }
    inline Atom wmActionBelow() const
    { return net_wm_action_below; }
    inline Atom wmActionChangeDesktop() const
    { return net_wm_action_change_desktop; }
    inline Atom wmActionClose() const
    { return net_wm_action_close; }
    inline Atom wmActionFullscreen() const
    { return net_wm_action_fullscreen; }
    inline Atom wmActionMaximizeHorz() const
    { return net_wm_action_maximize_horz; }
    inline Atom wmActionMaximizeVert() const
    { return net_wm_action_maximize_vert; }
    inline Atom wmActionMinimize() const
    { return net_wm_action_minimize; }
    inline Atom wmActionMove() const
    { return net_wm_action_move; }
    inline Atom wmActionResize() const
    { return net_wm_action_resize; }
    inline Atom wmActionShade() const
    { return net_wm_action_shade; }
    inline Atom wmActionStick() const
    { return net_wm_action_stick; }

    inline Atom wmStrut() const
    { return net_wm_strut; }
    inline Atom wmStrutPartial() const
    { return net_wm_strut_partial; }
    inline Atom wmIconGeometry() const
    { return net_wm_icon_geometry; }
    inline Atom wmIcon() const
    { return net_wm_icon; }
    inline Atom wmPid() const
    { return net_wm_pid; }
    inline Atom wmHandledIcons() const
    { return net_wm_handled_icons; }
    inline Atom wmUserTime() const
    { return net_wm_user_time; }
    inline Atom wmUserTimeWindow() const
    { return net_wm_user_time_window; }
    inline Atom wmFrameExtents() const
    { return net_frame_extents; }
    inline Atom wmOpaqueRegion() const
    { return net_wm_opaque_region; }
    inline Atom wmBypassCompositor() const
    { return net_wm_bypass_compositor; }
    inline Atom wmWindowOpacity() const
    { return net_wm_window_opacity; }

    void setWMName(Window target, const bt::ustring &name) const;
    bool readWMName(Window target, bt::ustring &name) const;
    void setWMVisibleName(Window target, const bt::ustring &name) const;
    bool readWMIconName(Window target, bt::ustring &name) const;
    void setWMVisibleIconName(Window target, const bt::ustring &name) const;
    void setWMDesktop(Window target, unsigned int desktop) const;
    bool readWMDesktop(Window target, unsigned int& desktop) const;
    bool readWMWindowType(Window target, AtomList& types) const;
    void setWMState(Window target, AtomList& atoms) const;
    bool readWMState(Window target, AtomList& states) const;
    void setWMAllowedActions(Window target, AtomList& atoms) const;
    bool readWMStrut(Window target, Strut* strut) const;
    bool readWMStrutPartial(Window target, StrutPartial* strut) const;
    bool readWMIconGeometry(Window target, int &x, int &y,
                            unsigned int &width, unsigned int &height) const;
    // bool readWMIcon(Window target, ...) const;
    void setWMPid(Window target, unsigned long pid) const;
    bool readWMPid(Window target, unsigned int &pid) const;
    // bool readWMHandledIcons(Window target, ...) const;
    bool readWMUserTime(Window target, Time &user_time) const;
    bool readWMUserTimeWindow(Window target, Window &window) const;
    // void readFrameExtents(Window target, ...) const;
    void setFrameExtents(Window target, Strut& borders) const;
    bool readStartupID(Window target, bt::ustring &id) const;
    void setStartupId(Window target, Window root) const;

    // Window Manager Protocols
    inline Atom wmPing() const
    { return net_wm_ping; }
    inline Atom wmSyncRequest() const
    { return net_wm_sync_request; }
    inline Atom wmSyncRequestCounter() const
    { return net_wm_sync_request_counter; }
    inline Atom wmFullscreenMonitors() const
    { return net_wm_fullscreen_monitors; }

    // utility
    void removeProperty(Window target, Atom atom) const;
    bool isSupportedWMWindowType(Atom atom) const;

    void setProperty(Window target, Atom type, Atom property,
                     const unsigned char *data, unsigned long count) const;

    bool getProperty(Window target, Atom type, Atom property,
                     unsigned char** data) const;
    bool getListProperty(Window target, Atom type, Atom property,
                         unsigned char** data, unsigned long* count) const;

  private:
    const Display &display;
    Atom utf8_string,
      net_active_window,
      net_client_list,
      net_client_list_stacking,
      net_close_window,
      net_current_desktop,
      net_desktop_geometry,
      net_desktop_layout,
      net_desktop_names,
      net_desktop_viewport,
      net_frame_extents,
      net_moveresize_window,
      net_number_of_desktops,
      net_request_frame_extents,
      net_restack_window,
      net_showing_desktop,
      net_startup_id,
      net_startup_info,
      net_startup_info_begin,
      net_supported,
      net_supporting_wm_check,
      net_system_tray_message_data,
      net_system_tray_opcode,
      net_system_tray_orientation,
      net_system_tray_visual,
      net_virtual_roots,
      net_wm_action_above,
      net_wm_action_below,
      net_wm_action_change_desktop,
      net_wm_action_close,
      net_wm_action_fullscreen,
      net_wm_action_maximize_horz,
      net_wm_action_maximize_vert,
      net_wm_action_minimize,
      net_wm_action_move,
      net_wm_action_resize,
      net_wm_action_shade,
      net_wm_action_stick,
      net_wm_allowed_actions,
      net_wm_bypass_compositor,
      net_wm_desktop,
      net_wm_full_placement,
      net_wm_fullscreen_monitors,
      net_wm_handled_icons,
      net_wm_icon,
      net_wm_icon_geometry,
      net_wm_icon_name,
      net_wm_moveresize,
      net_wm_name,
      net_wm_opaque_region,
      net_wm_pid,
      net_wm_ping,
      net_wm_state,
      net_wm_state_above,
      net_wm_state_below,
      net_wm_state_demands_attention,
      net_wm_state_focused,
      net_wm_state_fullscreen,
      net_wm_state_hidden,
      net_wm_state_maximized_horz,
      net_wm_state_maximized_vert,
      net_wm_state_modal,
      net_wm_state_shaded,
      net_wm_state_skip_pager,
      net_wm_state_skip_taskbar,
      net_wm_state_sticky,
      net_wm_strut,
      net_wm_strut_partial,
      net_wm_sync_request,
      net_wm_sync_request_counter,
      net_wm_user_time,
      net_wm_user_time_window,
      net_wm_visible_icon_name,
      net_wm_visible_name,
      net_wm_window_opacity,
      net_wm_window_type,
      net_wm_window_type_combo,
      net_wm_window_type_desktop,
      net_wm_window_type_dialog,
      net_wm_window_type_dnd,
      net_wm_window_type_dock,
      net_wm_window_type_dropdown_menu,
      net_wm_window_type_menu,
      net_wm_window_type_normal,
      net_wm_window_type_notification,
      net_wm_window_type_popup_menu,
      net_wm_window_type_splash,
      net_wm_window_type_toolbar,
      net_wm_window_type_tooltip,
      net_wm_window_type_utility,
      net_workarea;
  };

} // namespace bt

#endif // __EWMH_hh
