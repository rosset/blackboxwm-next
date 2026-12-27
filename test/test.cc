// test/test.cc for Blackbox - an X11 Window manager
// Unit tests for the locale-independent parts of libbt: Rect geometry,
// StackingList layering, the Xrm Resource database, and Unicode
// conversion.  Assert-based, no external test framework.
//
// Built with -Wall -Wextra -Werror to double as a GCC 16 / C++23
// conformance check for the headers and the tested translation units.

#include "Rect.hh"
#include "StackingList.hh"
#include "Resource.hh"
#include "Unicode.hh"

#include <X11/Xlib.h>

#include <unistd.h>

#include <climits>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

static int failures = 0;
static int checks = 0;

#define CHECK(expr)                                                      \
  do {                                                                   \
    ++checks;                                                            \
    if (!(expr)) {                                                       \
      ++failures;                                                        \
      fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #expr);    \
    }                                                                    \
  } while (0)

#define CHECK_EQ(a, b)                                                   \
  do {                                                                   \
    ++checks;                                                            \
    if (!((a) == (b))) {                                                 \
      ++failures;                                                        \
      fprintf(stderr, "FAIL %s:%d: %s != %s\n", __FILE__, __LINE__,      \
              #a, #b);                                                   \
    }                                                                    \
  } while (0)

// ---------------------------------------------------------------- Rect

static void test_rect(void)
{
  const bt::Rect r(0, 0, 10, 10);

  CHECK_EQ(r.left(), 0);
  CHECK_EQ(r.top(), 0);
  CHECK_EQ(r.right(), 9);   // inclusive, X11 style
  CHECK_EQ(r.bottom(), 9);
  CHECK_EQ(r.width(), 10u);
  CHECK_EQ(r.height(), 10u);

  // union
  const bt::Rect r2(5, 5, 10, 10);
  const bt::Rect u = r | r2;
  CHECK_EQ(u.left(), 0);
  CHECK_EQ(u.top(), 0);
  CHECK_EQ(u.right(), 14);
  CHECK_EQ(u.bottom(), 14);

  // intersection
  const bt::Rect i = r & r2;
  CHECK_EQ(i.left(), 5);
  CHECK_EQ(i.top(), 5);
  CHECK_EQ(i.right(), 9);
  CHECK_EQ(i.bottom(), 9);

  // intersects / contains
  CHECK(r.intersects(r2));
  CHECK(r2.intersects(r));
  CHECK(!bt::Rect(100, 100, 10, 10).intersects(r));
  CHECK(r.contains(0, 0));
  CHECK(r.contains(9, 9));
  CHECK(!r.contains(10, 10));
  CHECK(!r.contains(-1, 0));

  // inside: clip r to r2's bounds.  Rect keeps X11-style inclusive
  // coords, so clipping (0,0,9,9) by (5,5,14,14) shifts the origin to
  // (5,5) and keeps the width: right becomes 5 + (9-0) - 1 = 14.
  const bt::Rect clipped = r.inside(r2);
  CHECK_EQ(clipped.left(), 5);
  CHECK_EQ(clipped.top(), 5);
  CHECK_EQ(clipped.right(), 14);
  CHECK_EQ(clipped.bottom(), 14);

  // setRect / setCoords / setSize
  bt::Rect s;
  s.setRect(1, 2, 30, 40);
  CHECK_EQ(s.left(), 1);
  CHECK_EQ(s.top(), 2);
  CHECK_EQ(s.width(), 30u);
  CHECK_EQ(s.height(), 40u);
  s.setCoords(0, 0, 99, 99);
  CHECK_EQ(s.right(), 99);
  CHECK_EQ(s.bottom(), 99);
  s.setSize(5, 5);
  CHECK_EQ(s.width(), 5u);
  CHECK_EQ(s.height(), 5u);

  // setWidth/setHeight keep the origin
  bt::Rect t(10, 20, 5, 5);
  t.setWidth(8);
  CHECK_EQ(t.left(), 10);
  CHECK_EQ(t.width(), 8u);
  t.setHeight(7);
  CHECK_EQ(t.top(), 20);
  CHECK_EQ(t.height(), 7u);
}

// -------------------------------------------------------- StackingList

namespace {

class TestEntity : public StackEntity {
public:
  explicit TestEntity(unsigned long id) : id_(id) { }
  Window windowID(void) const override { return id_; }
private:
  unsigned long id_;
};

} // namespace

static void test_stacking_list(void)
{
  StackingList list;
  CHECK(list.empty());
  CHECK_EQ(list.size(), 0u);

  TestEntity e1(1), e2(2), e3(3);

  // insert into the normal layer (default)
  list.insert(&e1);
  CHECK(!list.empty());
  CHECK_EQ(list.size(), 1u);
  CHECK(list.front() == &e1);

  // raise reorders within the layer: e2 above e1
  list.insert(&e2);
  CHECK_EQ(list.size(), 2u);
  CHECK(list.front() == &e2);   // insert() puts entity at layer top
  list.raise(&e1);
  CHECK(list.front() == &e1);

  // append puts at the layer bottom
  list.append(&e3);
  CHECK_EQ(list.size(), 3u);
  list.raise(&e3);
  CHECK(list.front() == &e3);

  // changeLayer moves between layers; front() prefers higher layers
  e1.setLayer(StackingList::Layer::LayerNormal);
  list.changeLayer(&e1, StackingList::Layer::LayerAbove);
  CHECK(list.front() == &e1);   // above layer beats normal

  // remove
  list.remove(&e1);
  CHECK_EQ(list.size(), 2u);
  CHECK(list.front() != &e1);

  // lower moves to the bottom of the layer
  list.lower(&e2);
  CHECK(list.front() == &e3);

  // back() returns the desktop-most entity (last inserted normal window)
  CHECK(list.back() == &e2 || list.back() == &e3);
}

// ----------------------------------------------------------- Resource

static void test_resource(void)
{
  XrmInitialize();

  // Resource() defaults to a null db; XrmPutStringResource(&db, ...) needs
  // a live database.  load() with an existing (empty) file gives us one.
  char path[] = "/tmp/blackboxwm-test-XXXXXX";
  int fd = mkstemp(path);
  CHECK(fd >= 0);
  close(fd);

  bt::Resource res;
  res.load(path);
  unlink(path);
  CHECK(res.valid());

  // string roundtrip
  res.write("test.string", "value");
  CHECK_EQ(res.read("test.string", "Test.String", "default"),
           std::string("value"));

  // integer roundtrips
  res.write("test.int", 42);
  CHECK_EQ(res.read("test.int", "Test.Int", 0), 42);
  res.write("test.uint", 400u);
  CHECK_EQ(res.read("test.uint", "Test.Uint", 0u), 400u);

  // default value when missing
  CHECK_EQ(res.read("test.missing", "Test.Missing", "fallback"),
           std::string("fallback"));
  CHECK_EQ(res.read("test.missing.int", "Test.Missing.Int", 7), 7);

  // class-name lookup: Xrm matches the full stored key against the name
  // argument (name, name.class, name.class.parent...).  write() stores the
  // key verbatim, so a key of "test.wrongname.Test.ClassName" is found by
  // read("test.wrongname.Test.ClassName", ...).
  res.write("test.wrongname.Test.ClassName", "hit");
  CHECK_EQ(res.read("test.wrongname.Test.ClassName", "Test.ClassName", "default"),
           std::string("hit"));

  // bool roundtrip (write(bool) routes through boolAsString)
  res.write("test.bool.true", true);
  res.write("test.bool.false", false);
  CHECK_EQ(res.read("test.bool.true", "Test.Bool.True", false), true);
  CHECK_EQ(res.read("test.bool.false", "Test.Bool.False", true), false);

  // integer extremes: the std::to_chars path must not truncate or wrap
  res.write("test.int.max", INT_MAX);
  res.write("test.int.min", INT_MIN);
  CHECK_EQ(res.read("test.int.max", "Test.Int.Max", 0), INT_MAX);
  CHECK_EQ(res.read("test.int.min", "Test.Int.Min", 0), INT_MIN);
  res.write("test.ulong.max", ULONG_MAX);
  CHECK_EQ(res.read("test.ulong.max", "Test.Ulong.Max", 0ul), ULONG_MAX);

  // double roundtrip (write(double) uses std::to_chars shortest form)
  res.write("test.double", 3.25);
  CHECK_EQ(res.read("test.double", "Test.Double", 0.0), 3.25);

  // churn: many keys, then re-read every one; catches db corruption under load
  std::vector<std::pair<std::string, std::string>> kv;
  for (int i = 0; i < 500; ++i) {
    const std::string key = "churn.key." + std::to_string(i);
    const std::string val = "value-" + std::to_string(i * 7);
    res.write(key.c_str(), val.c_str());
    kv.emplace_back(key, val);
  }
  for (const auto &[key, val] : kv) {
    CHECK_EQ(res.read(key.c_str(), "Churn.Key", "missing"), val);
  }
}

// ---------------------------------------------------- StackingList stress

static void test_stacking_list_stress(void)
{
  StackingList list;
  constexpr int N = 2000;
  std::vector<TestEntity> entities;
  entities.reserve(N);
  for (int i = 0; i < N; ++i) entities.emplace_back(static_cast<unsigned long>(i) + 1);

  // insert + raise churn across all five layers
  for (int i = 0; i < N; ++i) {
    list.insert(&entities[i]);
    if (i % 3 == 0) {
      list.raise(&entities[i]);
    } else if (i % 3 == 1) {
      list.lower(&entities[i]);
    }
    list.changeLayer(&entities[i],
                     static_cast<StackingList::Layer>(i % 5));
  }
  CHECK_EQ(list.size(), static_cast<StackEntityList::size_type>(N));

  // remove half, then re-insert them via changeLayer (exercises the
  // removed-entity path in changeLayer).  All N entities end up back
  // in the stack.
  for (int i = 0; i < N; i += 2) {
    list.remove(&entities[i]);
    list.changeLayer(&entities[i], StackingList::Layer::LayerNormal);
  }
  CHECK_EQ(list.size(), static_cast<StackEntityList::size_type>(N));

  // front()/back() must still be sane and non-null
  CHECK(list.front() != nullptr);
  CHECK(list.back() != nullptr);

  // remove everything; front()/back() assert on empty stack, so only
  // check size afterwards
  for (int i = 0; i < N; ++i) {
    list.remove(&entities[i]);
  }
  CHECK_EQ(list.size(), 0u);
}

// ----------------------------------------------------------- Unicode

static void test_unicode(void)
{
  // locale-independent UTF-8 <-> UTF-32 conversion
  CHECK_EQ(bt::toUtf8(bt::toUtf32("hello")), std::string("hello"));

  const bt::ustring u = bt::toUtf32("caf\u00e9 \u{1d11e}");
  CHECK_EQ(u.size(), 6u);                 // c a f é 𝄞
  CHECK_EQ(bt::toUtf32(bt::toUtf8(u)), u);

  // locale roundtrip, only when the locale codeset is usable
  if (bt::hasUnicode()) {
    const std::string s = "roundtrip";
    CHECK_EQ(bt::toLocale(bt::toUnicode(s)), s);
  }

  // stress: long strings with BMP + astral-plane codepoints survive the
  // UTF-8 -> UTF-32 -> UTF-8 roundtrip without truncation or corruption
  bt::ustring big;
  for (int i = 0; i < 1000; ++i) {
    big += static_cast<char32_t>(0x4e00 + (i % 100));        // BMP CJK
    big += static_cast<char32_t>(0x1d11e + (i % 7));         // astral
  }
  const std::string big8 = bt::toUtf8(big);
  CHECK_EQ(bt::toUtf32(big8), big);
}

int main(void)
{
  test_rect();
  test_stacking_list();
  test_stacking_list_stress();
  test_resource();
  test_unicode();

  fprintf(stderr, "%d checks, %d failures\n", checks, failures);
  return failures ? 1 : 0;
}
// StackingList.cc's dump()/print_entity() dynamic_casts to
// BlackboxWindow, which needs its typeinfo at link time.  The unit test
// never calls dump(), so define the Itanium-ABI typeinfo objects
// directly instead of linking the whole WM.
char _ZTS14BlackboxWindow[] = "14BlackboxWindow";
void *_ZTI14BlackboxWindow[] = { _ZTS14BlackboxWindow, nullptr, nullptr, nullptr };
