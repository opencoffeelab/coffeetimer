// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 uc-david
// Prüft src/end_weight.h am PC:
//   c++ -std=c++17 -Wall -Wextra -Isrc test/end_weight.cpp -o /tmp/end_weight && /tmp/end_weight
#include <cstdio>
#include <initializer_list>

#include "end_weight.h"

static int failed = 0;
#define CHECK(x) do { if (!(x)) { ++failed; printf("FEHLER Zeile %d: %s\n", __LINE__, #x); } } while (0)

/// Endgewicht wie in app.cpp: nachführen, bis add() abbricht.
static float end(std::initializer_list<float> values) {
  EndWeight w;
  bool first = true;
  for (float g : values) {
    if (first) w.begin(g);
    else if (!w.add(g)) break;
    first = false;
  }
  return w.value();
}
static bool near(float a, float b) { return fabsf(a - b) < 0.05f; }

int main() {
  CHECK(near(end({38.4f, 39.2f, 39.7f, 40.2f, 41.1f}), 41.1f));          // Nachtropfen, Tasse bleibt stehen
  CHECK(near(end({39.2f, 39.7f, 7.7f}), 39.7f));                         // Bezug vom 02.01.2027: Tasse genommen
  CHECK(near(end({39.2f, 39.7f, 7.7f, 0.0f, -310.0f}), 39.7f));
  CHECK(near(end({39.2f, 39.7f, 39.3f, 38.9f, 38.1f, 20.0f}), 39.7f));   // langsam abgehoben
  CHECK(near(end({39.2f, 39.7f, 62.0f, 15.0f, 0.0f}), 39.7f));           // beim Zugreifen gedrückt
  CHECK(near(end({39.2f, 39.7f, 7.7f, 39.9f}), 39.7f));                  // kurz angehoben und zurückgestellt
  CHECK(near(end({40.0f, 39.8f, 39.9f, 39.7f}), 39.7f));                 // Rauschen: der letzte Wert zählt
  CHECK(near(end({30.0f, 32.0f, 33.5f}), 33.5f));                        // schneller Nachlauf bei lückenhaftem Bluetooth
  CHECK(near(end({39.7f}), 39.7f));
  printf(failed ? "%d Fehler\n" : "alles in Ordnung\n", failed);
  return failed != 0;
}
