#pragma once
#include <QtCore>
#include <atomic>

struct Model {
  const char *label;
  qint64 bytes;
  const char *digest;
};
inline constexpr Model models[] = {
    {"Compact · 2B", 2012012448LL,
     "e8bf47d40c5ba68baf8f3e503ee36710da6e8641cb0a670a508cff5b3f0cfbf7"},
    {"Standard · 4B", 2648593216LL,
     "a9d0a3e1d8c91732a3812becd31f8d4a8ff57414903f226306069f0437e2ac50"},
    {"Plus · 9B", 5629109120LL,
     "02d45dc1cf451ba2475ac33b301c2dd8f985abe4c182ce04a1f2f5bf0260278d"},
    {"Max · 27B", 16547399008LL,
     "c7e0e920a0948849beb7074d8368cbd5ac6825fcd1f2450cf851276325d8a6a5"}};
QString generate(const QString &path, QString instruction, QString passage,
                 int threads, std::atomic_bool *stop);
