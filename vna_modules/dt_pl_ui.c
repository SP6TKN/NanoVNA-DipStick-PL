/*
 * DipStick PL (SP6TKN): ekrany dodane w polskiej edycji.
 * Cewki i kondensatory, baluny i transformatory (takze do EFHW), kalkulatory.
 *
 * Plik wlaczany przez dt_ui.c. Rysowanie: dt_pl_screens.c.
 * GPL v3 lub nowsza, tak jak DipStick i NanoVNA-D.
 */

// Tlumienie katalogowe w dB na 100 m: k1 * pierwiastek(f) + k2 * f, f w MHz
static float dt_coax_att(int i, float mhz) { return dt_coax[i].k1 * vna_sqrtf(mhz) + dt_coax[i].k2 * mhz; }

static bool dt_pl_live(uint8_t v) { return v == V_LC || v == V_GEN || v == V_BAL; }   // ekrany z wlasnym zakresem pomiaru

static float dt_log10(float x) { return vna_log10f_x_10(x) * 0.1f; }

//------------------------------------------------------------------------------
// Liczby
//------------------------------------------------------------------------------
// Tyle miejsc po przecinku, ile ma sens dla tej wielkosci
static char *dt_num(char *p, float v) {
  float a = v < 0 ? -v : v;
  if (v < 0) { *p++ = '\x81'; }
  return dt_fmt_fixed(p, a, a < 9.9995f ? 3 : a < 99.995f ? 2 : a < 999.95f ? 1 : 0);
}
// To samo bez zer na koncu, dla wartosci wpisanych
static char *dt_num_in(char *p, float v) {
  char *s = p;
  p = dt_num(p, v);
  if (strchr(s, '.')) { while (p[-1] == '0') p--; if (p[-1] == '.') p--; *p = 0; }
  return p;
}
static float dt_num_typed(void) {
  float v = 0, d = 0;
  for (const char *s = U.kp; *s; s++) {
    if (*s == '.') { d = 1; continue; }
    if (d > 0) { d *= 0.1f; v += d * (float)(*s - '0'); } else v = v * 10 + (float)(*s - '0');
  }
  return v;
}
static void dt_num_open(uint8_t target, const char *hint) {
  U.kp[0] = 0; U.kp_err = NULL; U.kp_target = target; dt_num_hint = hint;
  U.kp_sel = U.sel;
  dt_go(V_KEYPAD, 0);
}
enum { DT_KPT_CALC = 4, DT_KPT_BAL };

//------------------------------------------------------------------------------
// Kalkulatory
//------------------------------------------------------------------------------
enum { C_DIPOL, C_GP, C_EFHW, C_EFCOIL, C_LOOP, C_STUB, C_LOSS, C_VF, C_LC, C_TRAP, C_BALUN, C_COIL, C_TOROID, C_MATCH, C_COUNT };
typedef struct { const char *name, *title, *in[3]; float def[3]; const char *out[3], *note; } dt_calc_t;
#define DT_F_MHZ "Częstotliwość, MHz"
static const dt_calc_t dt_calcs[C_COUNT] = {
  {"Dipol", "DIPOL", {DT_F_MHZ, "Skrócenie K"}, {7.1f, 0.95f}, {"Jedno ramię", "Cała antena"},
   "Zostaw zapas i skróć według Testu anteny. Izolowany przewód i mała wysokość skracają antenę."},
  {"GP (pionowa)", "ANTENA GP", {DT_F_MHZ, "Skrócenie K"}, {14.1f, 0.95f}, {"Promiennik", "Przeciwwaga"},
   "Przeciwwagi uniesione: co najmniej 3 lub 4, opuszczone o ok. 45 stopni."},
  {"EFHW (endfed)", "ENDFED EFHW", {DT_F_MHZ, "Skrócenie K"}, {3.6f, 0.95f}, {"Długość drutu", "Przeciwwaga"},
   "Pół fali na najniższym paśmie, transformator 49:1 lub 64:1. Przeciwwaga: ok. 0.05 fali."},
  {"Endfed z cewką", "ENDFED Z CEWKĄ", {DT_F_MHZ, "Cewka, uH", "Skrócenie K"}, {3.6f, 110, 0.95f}, {"Drut do cewki", "Drut za cewką", "Razem"},
   "Wpisz najniższe pasmo. Cewka: 110 uH na 80m, 34 uH na 40m. Najpierw stroisz wyższe pasma drutem do cewki, potem najniższe końcówką."},
  {"Pętla", "PĘTLA CAŁOFALOWA", {DT_F_MHZ}, {7.1f}, {"Obwód", "Bok kwadratu", "Bok trójkąta"},
   "Impedancja ok. 100 " OHM ": dopasuj odcinkiem 75 " OHM " o długości ćwierć fali."},
  {"Odcinek kabla", "ODCINEK KABLA", {DT_F_MHZ, "VF kabla"}, {7.1f, 0.66f}, {"Ćwierć fali", "Pół fali"},
   "Pół fali powtarza impedancję z drugiego końca. Ćwierć fali ją transformuje."},
  {"Straty kabla", "STRATY KABLA", {"Kabel", DT_F_MHZ, "Długość, m"}, {0, 14.2f, 20}, {"Na 100 m, dB", "Cały kabel, dB", "Moc na końcu, %"},
   "Wartości katalogowe przy SWR 1. Wyższy SWR zwiększa straty."},
  {"VF kabla", "WSPÓŁCZYNNIK VF", {"Długość, m", "Ćwierć fali, MHz"}, {10, 4.95f}, {"VF"},
   "Koniec kabla otwarty. Wpisz najniższą częstotliwość, przy której X = 0."},
  {"Obwód LC", "OBWÓD LC", {"L, uH", "C, pF"}, {5, 100}, {"Rezonans, MHz", "Reaktancja, " OHM},
   "Rezonans jest ten sam dla połączenia szeregowego i równoległego."},
  {"Trap", "TRAP", {DT_F_MHZ, "L, uH"}, {7.1f, 5}, {"C, pF", "Reaktancja, " OHM},
   "Kondensator musi wytrzymać wysokie napięcie. Gotowy trap sprawdź na ekranie Miernik L / C."},
  {"Balun", "PRZEKŁADNIA BALUNA", {"Z wejścia, " OHM, "Z wyjścia, " OHM, "Zwoje wejścia"}, {50, 2450, 2}, {"Impedancji, 1 do", "Zwojów, 1 do", "Zwoje wyjścia"},
   "Przekładnia impedancji to kwadrat przekładni zwojów."},
  {"Cewka", "CEWKA POWIETRZNA", {"Średnica, mm", "Długość, mm", "Zwoje"}, {40, 50, 20}, {"L, uH"},
   "Jedna warstwa. Średnica liczona do środka drutu. Wzór Wheelera."},
  {"Toroid", "CEWKA NA TOROIDZIE", {"AL rdzenia, nH", "Zwoje", DT_F_MHZ}, {5.7f, 20, 7.1f}, {"L, uH", "Reaktancja, " OHM},
   "AL jest w karcie rdzenia w nH. Każde przejście przez otwór to jeden zwój."},
  {"Dopasowanie LC", "DOPASOWANIE LC", {DT_F_MHZ, "R anteny, " OHM, "X anteny, " OHM}, {7.1f, 100, 0}, {"Szeregowo", "Równolegle", "Równoległy przy"},
   "Układ do 50 " OHM ". Częstotliwość, R i X pochodzą z Testu anteny, możesz je zmienić. INNY: następny układ."},
};
static char *dt_lc_text(char *p, int t, float v);
static int dt_bal_k(freq_t f);
_Static_assert(C_COUNT <= DT_LIST_MAX, "za duzo kalkulatorow na liste");
static float dt_calc_v[C_COUNT][3];
static uint8_t dt_calc_set;

