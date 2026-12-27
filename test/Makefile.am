# test/Makefile.am for Blackbox - an X11 Window manager
# Unit tests for libbt: Rect, StackingList, Resource (Xrm), Unicode.
# Compiled with -Wall -Wextra -Werror so the suite doubles as a GCC 16 /
# C++23 conformance check for the tested headers and translation units.

AM_CPPFLAGS =		-include config.h \
			-I$(top_srcdir)/test -I$(top_srcdir) -I$(top_srcdir)/lib -I$(top_srcdir)/src \
			$(X11_CFLAGS) $(XEXT_CFLAGS) $(XFT_CFLAGS)

AM_CXXFLAGS =		-Wall -Wextra -Werror

TEST_SCRIPTS = smoke.sh
TESTS = $(TEST_SCRIPTS)
noinst_PROGRAMS =	test
check_PROGRAMS =	test
# test/ comes first so the stub Window.hh shadows src/Window.hh for
# StackingList.cc (avoids the Window.cc -> Screen.cc -> Blackbox.cc chain).
test_SOURCES	=	test.cc \
			BlackboxWindow.cc \
			$(top_srcdir)/src/StackingList.cc
test_DEPENDENCIES	= $(top_builddir)/lib/libbt.la
test_LDADD		= $(top_builddir)/lib/libbt.la $(X11_LIBS)

# `make check` runs the suite via libtool so it finds libbt without
# installing anything.
check:
	$(AM_V_CC)$(LIBTOOL) $(AM_V_lt) --tag=CXX $(AM_LIBTOOLFLAGS) \
	$(LIBTOOLFLAGS) --mode=execute $(abs_builddir)/test

.PHONY: check