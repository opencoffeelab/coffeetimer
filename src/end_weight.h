// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 uc-david
/**
 * @file end_weight.h
 * @brief Endgewicht nach dem Pumpenstopp: folgt dem Nachtropfen, bis jemand die Tasse nimmt.
 *
 * Beim Abheben liefert die Waage Zwischenwerte (39,7 → 7,7 → 0 g), beim Zugreifen kurz zu hohe.
 * Beides gehört nicht in die Historie. Reine Logik ohne Hardware, Test in test/end_weight.cpp.
 */
#pragma once

#include <math.h>

#include "config.h"

class EndWeight {
 public:
  /// Pumpe steht: ab hier nachführen.
  void begin(float g) { valueG_ = peakG_ = g; }

  /// Neuer Wert der Waage. @return false = Tasse angefasst, value() steht fest
  bool add(float g) {
    if (g < peakG_ - cfg::kCupLiftG) {
      valueG_ = peakG_;  // die Werte kurz davor sanken vielleicht schon
      return false;
    }
    if (g > valueG_ + cfg::kCupPushG) return false;
    valueG_ = g;
    if (g > peakG_) peakG_ = g;
    return true;
  }
  float value() const { return valueG_; }

 private:
  float valueG_ = NAN, peakG_ = NAN;
};
