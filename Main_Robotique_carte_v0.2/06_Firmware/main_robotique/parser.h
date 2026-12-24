#pragma once
#include <stdlib.h>
#include <string.h>
// Trame "S1:90,S2:45,..." : tout ou rien. Retourne false si un champ est invalide.
inline bool parseFrame(const char *s, int out[5]) {
  int tmp[5]; memcpy(tmp, out, sizeof tmp);
  while (true) {
    if (s[0] != 'S' || s[1] < '1' || s[1] > '5' || s[2] != ':') return false;
    int i = s[1] - '1'; char *end;
    long v = strtol(s + 3, &end, 10);
    if (end == s + 3 || v < 0 || v > 180) return false;
    tmp[i] = (int)v;
    if (*end == '\0') break;
    if (*end != ',') return false;
    s = end + 1;
  }
  memcpy(out, tmp, sizeof tmp); return true;
}