static int dt_calc_ins(int c) { int n = 0; while (n < 3 && dt_calcs[c].in[n]) n++; return n; }

static void dt_calc_run(int c, const float *v, float *o) {
  const float a = v[0], b = v[1], d = v[2];
  o[0] = o[1] = o[2] = -1;                         // ujemne: nie da sie policzyc
  switch (c) {
  case C_DIPOL:  if (a > 0) { o[1] = 149.896f / a * b; o[0] = o[1] / 2; } break;
  case C_GP:     if (a > 0) { o[0] = 74.948f / a * b; o[1] = o[0] * 1.025f; } break;
  case C_EFHW:   if (a > 0) { o[0] = 149.896f / a * b; o[1] = 299.792f / a * 0.05f; } break;
  // Drut do cewki to cwierc fali najnizszego pasma (pol fali na pasmie dwa razy wyzszym), wiec jego koniec ma tam X = 0,
  // a cewka musi skompensowac sama koncowke: 2 pi f L = Zd ctg(kat). Zd 480 omow: z wymiarow gotowych anten z 110 i 34 uH
  case C_EFCOIL: if (a > 0) { o[0] = 74.948f / a * d; o[1] = o[0] * 0.63661977f * vna_atan2f(480, 6.2831853f * a * b); o[2] = o[0] + o[1]; } break;
  case C_LOOP:   if (a > 0) { o[0] = 306.3f / a; o[1] = o[0] / 4; o[2] = o[0] / 3; } break;
  case C_STUB:   if (a > 0) { o[0] = 74.948f / a * b; o[1] = 2 * o[0]; } break;
  case C_LOSS: { int i = (int)a % DT_COAX_COUNT; o[0] = dt_coax_att(i, b); o[1] = o[0] * d / 100; o[2] = 100 * vna_expf(-0.2302585f * o[1]); break; }
  case C_VF:     o[0] = a * b * 4 / 299.792f; break;
  case C_LC:     if (a > 0 && b > 0) { o[0] = 159.15494f / vna_sqrtf(a * b); o[1] = 1000 * vna_sqrtf(a / b); } break;
  case C_TRAP:   if (a > 0 && b > 0) { o[0] = 25330.296f / (a * a * b); o[1] = 6.2831853f * a * b; } break;
  case C_BALUN:  if (a > 0 && b > 0) { o[0] = b / a; o[1] = vna_sqrtf(o[0]); o[2] = o[1] * d; } break;
  case C_COIL:   if (a > 0) o[0] = d * d * a * a / (457.2f * a + 1016 * b); break;
  case C_TOROID: o[0] = a * b * b / 1000; o[1] = 6.2831853f * d * o[0]; break;
  }
}

