// -*- mode: C++; indent-tabs-mode: nil; c-basic-offset: 2; -*-
// PixmapCache.cc for Blackbox - an X11 Window manager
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


#include "gettext.h"
#include "PixmapCache.hh"
#include "Display.hh"
#include "Image.hh"
#include "Texture.hh"

#include <X11/Xlib.h>
#include <assert.h>
#include <cstdio>

#include <algorithm>
#include <cstddef>
#include <functional>
#include <unordered_map>
#include <utility>

// #define PIXMAPCACHE_DEBUG


namespace bt {

  class RealPixmapCache {
  public:
    RealPixmapCache(const Display &display);
    ~RealPixmapCache(void);

    Pixmap find(unsigned int screen,
                const Texture &texture,
                unsigned int width, unsigned int height,
                Pixmap old_pixmap = 0ul);
    void release(Pixmap pixmap);

    void clear(bool force);

    struct CacheKey {
      unsigned int screen;
      unsigned int width;
      unsigned int height;
      Texture::Type texture;
      unsigned int borderWidth;
      int c1r, c1g, c1b;
      int c2r, c2g, c2b;
      int bcr, bcg, bcb;
      int lcr, lcg, lcb;
      int scr, scg, scb;

      inline bool operator==(const CacheKey &x) const {
        return screen == x.screen && width == x.width && height == x.height &&
               texture == x.texture && borderWidth == x.borderWidth &&
               c1r == x.c1r && c1g == x.c1g && c1b == x.c1b &&
               c2r == x.c2r && c2g == x.c2g && c2b == x.c2b &&
               bcr == x.bcr && bcg == x.bcg && bcb == x.bcb &&
               lcr == x.lcr && lcg == x.lcg && lcb == x.lcb &&
               scr == x.scr && scg == x.scg && scb == x.scb;
      }
    };

    struct CacheKeyHash {
      std::size_t operator()(const CacheKey &k) const {
        std::size_t h = std::hash<unsigned int>()(k.screen);
        h = h * 31 + std::hash<unsigned int>()(k.width);
        h = h * 31 + std::hash<unsigned int>()(k.height);
        h = h * 31 + std::hash<unsigned long>()(static_cast<unsigned long>(k.texture));
        h = h * 31 + std::hash<unsigned int>()(k.borderWidth);
        h = h * 31 + std::hash<int>()(k.c1r) * 73856093;
        h = h * 31 + std::hash<int>()(k.c1g) * 19349663;
        h = h * 31 + std::hash<int>()(k.c1b) * 83492791;
        h = h * 31 + std::hash<int>()(k.c2r) * 2971215073u;
        h = h * 31 + std::hash<int>()(k.c2g) * 35422987;
        h = h * 31 + std::hash<int>()(k.c2b) * 2246822519u;
        h = h * 31 + std::hash<int>()(k.bcr) * 668265263u;
        h = h * 31 + std::hash<int>()(k.bcg) * 374761393u;
        h = h * 31 + std::hash<int>()(k.bcb) * 2654435761u;
        h = h * 31 + std::hash<int>()(k.lcr) * 2246822519u;
        h = h * 31 + std::hash<int>()(k.lcg) * 668265263u;
        h = h * 31 + std::hash<int>()(k.lcb) * 374761393u;
        h = h * 31 + std::hash<int>()(k.scr) * 2654435761u;
        h = h * 31 + std::hash<int>()(k.scg) * 2246822519u;
        h = h * 31 + std::hash<int>()(k.scb) * 668265263u;
        return h;
      }
    };

    struct CacheItem {
      const Texture texture;
      const unsigned int screen;
      const unsigned int width;
      const unsigned int height;
      Pixmap pixmap;
      unsigned int count;

      inline CacheItem(void)
        : screen(~0u), width(0u), height(0u),
          pixmap(0ul), count(0u)
      { }
      inline CacheItem(const unsigned int s, const Texture &t,
                       const unsigned int w, const unsigned int h)
        : texture(t), screen(s), width(w), height(h),
          pixmap(0ul), count(1u)
      { }
    };

