# Testy symulatora DipStick PL

Testy wymagają GCC hostowego i są uruchamiane z katalogu `tools/sim`.

## Wspólny UI (test H4)

```bash
mkdir -p out
gcc -O1 -w -DDT_SIM_PL -fexec-charset=ISO-8859-2 -I../.. -I../../vna_modules \
  -o dt_sim_pl dt_sim.c ../../vna_modules/dt_screens.c \
  ../../vna_modules/dt_gfx.c ../../vna_modules/dt_fonts.c -lm
rm -f out/EKRAN*.BMP
./dt_sim_pl
```

## Konfiguracja NanoVNA V2_2 / SAA-2N 4 cale

```bash
mkdir -p out
gcc -O1 -w -DDT_V2 -DDT_SIM_PL -DDT_CUSTOM_RANGE -DDT_TUNE_UNCAL \
  -DDT_RES_MARK -DDT_ADVICE_GATE -DDT_S21 -DDT_CHOKE_JIG \
  -fexec-charset=ISO-8859-2 -I../.. -I../../vna_modules \
  -o dt_sim_pl_v2 dt_sim.c ../../vna_modules/dt_screens.c \
  ../../vna_modules/dt_gfx.c ../../vna_modules/dt_fonts.c -lm
rm -f out/EKRAN*.BMP
./dt_sim_pl_v2
```

Oczekiwany wynik końcowy obu konfiguracji: `WSZYSTKO OK: 0`.

To są testy hostowego symulatora, nie testy elektroniki urządzenia.