// Dopasowanie R + jX do 50 omow jednym L i jednym C. Kazda para (szeregowo xs omow, rownolegle bp simensow,
// element rownolegly przy antenie albo przy radiu) jest rozwiazaniem; dolnoprzepustowe (L szeregowo, C do masy) ida pierwsze.
// Zwraca liczbe ukladow, w xs/bp/ant wpisuje ten o numerze n
static int dt_match(float r, float x, int n, float *xs, float *bp, bool *ant) {
  int c = 0;
  float g = r / (r * r + x * x);
  for (int i = 0; i < 8; i++) {                    // 0-3 najpierw dolnoprzepustowe, 4-7 reszta
    float s = i & 1 ? -1 : 1, a, p;
    bool at_ant = !(i & 2);
    if (at_ant) {
      if (!(g < 0.01999f)) continue;
      float bt = s * vna_sqrtf(g * (0.02f - g));
      a = 50 * bt / g; p = bt + x / (r * r + x * x);
    } else {
      if (!(r < 49.99f)) continue;
      float xt = s * vna_sqrtf(r * (50 - r));
      a = xt - x; p = xt / (50 * r);
    }
    if ((a > 0 && p > 0) != (i < 4)) continue;
    if (c++ == n) { *xs = a; *bp = p; *ant = at_ant; }
  }
  return c;
}
// Element jako tekst: L albo C z reaktancji x (omy) przy f MHz
static void dt_match_text(char *p, float x, float mhz) {
  float w = 6.2831853f * mhz;
  if (x > 0) dt_lc_text(p, 2, x / w); else dt_lc_text(p, 3, -1e6f / (w * x));   // 2: LT_L, 3: LT_C
}
static bool dt_num_signed(void) { return U.kp_target == DT_KPT_CALC && U.calc == C_MATCH && U.kp_sel == 2; }

static void dt_calc_open(void) {
  if (!dt_calc_set) {                              // pierwsze wejscie: wartosci startowe, a czestotliwosc z biezacego pasma
    dt_calc_set = 1;
    for (int c = 0; c < C_COUNT; c++)
      for (int i = 0; i < 3; i++) {
        dt_calc_v[c][i] = dt_calcs[c].def[i];
        if (dt_band >= 0 && dt_calcs[c].in[i] == dt_calcs[C_DIPOL].in[0]) dt_calc_v[c][i] = (float)(dt_band_center(dt_band) / 1000) / 1000.0f;
      }
    if (!dt_vf_on()) dt_calc_v[C_LOSS][0] = (float)DT_COAX_IDX;
    dt_calc_v[C_STUB][1] = dt_vf_on() ? dt_vf_hh() / 100.0f : dt_coax[DT_COAX_IDX].vf;
  }
  dt_go(V_CALC, U.calc);
}

static bool dt_calc_is_coax(void) { return U.calc == C_LOSS && U.sel == 0; }
static void dt_calc_edit(void) {
  if (dt_calc_is_coax()) { dt_calc_v[C_LOSS][0] = (float)(((int)dt_calc_v[C_LOSS][0] + 1) % DT_COAX_COUNT); U.dirty = true; }
  else dt_num_open(DT_KPT_CALC, dt_calcs[U.calc].in[U.sel]);
}

//------------------------------------------------------------------------------
// Cewki i kondensatory (PORT 1)
//------------------------------------------------------------------------------
static const char *const dt_lc_names[3] = {"KF", "VHF/UHF", "WŁASNY"};
// Zakres i kalibracja dla U.lc_rng; -1: brak kalibracji (albo wlasnego zakresu)
static int dt_lc_range(int r, freq_t *lo, freq_t *hi) {
  if (r == 2) {
    if (!dt_custom_hi) return -1;
    *lo = dt_custom_lo; *hi = dt_custom_hi;
    return dt_cal_slot_for(*lo, *hi);
  }
  int s = r ? dt_cal_slot_for(50000000, 450000000) : dt_cal_slot_for(1800000, 29700000);
  if (s >= 0) { const properties_t *p = get_properties(s); *lo = p->_cal_frequency0; *hi = p->_cal_frequency1; }
  return s;
}
static void dt_lc_setup(void) {
  freq_t lo = 0, hi = 0;
  int s = dt_lc_range(U.lc_rng, &lo, &hi);
  U.have = false; U.mk_set = 0; U.dirty = true;
  U.lc_need = s < 0;
  if (s < 0) return;
  load_properties(s);
  set_sweep_points(SWEEP_POINTS_MAX);
  set_sweep_frequency(ST_START, lo);
  set_sweep_frequency(ST_STOP, hi);
}
static void dt_lc_next(void) {
  freq_t lo, hi;
  for (int i = 0; i < 3; i++) { U.lc_rng = (U.lc_rng + 1) % 3; if (dt_lc_range(U.lc_rng, &lo, &hi) >= 0) break; }
  dt_lc_setup();
}

static int dt_pt(int i) { return i * (sweep_points - 1) / (DT_CHART_MAX - 1); }   // punkt wykresu -> punkt pomiaru

// Pierwszy rezonans (X = 0): 0 brak, 1 szeregowy, 2 rownolegly
static int dt_lc_res(freq_t *f) {
  float last = 0, pg = 0; int c = 0; float t = 0;
  for (int i = 0; i < sweep_points; i++) {
    float gr, gi, r, x;
    dt_point(i, &gr, &gi, &r, &x);
    if (i && pg * gi <= 0 && pg != gi) { c = i - 1; t = pg / (pg - gi); }
    pg = gi;
    if (!(fabsf(gi) > DT_RES_DEAD)) continue;
    if (last * gi < 0) { *f = getFrequency(c) + (freq_t)(t * (float)getFrequencyStep()); return last < 0 ? 1 : 2; }
    last = gi;
  }
  return 0;
}

