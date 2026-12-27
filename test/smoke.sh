#!/bin/sh
# test/smoke.sh for Blackbox - an X11 Window manager
#
# End-to-end smoke test against a real Xorg server: starts the freshly
# built WM on a spare VT-less X server (defaults to the running :0 with
# the lightdm auth cookie; override with DISPLAY/XAUTHORITY), manages an
# xterm, verifies the EWMH properties a compliant WM must set, closes
# the client, and checks the WM survives (regression test for the
# unmanageWindow use-after-free fixed in ab5154d).
#
# Usage:  ./test/smoke.sh [display]     (default :0)
# Env:    XAUTHORITY  auth file for the display (default /run/lightdm/root/:0)
#         BLACKBOX    path to the WM binary (default ../src/blackbox)

set -u

DISPLAY_NUM=${1:-:0}
export DISPLAY="$DISPLAY_NUM"
: "${XAUTHORITY:=/run/lightdm/root$DISPLAY_NUM}"
export XAUTHORITY
HERE=$(dirname "$0")
BLACKBOX=${BLACKBOX:-$HERE/../src/blackbox}

fail() { echo "smoke: FAIL: $*" >&2; exit 1; }

# No X server available (e.g. headless CI runner): skip instead of fail.
if ! xdpyinfo -display "$DISPLAY_NUM" >/dev/null 2>&1; then
  echo "smoke: SKIP: no X server on $DISPLAY_NUM"
  exit 0
fi

[ -x "$BLACKBOX" ] || fail "blackbox binary not found: $BLACKBOX (run make first)"
command -v xterm >/dev/null || fail "xterm not found"
command -v xprop >/dev/null || fail "xprop not found"

# clean state
pkill -x blackbox 2>/dev/null
sleep 1

"$BLACKBOX" -display "$DISPLAY_NUM" > /tmp/blackbox-smoke.log 2>&1 &
WM_PID=$!
sleep 3

kill -0 "$WM_PID" 2>/dev/null || fail "WM died at startup: $(cat /tmp/blackbox-smoke.log)"

# EWMH conformance: the WM must advertise itself on the root window
xprop -root _NET_SUPPORTING_WM_CHECK >/dev/null 2>&1 \
  || fail "root window missing _NET_SUPPORTING_WM_CHECK"
xprop -root _NET_NUMBER_OF_DESKTOPS >/dev/null 2>&1 \
  || fail "root window missing _NET_NUMBER_OF_DESKTOPS"

# manage a client window
xterm -geometry 80x24+50+50 &
XTerm_PID=$!
sleep 2

WIN=$(xwininfo -root -tree 2>/dev/null | awk '/"xterm"/{print $1; exit}')
[ -n "$WIN" ] || fail "xterm window not found in tree (WM did not reparent/manage it?)"

xprop -id "$WIN" _NET_WM_DESKTOP >/dev/null 2>&1 \
  || fail "managed xterm missing _NET_WM_DESKTOP"
xprop -id "$WIN" WM_STATE >/dev/null 2>&1 \
  || fail "managed xterm missing WM_STATE"

# close the client: this is the use-after-free regression trigger
kill "$XTerm_PID" 2>/dev/null
wait "$XTerm_PID" 2>/dev/null
sleep 2

kill -0 "$WM_PID" 2>/dev/null \
  || fail "WM crashed when client closed: $(cat /tmp/blackbox-smoke.log)"

kill "$WM_PID" 2>/dev/null
wait "$WM_PID" 2>/dev/null

echo "smoke: PASS (WM survived startup, EWMH check, client manage/unmanage)"