    inline CacheKey makeKey(const Texture &t, unsigned int screen,
                            unsigned int width, unsigned int height) {
      CacheKey k;
      k.screen = screen;
      k.width = width;
      k.height = height;
      k.texture = t.texture();
      k.borderWidth = t.borderWidth();
      const Color &c1 = t.color1(), &c2 = t.color2(), &bc = t.borderColor();
      const Color &lc = t.lightColor(), &sc = t.shadowColor();
      k.c1r = c1.red();   k.c1g = c1.green(); k.c1b = c1.blue();
      k.c2r = c2.red();   k.c2g = c2.green(); k.c2b = c2.blue();
      k.bcr = bc.red();   k.bcg = bc.green(); k.bcb = bc.blue();
      k.lcr = lc.red();   k.lcg = lc.green(); k.lcb = lc.blue();
      k.scr = sc.red();   k.scg = sc.green(); k.scb = sc.blue();
      return k;
    }

    const Display &_display;

    using Cache = std::unordered_map<CacheKey, CacheItem, CacheKeyHash>;
    Cache cache;
    std::unordered_map<Pixmap, CacheKey> pixmapToKey;
  };


  static RealPixmapCache *realpixmapcache = 0;
  static unsigned long maxmem_usage = 2ul*1024ul*1024ul; // 2mb default
  static unsigned long mem_usage = 0ul;


  void createPixmapCache(const Display &display) {
    assert(realpixmapcache == 0);
    realpixmapcache = new RealPixmapCache(display);
  }


  void destroyPixmapCache(void) {
    delete realpixmapcache;
    realpixmapcache = 0;

    assert(mem_usage == 0ul);
  }

} // namespace bt


bt::RealPixmapCache::RealPixmapCache(const Display &display)
  : _display(display)
{ }


bt::RealPixmapCache::~RealPixmapCache(void)
{ clear(true); }


Pixmap bt::RealPixmapCache::find(unsigned int screen,
                                 const Texture &texture,
                                 unsigned int width, unsigned int height,
                                 Pixmap old_pixmap) {
  release(old_pixmap);

  if (static_cast<unsigned long>(texture.texture()) == (std::to_underlying(Texture::Type::Flat) | std::to_underlying(Texture::Type::Solid)))
    return None;

  if (texture.texture() == Texture::Type::Parent_Relative)
    return ParentRelative;

  Pixmap p;
  // find one in the cache
  const CacheKey key = makeKey(texture, screen, width, height);
  Cache::iterator it = cache.find(key);

  if (it != cache.end()) {
    // found
    ++(it->second.count);

    p = it->second.pixmap;

    // re-register the pixmap: release(old_pixmap) above may have erased
    // its pixmapToKey entry, and without this the cache loses track of
    // a pixmap the caller is actively holding (clear(false) can then
    // free it out from under the caller)
    pixmapToKey.emplace(p, key);

#ifdef PIXMAPCACHE_DEBUG
    fprintf(stderr, gettext("bt::PixmapCache: use %08lx %4ux%4u, count %4u\n"),
            it->second.pixmap, width, height, it->second.count);
#endif // PIXMAPCACHE_DEBUG
  } else {
    Image image(width, height);
    p = image.render(_display, screen, texture);

    if (p) {
      CacheItem item(screen, texture, width, height);
      item.pixmap = p;

#ifdef PIXMAPCACHE_DEBUG
      fprintf(stderr,
              gettext("bt::PixmapCache: add %08lx %4ux%4u\n"
                      "                 mem %8lu max %8lu\n"),
              p, width, height, mem_usage, maxmem_usage);
#endif // PIXMAPCACHE_DEBUG

      cache.emplace(key, std::move(item));
      pixmapToKey.emplace(p, key);

      // keep track of memory usage server side
      const unsigned long mem =
        ( ( width * height ) * (_display.screenInfo(screen).depth() / 8 ) );
      mem_usage += mem;
      if (mem_usage > maxmem_usage)
        clear(false);

#ifdef PIXMAPCACHE_DEBUG
      if (mem_usage > maxmem_usage) {
        fprintf(stderr,
                gettext("bt::PixmapCache: maximum size (%lu kb) exceeded\n"
                        "bt::PixmapCache: current size: %lu kb\n"),
                maxmem_usage / 1024, mem_usage / 1024);
      }
#endif // PIXMAPCACHE_DEBUG
    }
  }

  return p;
}