// Znacznik sam staje tam, gdzie X jest najblizej 50 omow (tam miernik jest najdokladniejszy),
// ale daleko pod rezonansem wlasnym, bo blisko niego L i C pozornie rosna
static int dt_lc_auto(void) {
  freq_t fr = 0;
  int n = dt_lc_res(&fr), best = 0;
  float bd = 1e9f;
  for (int i = 0; i < DT_CHART_MAX; i++) {
    float gr, gi, r, x;
    int k = dt_pt(i);
    if (n && getFrequency(k) > fr / 4) break;
    dt_point(k, &gr, &gi, &r, &x);
    x = fabsf(x);
    if (!(x > 0.1f)) continue;
    float d = x > 50 ? x / 50 : 50 / x;
    if (d < bd) { bd = d; best = i; }
  }
  return best;
}

enum { LT_X, LT_R, LT_L, LT_C, LT_Q, LT_Z, LT_COUNT };
static float dt_lc_val(int t, int k) {
  float gr, gi, r, x, w = 6.2831853f * (float)getFrequency(k);
  dt_point(k, &gr, &gi, &r, &x);
  switch (t) {
  case LT_R: return r;
  case LT_L: return x > 0 ? x / w * 1e6f : 0;                      // uH
  case LT_C: return x < 0 ? -1e12f / (w * x) : 0;                  // pF
  case LT_Q: { float q = r > 0.01f ? fabsf(x) / r : 999; return q > 999 ? 999 : q; }
  case LT_Z: return vna_sqrtf(r * r + x * x);
  default:   return x;
  }
}
// Liczba i jednostka osobno: "2.35" i "uH"
static const char *dt_lc_fmt(char *p, int t, float v) {
  const char *u = t == LT_Q ? "" : OHM;
  if (t == LT_L) { u = "uH"; if (v >= 1000) { v /= 1000; u = "mH"; } else if (v < 1) { v *= 1000; u = "nH"; } }
  if (t == LT_C) { u = "pF"; if (v >= 1000) { v /= 1000; u = "nF"; } }
  float a = fabsf(v);
  if (v < 0) *p++ = '-';
  dt_fmt_fixed(p, a, a < 9.995f ? 2 : a < 99.95f ? 1 : 0);
  return u;
}
static char *dt_lc_text(char *p, int t, float v) {
  char *s = p;
  const char *u = dt_lc_fmt(p, t, v);
  if (*s == '-') *s = '\x81';
  p = s + strlen(s);
  return *u ? dt_cat(dt_cat(p, " "), u) : p;
}

//------------------------------------------------------------------------------
// Baluny i transformatory
//------------------------------------------------------------------------------
static const struct { const char *name, *use, *note; float n; } dt_bal[] = {
  {"1:1", "dipol, dławik", "Balun prądowy 1:1. Zawada dla prądu wspólnego jest w Teście dławika.", 1},
  {"4:1", "OCF, pętla", "Uzwojenia 1:2. Obciążenie 200 " OHM ". Wersja prądowa ma dwa rdzenie.", 4},
  {"6:1", "OCF (Windom)", "Dla dipola zasilanego poza środkiem. Obciążenie 300 " OHM ".", 6},
  {"9:1", "drut losowy", "Unun trifilarny 1:3 dla drutu o przypadkowej długości. Wymaga skrzynki.", 9},
  {"16:1", "drut losowy", "Uzwojenia 1:4. Obciążenie 800 " OHM ".", 16},
  {"36:1", "EFHW QRP", "Endfed półfalowy. Uzwojenia 2:12. Obciążenie 1800 " OHM ".", 36},
  {"49:1", "EFHW", "Typowy do endfeda. Uzwojenia 2:14, często FT240-43 i kondensator 100 pF na wejściu.", 49},
  {"56:1", "EFHW", "Endfed półfalowy. Uzwojenia 2:15. Obciążenie 2800 " OHM ".", 56.25f},
  {"64:1", "EFHW", "Endfed zawieszony wysoko. Uzwojenia 2:16 lub 3:24. Obciążenie 3200 " OHM ".", 64},
};
#define DT_BAL_N ((int)(sizeof dt_bal / sizeof dt_bal[0]))
static uint32_t dt_bal_r(void) {                   // rezystor, ktory trzeba podlaczyc
  if (U.bal_r) return U.bal_r;
  return (uint32_t)(50 * dt_bal[U.bal].n + 0.5f) - (U.bal_loss ? 50 : 0);
}
static float dt_bal_rl(void) { return (float)dt_bal_r() + (U.bal_loss ? 50 : 0); }   // cale obciazenie wtornego
static void dt_bal_setup(void) {
  int s = dt_choke_slot(0, U.bal_loss);
  U.have = false; U.mk_set = 0; U.dirty = true;
  U.s21_need = s >= 0 ? 0 : dt_choke_slot(0, 0) >= 0 ? 1 : 2;
  if (s < 0) return;
  load_properties(s);
  set_sweep_points(SWEEP_POINTS_MAX);
  set_sweep_frequency(ST_START, cal_frequency0);
  set_sweep_frequency(ST_STOP, cal_frequency1);
}
static float dt_bal_swr(int k) {                   // wzgledem tego, co idealny balun pokazalby z tym rezystorem
  float gr, gi, r, x, z = dt_bal_rl() / dt_bal[U.bal].n;
  dt_point(k, &gr, &gi, &r, &x);
  float g = vna_sqrtf(((r - z) * (r - z) + x * x) / ((r + z) * (r + z) + x * x + 1e-9f));
  return g > 0.98f ? 99 : (1 + g) / (1 - g);
}
// Straty samego transformatora w dB, bez odbic. Rezystor R jest w szeregu z 50 omami PORT 2,
// wiec idealny transformator oddaje do PORT 2 czesc 50 / (R + 50) mocy, ktora weszla.
static float dt_bal_db(int k) {
  float a = measured[0][k][0], b = measured[0][k][1], in = 1 - a * a - b * b;
  float c = measured[1][k][0], d = measured[1][k][1];
  if (in < 0.01f) return 60;
  float e = (c * c + d * d) * dt_bal_rl() / (50 * in);
  if (e < 1e-6f) return 60;
  float l = -10 * dt_log10(e);
  return l < 0 ? 0 : l;
}
static int dt_bal_k(freq_t f) { return f <= frequency0 ? 0 : f >= frequency1 ? sweep_points - 1 : (int)((f - frequency0 + getFrequencyStep() / 2) / getFrequencyStep()); }

