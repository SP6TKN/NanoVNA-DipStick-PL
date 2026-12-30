# DipStick 2.0 — polska wersja robocza

Ta gałąź zawiera rozpoczętą lokalizację interfejsu DipStick dla NanoVNA V2_2 / SAA-2N.

## Zmiany

- Dodano obsługę polskich znaków UTF-8 w warstwie tekstowej interfejsu.
- Dodano glify: ą ć ę ł ń ó ś ź ż oraz Ą Ć Ę Ł Ń Ó Ś Ź Ż do fontów tekstowych.
- Zaktualizowano generator `tools/dtfont.py`, aby zachowywał dodatkowe glify przy regeneracji fontów.
- Uzupełniono polskie napisy w ekranach DipStick i w opisach pomocy.
- Zachowano nazwy standardów i oznaczenia pomiarowe (SWR, VF, RG-58, LMR-400, PORT 1/2, OPEN/SHORT/LOAD).

## Kontrola

- `vna_modules/dt_gfx.c` i `vna_modules/dt_fonts.c` kompilują się na hoście GCC z `-Wall -Wextra -Werror`.
- Symulator interfejsu dla wariantu `DT_V2` przechodzi: `ALL PASSED: 0 failure(s)`.
- Nie wykonano jeszcze kompilacji firmware ARM ani testu na fizycznym SAA-2N. W środowisku roboczym nie ma `arm-none-eabi-gcc`.

## Budowanie firmware

W katalogu `NANOVNA_V2` uruchom standardowe polecenie `make` w środowisku z toolchainem `arm-none-eabi-gcc` i wymaganym submodułem `libopencm3`. Wynik należy zweryfikować przed wgraniem do urządzenia.

**To jest wydanie źródłowe do dalszej weryfikacji, nie gotowy plik BIN do flashowania.**
