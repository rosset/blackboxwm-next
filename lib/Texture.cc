// -*- mode: C++; indent-tabs-mode: nil; c-basic-offset: 2; -*-
// Texture.cc for Blackbox - an X11 Window manager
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

#include "Texture.hh"
#include "Display.hh"
#include "Pen.hh"
#include "Resource.hh"

#include <algorithm>

#include <X11/Xlib.h>
#include <cctype>
#include <utility>


void bt::Texture::setColor1(const bt::Color &new_color) {
  c1 = new_color;

  unsigned char r, g, b, rr, gg, bb;
  r = static_cast<unsigned char>(c1.red());
  g = static_cast<unsigned char>(c1.green());
  b = static_cast<unsigned char>(c1.blue());

  // calculate the light color
  rr = r + (r >> 1);
  gg = g + (g >> 1);
  bb = b + (b >> 1);
  if (rr < r)
    rr = ~0;
  if (gg < g)
    gg = ~0;
  if (bb < b)
    bb = ~0;
  lc.setRGB(rr, gg, bb);

  // calculate the shadow color
  rr = (r >> 2) + (r >> 1);
  gg = (g >> 2) + (g >> 1);
  bb = (b >> 2) + (b >> 1);
  if (rr > r)
    rr = 0;
  if (gg > g)
    gg = 0;
  if (bb > b)
    bb = 0;
  sc.setRGB(rr, gg, bb);
}


void bt::Texture::setDescription(const std::string &d) {
  descr = tolower(d);
  if (descr.find("parentrelative") != std::string::npos) {
    setTexture(bt::Texture::Type::Parent_Relative);
  } else {
    setTexture(static_cast<bt::Texture::Type>(0));

    if (descr.find("gradient") != std::string::npos) {
      addTexture(bt::Texture::Type::Gradient);
      if (descr.find("crossdiagonal") != std::string::npos)
        addTexture(bt::Texture::Type::CrossDiagonal);
      else if (descr.find("rectangle") != std::string::npos)
        addTexture(bt::Texture::Type::Rectangle);
      else if (descr.find("pyramid") != std::string::npos)
        addTexture(bt::Texture::Type::Pyramid);
      else if (descr.find("pipecross") != std::string::npos)
        addTexture(bt::Texture::Type::PipeCross);
      else if (descr.find("elliptic") != std::string::npos)
        addTexture(bt::Texture::Type::Elliptic);
      else if (descr.find("horizontal") != std::string::npos)
        addTexture(bt::Texture::Type::Horizontal);
      else if (descr.find("splitvertical") != std::string::npos)
        addTexture(bt::Texture::Type::SplitVertical);
      else if (descr.find("vertical") != std::string::npos)
        addTexture(bt::Texture::Type::Vertical);
      else
        addTexture(bt::Texture::Type::Diagonal);
    } else {
      addTexture(bt::Texture::Type::Solid);
    }

    if (descr.find("sunken") != std::string::npos)
      addTexture(bt::Texture::Type::Sunken);
    else if (descr.find("flat") != std::string::npos)
      addTexture(bt::Texture::Type::Flat);
    else
      addTexture(bt::Texture::Type::Raised);

    if (descr.find("interlaced") != std::string::npos)
      addTexture(bt::Texture::Type::Interlaced);

    if (descr.find("border") != std::string::npos)
      addTexture(bt::Texture::Type::Border);
  }
}


bt::Texture& bt::Texture::operator=(const bt::Texture &tt) {
  descr = tt.descr;

  c1 = tt.c1;
  c2 = tt.c2;
  bc = tt.bc;
  lc = tt.lc;
  sc = tt.sc;
  t  = tt.t;
  bw = tt.bw;

  return *this;
}


bt::Texture bt::textureResource(const Display &display,
                                unsigned int screen,
                                const bt::Resource &resource,
                                const std::string &name,
                                const std::string &className,
                                const std::string &defaultColor)
{
  Texture texture;

  std::string description = resource.read(name + ".appearance",
                                          className + ".Appearance",
                                          resource.read(name,
                                                        className));
  if (description.empty()) {
    // no such texture, use the default color in a flat solid texture
    texture.setDescription("flat solid");
    texture.setColor1(Color::namedColor(display, screen, defaultColor));
    return texture;
  }

  texture.setDescription(description);

  if (((static_cast<unsigned long>(texture.texture()) & std::to_underlying(bt::Texture::Type::Gradient)))
      || ((static_cast<unsigned long>(texture.texture()) & std::to_underlying(bt::Texture::Type::Interlaced)))) {
    std::string color1, color2;
    color1 = resource.read(name + ".color1",
                           className + ".Color1",
                           resource.read(name + ".color",
                                         className + ".Color",
                                         defaultColor));
    color2 = resource.read(name + ".color2",
                           className + ".Color2",
                           resource.read(name + ".colorTo",
                                         className + ".ColorTo",
                                         defaultColor));
    texture.setColor1(Color::namedColor(display, screen, color1));
    texture.setColor2(Color::namedColor(display, screen, color2));
  } else {
    std::string color1;
    color1 = resource.read(name + ".backgroundColor",
                           className + ".BackgroundColor",
                           resource.read(name + ".color",
                                         className + ".Color",
                                         defaultColor));
    texture.setColor1(Color::namedColor(display, screen, color1));
  }

  if ((static_cast<unsigned long>(texture.texture()) & std::to_underlying(bt::Texture::Type::Border))) {
    Color borderColor =
      Color::namedColor(display, screen,
                        resource.read(name + ".borderColor",
                                      className + ".BorderColor",
                                      "black"));
    texture.setBorderColor(borderColor);

    const std::string bstr =
      resource.read(name + ".borderWidth", className + ".BorderWidth", "1");
    unsigned int bw = static_cast<unsigned int>(strtoul(bstr.c_str(), 0, 0));
    texture.setBorderWidth(bw);
  }

  return texture;
}