//------------------------------------------------------------------------------
// Pomoc
//------------------------------------------------------------------------------
// HELP-2S: concise help for Polish DipStick modules.
static const char *dt_pl_help(uint8_t v) {
  switch (v) {
  case V_LC:    return "#CEWKI I KONDENSATORY\nPodłącz element krótkimi przewodami między środkowy pin i masę PORT 1, L i C są obliczane z reaktancji X przy znaczniku, który AUTO ustawia automatycznie.\n"
                       "Przecięcie X=0 wskazuje rezonans, cewki w mH i kondensatory od ok. 10 nF mierz na niskim własnym zakresie po kalibracji, a Q powyżej 100 traktuj orientacyjnie.";
  case V_BALT:
  case V_BAL:   return "#BALUNY I TRANSFORMATORY\nStronę 50 " OHM " podłącz do PORT 1, a do wyjścia bezindukcyjny rezystor obciążenia, SWR powinien być bliski 1, najlepiej poniżej 1,5.\n"
                       "Straty transformatora ze wspólną masą mierz przez PORT 2 po kalibracji THRU, wynik nie obejmuje odbić, a REZYST. pozwala wpisać własne obciążenie.";
  case V_CALC:  return "#KALKULATORY\nWybierz kalkulator, dotknij pola i wpisz wartość, wyniki aktualizują się automatycznie.\n"
                       "Częstotliwość i kabel są wstępnie pobierane z poprzednich pomiarów, a długości anten traktuj jako punkt startowy i sprawdź je Testem anteny.";
  }
  return NULL;
}

//------------------------------------------------------------------------------
// Budowanie ekranow
//------------------------------------------------------------------------------
static char dt_pl_txt[8][28];
static void dt_form_row(const char *label, const char *value) {
  M.items[M.n_items].label = label; M.items[M.n_items++].value = value;
}

static float dt_gen_val(int i) {
  int k = dt_pt(i);
  return U.gen_src ? (U.bal_loss ? dt_bal_db(k) : dt_bal_swr(k)) : dt_lc_val(U.lc_tr, k);
}
static const char *const dt_lc_tn[LT_COUNT] = {"REAKTANCJA X", "REZYSTANCJA Rs", "INDUKCYJNOŚĆ L", "POJEMNOŚĆ C", "DOBROĆ Q", "IMPEDANCJA |Z|"};