void bt::RealPixmapCache::release(Pixmap pixmap) {
  if (!pixmap || pixmap == ParentRelative)
    return;

  auto pit = pixmapToKey.find(pixmap);
  if (pit == pixmapToKey.end())
    return; // pixmap was already freed by clear() or never cached

  Cache::iterator it = cache.find(pit->second);
  assert(it != cache.end() && it->second.count > 0);

  // decrement the refcount
  --(it->second.count);

  if (it->second.count == 0)
    pixmapToKey.erase(pit);

#ifdef PIXMAPCACHE_DEBUG
  fprintf(stderr, gettext("bt::PixmapCache: rel %08lx %4ux%4u, count %4u\n"),
          it->second.pixmap, it->second.width, it->second.height, it->second.count);
#endif // PIXMAPCACHE_DEBUG
}


void bt::RealPixmapCache::clear(bool force) {
  if (cache.empty())
    return; // nothing to do

#ifdef PIXMAPCACHE_DEBUG
  fprintf(stderr, gettext("bt::PixmapCache: clearing cache, %u entries\n"),
          cache.size());
#endif // PIXMAPCACHE_DEBUG

  auto it = cache.begin();
  while (it != cache.end()) {
    if (it->second.count != 0 && !force) {
#ifdef PIXMAPCACHE_DEBUG
      fprintf(stderr, gettext("bt::PixmapCache: skp %08lx %4ux%4u, count %4u\n"),
              it->second.pixmap, it->second.width, it->second.height, it->second.count);
#endif // PIXMAPCACHE_DEBUG

      ++it;
      continue;
    }

#ifdef PIXMAPCACHE_DEBUG
    fprintf(stderr, gettext("bt::PixmapCache: fre %08lx %4ux%4u\n"),
            it->second.pixmap, it->second.width, it->second.height);
#endif // PIXMAPCACHE_DEBUG

    // keep track of memory usage server side
    const unsigned long mem =
      ( ( it->second.width * it->second.height ) *
        (_display.screenInfo(it->second.screen).depth() / 8 ) );
    assert(mem <= mem_usage);
    mem_usage -= mem;

    // free pixmap
    XFreePixmap(_display.XDisplay(), it->second.pixmap);

    // remove from cache
    pixmapToKey.erase(it->second.pixmap);
    it = cache.erase(it);
  }

#ifdef PIXMAPCACHE_DEBUG
  fprintf(stderr,
          gettext("bt::PixmapCache: cleared, %u entries remain\n"
                  "                 mem %8lu max %8lu\n"),
          cache.size(), mem_usage, maxmem_usage);
#endif // PIXMAPCACHE_DEBUG
}


unsigned long bt::PixmapCache::cacheLimit(void)
{ return maxmem_usage / 1024; }


void bt::PixmapCache::setCacheLimit(unsigned long limit)
{ maxmem_usage = limit * 1024; }


unsigned long bt::PixmapCache::memoryUsage(void)
{ return mem_usage / 1024; }


Pixmap bt::PixmapCache::find(unsigned int screen,
                             const Texture &texture,
                             unsigned int width, unsigned int height,
                             Pixmap old_pixmap)
{ return realpixmapcache->find(screen, texture, width, height, old_pixmap); }


void bt::PixmapCache::release(Pixmap pixmap)
{ realpixmapcache->release(pixmap); }


void bt::PixmapCache::clearCache(void)
{ realpixmapcache->clear(false); }
