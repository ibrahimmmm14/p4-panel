#pragma once
// =============================================================================
// Regions the owner can pick in Settings > Region. Weather (open-meteo) uses
// lat/lon, prayer times (aladhan.com) use lat/lon + method, the clock uses
// utc_offset_min. Add a city by adding a line (keep the first one = default).
//
// Aladhan methods: 2 ISNA, 3 Muslim World League, 4 Umm Al-Qura (Saudi),
// 5 Egyptian, 8 Gulf, 9 Kuwait, 10 Qatar, 16 Dubai, 21 Morocco, 23 Jordan.
// =============================================================================
#include <cstddef>
#include <cstdlib>

struct P4Region {
  const char *name;      // shown in the UI
  float lat;
  float lon;
  int method;            // aladhan calculation method
  int utc_offset_min;    // standard time offset from UTC in minutes
  bool egypt_dst;        // Egypt summer time (last Fri of Apr -> last Thu of Oct)
};

static const P4Region P4_REGIONS[] = {
    {"الرياض", 24.71f, 46.68f, 4, 180, false},
    {"جدة", 21.49f, 39.19f, 4, 180, false},
    {"مكة المكرمة", 21.42f, 39.83f, 4, 180, false},
    {"المدينة المنورة", 24.47f, 39.61f, 4, 180, false},
    {"الدمام", 26.43f, 50.10f, 4, 180, false},
    {"أبها", 18.22f, 42.51f, 4, 180, false},
    {"القاهرة", 30.04f, 31.24f, 5, 120, true},
    {"الإسكندرية", 31.20f, 29.92f, 5, 120, true},
    {"دبي", 25.20f, 55.27f, 16, 240, false},
    {"أبوظبي", 24.45f, 54.38f, 16, 240, false},
    {"الكويت", 29.37f, 47.98f, 9, 180, false},
    {"الدوحة", 25.29f, 51.53f, 10, 180, false},
    {"المنامة", 26.23f, 50.59f, 8, 180, false},
    {"مسقط", 23.59f, 58.41f, 8, 240, false},
    {"عمّان", 31.95f, 35.93f, 23, 180, false},
};
static const size_t P4_REGION_COUNT = sizeof(P4_REGIONS) / sizeof(P4_REGIONS[0]);

static inline const P4Region &p4_region(int idx) {
  if (idx < 0 || (size_t) idx >= P4_REGION_COUNT) idx = 0;
  return P4_REGIONS[idx];
}

// ---- small helpers shared by all apps ----
#include <string>
#include <cstdio>

// "14:05" or "2:05" (12-hour, no am/pm) depending on the 24h setting
static inline std::string p4_hm(int h, int m, bool h24) {
  char buf[8];
  if (!h24) { h %= 12; if (h == 0) h = 12; }
  snprintf(buf, sizeof(buf), h24 ? "%02d:%02d" : "%d:%02d", h, m);
  return buf;
}
// "ص" (am) / "م" (pm)
static inline const char *p4_ampm(int h) { return h < 12 ? "ص" : "م"; }
// Convert "HH:MM" (24h, from an API) to the user's format
static inline std::string p4_hm_str(const std::string &s, bool h24) {
  if (s.size() < 5) return "--:--";
  return p4_hm(atoi(s.substr(0, 2).c_str()), atoi(s.substr(3, 2).c_str()), h24);
}
static const char *const P4_DAYS[] = {"الأحد", "الإثنين", "الثلاثاء", "الأربعاء", "الخميس", "الجمعة", "السبت"};
static const char *const P4_MONTHS[] = {"يناير", "فبراير", "مارس", "أبريل", "مايو", "يونيو",
                                        "يوليو", "أغسطس", "سبتمبر", "أكتوبر", "نوفمبر", "ديسمبر"};