static void dt_pl_build(void) {
  char (*t)[28] = dt_pl_txt;
  switch (U.view) {
  case V_CALC:
    M.screen = DT_SCR_MENU; M.title = "KALKULATORY";
    for (int i = 0; i < C_COUNT; i++) { M.items[i].label = dt_calcs[i].name; M.items[i].value = i == C_LOOP ? "obwód i bok" : i < C_LOOP ? "długości" : i == C_STUB ? "1/4 i 1/2 fali" : i == C_LOSS ? "dB i moc" : i == C_VF ? "z pomiaru" : i == C_LC ? "rezonans" : i == C_TRAP ? "pojemność" : i == C_BALUN ? "zwoje" : i == C_MATCH ? "do 50 " OHM : "L"; }
    M.n_items = C_COUNT;
    dt_set_keys("WRÓĆ", "GÓRA", "DÓŁ", "OTWÓRZ");
    break;
  case V_CALCF: {
    const dt_calc_t *c = &dt_calcs[U.calc];
    const float *v = dt_calc_v[U.calc];
    float o[3];
    dt_calc_run(U.calc, v, o);
    M.screen = DT_SCR_FORM; M.title = c->title;
    M.form_in = dt_calc_ins(U.calc);
    for (int i = 0; i < M.form_in; i++) { dt_num_in(t[i], v[i]); dt_form_row(c->in[i], t[i]); }
    if (U.calc == C_LOSS) M.items[0].value = dt_coax[(int)v[0] % DT_COAX_COUNT].name;
    for (int i = 0; i < 3 && c->out[i]; i++) {
      char *p = t[3 + i];
      if (o[i] < 0) strcpy(p, "-");
      else { p = dt_num(p, o[i]); if (U.calc <= C_STUB) dt_cat(p, " m"); }
      dt_form_row(c->out[i], t[3 + i]);
    }
    M.note = c->note;
    dt_set_keys("WRÓĆ", "GÓRA", "DÓŁ", dt_calc_is_coax() ? "ZMIEŃ" : "WPISZ");
    if (U.calc == C_MATCH) {
      float xs = 0, bp = 0; bool ant = false;
      int c2 = v[0] > 0 && v[1] > 0 ? dt_match(v[1], v[2], 0, &xs, &bp, &ant) : 0;
      if (c2) {
        U.mt_n %= c2;
        dt_match(v[1], v[2], U.mt_n, &xs, &bp, &ant);
        if (fabsf(xs) < 0.5f) strcpy(t[3], "zbędny"); else dt_match_text(t[3], xs, v[0]);
        if (fabsf(bp) < 1e-5f) strcpy(t[4], "zbędny"); else dt_match_text(t[4], -1 / bp, v[0]);
        strcpy(t[5], ant ? "antenie" : "radiu");
      } else M.note = "Nic nie trzeba: antena ma już 50 " OHM ".";
      M.keys[1] = "DÓŁ"; M.keys[2] = "INNY";
    }
    break;
  }
  case V_LC: {
    M.screen = DT_SCR_FORM; M.title = "MIERNIK L / C";
    M.cal = dt_cal_state();
    if (U.lc_need) {
      M.cal = 0; M.hero = 1; M.hero_lab = "BRAK KALIBRACJI";
      M.note = "Najpierw skalibruj całe KF: Kalibracja, Całe KF.";
      dt_set_keys("WRÓĆ", "ZAKRES", "KALIBR.", NULL);
      break;
    }
    dt_set_keys("WRÓĆ", "ZAKRES", "AUTO", "WYKRES");
    M.hero = 1; M.hero_lab = "MIERZĘ...";
    if (!U.have || sweep_points < 2) break;
    if (!U.mk_set) U.mk = dt_lc_auto();
    int k = dt_pt(U.mk);
    float x = dt_lc_val(LT_X, k), r = dt_lc_val(LT_R, k), z = dt_lc_val(LT_Z, k);
    bool shorted = z < 0.3f, open;
    { float gr, gi, a, c; dt_point(k, &gr, &gi, &a, &c); open = gr > 0.995f && fabsf(gi) < 0.005f; }   // z odbicia: Z otwartego portu nie jest liczba
    int ty = x > 0 ? LT_L : LT_C;
    if (open || shorted) { M.hero_lab = open ? "NIC NIE PODŁĄCZONO" : "ZWARCIE"; M.note = "Wepnij cewkę lub kondensator między środkowy pin a masę PORT 1. Przewody jak najkrótsze."; }
    else {
      M.hero_lab = ty == LT_L ? "INDUKCYJNOŚĆ" : "POJEMNOŚĆ";
      M.hero_unit = dt_lc_fmt(t[0], ty, dt_lc_val(ty, k)); M.hero_num = t[0];
      M.hero_tag = ty == LT_L ? "CEWKA" : "KONDENSATOR";
    }
    dt_fmt_freq(t[1], getFrequency(k));  dt_form_row("PRZY CZĘSTOTLIWOŚCI", t[1]);
    dt_lc_text(t[2], LT_X, x);           dt_form_row("REAKTANCJA X", t[2]);
    dt_lc_text(t[3], LT_R, r);           dt_form_row("REZYSTANCJA SZEREGOWA", t[3]);
    { float q = dt_lc_val(LT_Q, k); if (q > 300) strcpy(t[4], "ponad 300"); else dt_lc_text(t[4], LT_Q, q); } dt_form_row("DOBROĆ Q", t[4]);
    freq_t fr; int n = dt_lc_res(&fr);
    if (n) dt_cat(dt_fmt_freq(t[5], fr), n == 1 ? " szer." : " równ."); else strcpy(t[5], "poza zakresem");
    dt_form_row("REZONANS", t[5]);
    dt_form_row("ZAKRES", dt_lc_names[U.lc_rng]);
    if (!M.note && (fabsf(x) > 1000 || fabsf(x) < 3)) M.note = "Wynik mniej dokładny: X daleko od 50 " OHM ". Zmień ZAKRES lub przesuń znacznik.";
    break;
  }
  case V_GEN: {
    M.screen = DT_SCR_CHART; M.chart = DT_CHART_GEN;
    M.title = U.gen_src ? dt_bal[U.bal].name : "WYKRES L / C";
    M.cal = dt_cal_state();
    M.f0 = frequency0; M.f1 = frequency1;
    if (U.gen_src) dt_set_keys("WRÓĆ", NULL, NULL, NULL); else dt_set_keys("WRÓĆ", "WYKRES", NULL, NULL);
    M.gen_name = U.gen_src ? (U.bal_loss ? "STRATY" : "SWR") : dt_lc_tn[U.lc_tr];
    if (!U.have || sweep_points < 2) break;
    if (U.mk >= DT_CHART_MAX) U.mk = DT_CHART_MAX - 1;
    float hi = 0, s[DT_CHART_MAX / 4 + 1]; int ns = 0;
    for (int i = 0; i < DT_CHART_MAX; i++) {
      float v = dt_gen_val(i), a = fabsf(v);
      M.ca[i] = v;
      if (a > hi) hi = a;
      if (i % 4 == 0 && a > 0) { int j = ns++; while (j > 0 && s[j - 1] > a) { s[j] = s[j - 1]; j--; } s[j] = a; }   // posortowana probka: mediana
    }
    // Przy rezonansie wartosci uciekaja: skala najwyzej piec razy mediana, reszta ucieta (|Z| nizej: logarytmicznie)
    float md = ns ? s[ns / 2] * 5 : 0;
    if (U.gen_src && !U.bal_loss) hi = hi > 5 ? 10 : hi > 3 ? 5 : 3;
    else {
      if (hi > md && md > 0) hi = md;
      float d = 0.01f;
      while (d * 10 < hi) d *= 10;
      hi = hi <= d ? d : hi <= 2 * d ? 2 * d : hi <= 5 * d ? 5 * d : 10 * d;
    }
    float v = M.ca[U.mk];
    M.gen_hi = hi;
    M.gen_lo = !U.gen_src && U.lc_tr == LT_X ? -hi : U.gen_src && !U.bal_loss ? 1 : 0;
    M.chart_n = DT_CHART_MAX; M.mk = U.mk; M.mk_f = getFrequency(dt_pt(U.mk));
    if (U.gen_src) { dt_fmt_fixed(t[0], v > 99 ? 99 : v, 2); dt_fmt_fixed(t[1], hi, hi < 10 ? 1 : 0); if (U.bal_loss) { strcat(t[0], " dB"); strcat(t[1], " dB"); } }
    else { dt_lc_text(t[0], U.lc_tr, v); dt_lc_text(t[1], U.lc_tr, hi); }
    M.gen_txt = t[0]; M.gen_top = t[1];
    M.gen_bot = M.gen_lo > 0 ? "1" : "0";
    if (M.gen_lo < 0) { t[2][0] = '\x81'; strcpy(t[2] + 1, t[1]); M.gen_bot = t[2]; }
    if (!U.gen_src && U.lc_tr == LT_Z) {           // |Z| w skali logarytmicznej 1 om do 10 kiloomow: caly rezonans na jednym wykresie
      for (int i = 0; i < DT_CHART_MAX; i++) M.ca[i] = M.ca[i] > 1 ? dt_log10(M.ca[i]) : 0;
      M.gen_lo = 0; M.gen_hi = 4; M.gen_top = "10 k" OHM; M.gen_bot = "1 " OHM;
    }
    M.note = "Pokrętło lub dotyk przesuwa znacznik";
    break;
  }
  case V_BALT:
    M.screen = DT_SCR_LIST; M.title = "BALUNY I ENDFED";
    for (int i = 0; i < DT_BAL_N; i++) { M.items[i].label = dt_bal[i].name; M.items[i].value = dt_bal[i].use; }
    M.n_items = DT_BAL_N;
    M.note = dt_bal[U.sel < DT_BAL_N ? U.sel : 0].note;
    dt_set_keys("WRÓĆ", "GÓRA", "DÓŁ", "OTWÓRZ");
    break;
  case V_BAL: {
    static char title[24], note[120];
    dt_cat(dt_cat(dt_cat(title, "BALUN "), dt_bal[U.bal].name), U.bal_loss ? " STRATY" : " SWR");
    M.screen = DT_SCR_MENU; M.title = title; M.sel = 0xFF;
    M.cal = dt_cal_state();
    M.n_items = DT_BAND_VU_FIRST;
    for (int b = 0; b < DT_BAND_VU_FIRST; b++) {
      M.items[b].label = dt_bands[b].name; M.items[b].value = "-";
      if (!U.have || U.s21_need) continue;
      int a = dt_bal_k(dt_band_lo(b)), e = dt_bal_k(dt_band_hi(b));
      float w = 0;
      for (int k = a; k <= e; k++) { float v = U.bal_loss ? dt_bal_db(k) : dt_bal_swr(k); if (v > w) w = v; }
      char *p = dt_multi_txt[b];
      M.items[b].value = p;
      if (U.bal_loss) {
        p = dt_cat(dt_fmt_fixed(p, w, 1), " dB  ");
        dt_cat(dt_fmt_uint(p, (uint32_t)(100 * vna_expf(-0.2302585f * w) + 0.5f)), "%");
        M.items[b].stars = w <= 0.4f ? 5 : w <= 0.7f ? 4 : w <= 1 ? 3 : w <= 1.5f ? 2 : w <= 2.5f ? 1 : 0;
        M.items[b].value_good = w <= 1; M.items[b].value_warn = w > 2;
      } else {
        if (w > 9.99f) strcpy(p, "ponad 10"); else dt_fmt_fixed(p, w, 2);
        M.items[b].stars = dt_stars(w);
        M.items[b].value_good = w <= 1.5f; M.items[b].value_warn = w > 2;
      }
    }
    char *p = note;
    if (U.s21_need) p = dt_cat(p, U.s21_need == 1 ? "Brakuje kroku THRU w kalibracji KF. Naciśnij THRU." : "Najpierw skalibruj całe KF.");
    else {
      p = dt_cat(p, U.bal_loss ? "Wejście: PORT 1. Wyjście przez " : "Wejście: PORT 1. Na wyjściu ");
      p = dt_cat(dt_fmt_uint(p, dt_bal_r()), " " OHM);
      dt_cat(p, U.bal_loss ? " do środka PORT 2, masy razem." : ", bezindukcyjny.");
    }
    M.note = note;
    if (U.s21_need) dt_set_keys("WRÓĆ", U.bal_loss ? "SWR" : NULL, NULL, NULL);
    else dt_set_keys("WRÓĆ", "REZYST.", U.bal_loss ? "SWR" : "STRATY", "WYKRES");
    if (U.s21_need) M.keys[U.bal_loss ? 2 : 1] = U.s21_need == 1 ? "THRU" : "KALIBR.";
    break;
  }
  }
}