bt::Texture bt::textureResource(const Display &display,
                                unsigned int screen,
                                const Resource &resource,
                                const std::string &name,
                                const std::string &className,
                                const Texture &defaultTexture)
{
  std::string description = resource.read(name + ".appearance",
                                          className + ".Appearance",
                                          resource.read(name,
                                                        className));
  if (description.empty()) {
    // no such texture, return the default
    return defaultTexture;
  }
  return textureResource(display, screen, resource, name, className);
}


void bt::drawTexture(unsigned int screen,
                     const Texture &texture,
                     Drawable drawable,
                     const Rect &trect,
                     const Rect &urect,
                     Pixmap pixmap) {
  Pen pen(screen, texture.color1());

  if (((static_cast<unsigned long>(texture.texture()) & std::to_underlying(bt::Texture::Type::Gradient))) && pixmap) {
    XCopyArea(pen.XDisplay(), pixmap, drawable, pen.gc(),
              urect.x() - trect.x(), urect.y() - trect.y(),
              urect.width(), urect.height(), urect.x(), urect.y());
    return;
  } else if (!((static_cast<unsigned long>(texture.texture()) & std::to_underlying(bt::Texture::Type::Solid)))) {
    XClearArea(pen.XDisplay(), drawable,
               urect.x(), urect.y(), urect.width(), urect.height(), False);
    return; // might be Parent_Relative or empty
  }

  XFillRectangle(pen.XDisplay(), drawable, pen.gc(),
                 urect.x(), urect.y(), urect.width(), urect.height());

  int bw = static_cast<int>(texture.borderWidth());
  if ((static_cast<unsigned long>(texture.texture()) & std::to_underlying(bt::Texture::Type::Border)) &&
      (trect.left() == urect.left() || trect.right() == urect.right() ||
       trect.top() == urect.top() || trect.bottom() == urect.bottom())) {
    Pen penborder(screen, texture.borderColor());
    penborder.setLineWidth(bw);
    XDrawRectangle(pen.XDisplay(), drawable, penborder.gc(),
                   trect.x() + bw / 2,  trect.y() + bw / 2,
                   trect.width() - bw, trect.height() - bw);
  }

  if ((static_cast<unsigned long>(texture.texture()) & std::to_underlying(bt::Texture::Type::Interlaced))) {
    Pen peninterlace(screen, texture.color2());
    int begin = trect.top()    + bw;
    while (begin < urect.top()) begin += 2;
    int end   = std::min(trect.bottom() - bw, urect.bottom());

    for (int i = begin; i <= end; i += 2)
      XDrawLine(pen.XDisplay(), drawable, peninterlace.gc(),
                std::max(trect.left()  + bw, urect.left()),  i,
                std::min(trect.right() - bw, urect.right()), i);
  }

  if ((trect.left()   + bw >= urect.left()  ||
       trect.right()  - bw <= urect.right() ||
       trect.top()    + bw >= urect.top()   ||
       trect.bottom() - bw <= urect.bottom())) {
    // draw bevel
    Pen penlight(screen, texture.lightColor());
    Pen penshadow(screen, texture.shadowColor());

    if ((static_cast<unsigned long>(texture.texture()) & std::to_underlying(bt::Texture::Type::Raised))) {
      XDrawLine(pen.XDisplay(), drawable, penshadow.gc(),
                trect.left() + bw,  trect.bottom() - bw,
                trect.right() - bw, trect.bottom() - bw);
      XDrawLine(pen.XDisplay(), drawable, penshadow.gc(),
                trect.right() - bw, trect.bottom() - bw,
                trect.right() - bw, trect.top() + bw);

      XDrawLine(pen.XDisplay(), drawable, penlight.gc(),
                trect.left() + bw, trect.top() + bw,
                trect.right() - bw, trect.top() + bw);
      XDrawLine(pen.XDisplay(), drawable, penlight.gc(),
                trect.left() + bw, trect.bottom() - bw,
                trect.left() + bw, trect.top() + bw);
    } else if ((static_cast<unsigned long>(texture.texture()) & std::to_underlying(bt::Texture::Type::Sunken))) {
      XDrawLine(pen.XDisplay(), drawable, penlight.gc(),
                trect.left() + bw,  trect.bottom() - bw,
                trect.right() - bw, trect.bottom() - bw);
      XDrawLine(pen.XDisplay(), drawable, penlight.gc(),
                trect.right() - bw, trect.bottom() - bw,
                trect.right() - bw, trect.top() + bw);

      XDrawLine(pen.XDisplay(), drawable, penshadow.gc(),
                trect.left() + bw,  trect.top() + bw,
                trect.right() - bw, trect.top() + bw);
      XDrawLine(pen.XDisplay(), drawable, penshadow.gc(),
                trect.left() + bw, trect.bottom() - bw,
                trect.left() + bw, trect.top() + bw);
    }
  }
}