//------------------------------------------------------------------------------
// Obsluga
//------------------------------------------------------------------------------
static int dt_pl_len(void) {
  switch (U.view) {
  case V_CALC:  return C_COUNT;
  case V_CALCF: return dt_calc_ins(U.calc);
  case V_BALT:  return DT_BAL_N;
  }
  return 0;
}

static void dt_num_enter(void) {
  float v = dt_num_typed();
  uint8_t t = U.kp_target, sel = U.kp_sel;
  bool typed = U.kp[0] != 0;
  if (typed && !(v > 0) && !dt_num_signed()) { U.kp_err = "Wpisz liczbę większą od 0"; U.dirty = true; return; }
  if (U.kp_neg) v = -v;
  U.kp_neg = 0;
  if (t == DT_KPT_CALC) { if (typed) dt_calc_v[U.calc][sel] = v; dt_go(V_CALCF, sel); }
  else {
    if (typed) U.bal_r = v > 60000 ? 60000 : v < 1 ? 1 : (uint16_t)(v + 0.5f);
    dt_go(V_BAL, 0);
  }
}

static void dt_back(void);
static void dt_move(int d);
static bool dt_pl_back(void) {
  switch (U.view) {
  case V_CALC:  dt_go(V_MENU, M_CALC); return true;
  case V_CALCF: dt_go(V_CALC, U.calc); return true;
  case V_LC:    dt_go(V_ADV, A_LC); return true;
  case V_BALT:  dt_go(V_ADV, A_BAL); return true;
  case V_BAL:   dt_go(V_BALT, U.bal); return true;
  case V_GEN:   dt_go(U.gen_src ? V_BAL : V_LC, 0); return true;
  case V_KEYPAD:
    if (U.kp_target < DT_KPT_CALC) return false;
    dt_go(U.kp_target == DT_KPT_CALC ? V_CALCF : V_BAL, U.kp_target == DT_KPT_CALC ? U.kp_sel : 0);
    return true;
  }
  return false;
}

static void dt_gen_open(uint8_t src) {
  U.gen_src = src;
  if (!src) { U.lc_tr = LT_X; if (U.have && U.mk_set == 0) U.mk_set = 1; }
  else if (!U.mk_set) { U.mk = DT_CHART_MAX / 2; U.mk_set = 1; }
  dt_go(V_GEN, 0);
}
static void dt_gen_next(void) {
  if (U.gen_src) return;
  U.lc_tr = (U.lc_tr + 1) % LT_COUNT; U.dirty = true;
}

static bool dt_pl_select(void) {
  switch (U.view) {
  case V_CALC:
    U.calc = U.sel;
    if (U.calc == C_MATCH && dt_band >= 0 && U.have && dt_cal_state()) {      // impedancja anteny z ostatniego pomiaru na CELU
      freq_t f = dt_target_freq ? dt_target_freq : dt_band_center(dt_band);
      float gr, gi, r, x;
      if (f >= frequency0 && f <= frequency1) {
        dt_point(dt_bal_k(f), &gr, &gi, &r, &x);
        if (gr * gr + gi * gi < 0.9f) { float *v = dt_calc_v[C_MATCH]; v[0] = (float)(f / 1000) / 1000.0f; v[1] = r; v[2] = x; }
      }
    }
    U.mt_n = 0;
    dt_go(V_CALCF, 0); return true;
  case V_CALCF: dt_calc_edit(); return true;
  case V_BALT:  if (U.bal != U.sel) U.bal_r = 0; U.bal = U.sel; U.bal_loss = 0; dt_go(V_BAL, 0); dt_bal_setup(); return true;
  case V_LC:    if (!U.lc_need) dt_gen_open(0); return true;
  case V_BAL:   if (!U.s21_need) dt_gen_open(1); return true;
  case V_GEN:   dt_gen_next(); return true;
  }
  return false;
}

static bool dt_pl_key(int k) {
  switch (U.view) {
  case V_LC:
    if (k == 0) dt_back();
    if (k == 1) dt_lc_next();
    if (k == 2) { if (U.lc_need) dt_go(V_CAL_SETUP, 0); else { U.mk_set = 0; U.dirty = true; } }
    if (k == 3) dt_gen_open(0);
    return true;
  case V_CALCF:
    if (U.calc != C_MATCH || k == 0 || k == 3) return false;
    if (k == 1) dt_move(1); else U.mt_n++;
    U.dirty = true;
    return true;
  case V_GEN:
    if (k == 0) dt_back(); else dt_gen_next();
    return true;
  case V_BAL:
    if (k == 0) { dt_back(); return true; }
    if (U.s21_need && k == (U.bal_loss ? 2 : 1)) {
      if (U.s21_need == 1) dt_thru_open(V_BAL); else dt_go(V_CAL_SETUP, 0);
      return true;
    }
    if (U.s21_need || k == 2) { U.bal_loss ^= 1; U.bal_r = 0; dt_bal_setup(); return true; }   // inny uklad, wiec i inny rezystor
    if (k == 1) dt_num_open(DT_KPT_BAL, "Rezystor, " OHM);
    if (k == 3) dt_gen_open(1);
    return true;
  }
  return false;
}
