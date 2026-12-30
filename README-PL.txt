Polskie tlumaczenie interfejsu NanoVNA-DipStick SAA-2N (saa2n-2.0)

Zawartosc:
  vna_modules/dt_ui.c
  vna_modules/dt_screens.c

Instalacja:
1. Zrob kopie zapasowa tych dwoch plikow w swoim repozytorium.
2. Rozpakuj to archiwum do glownego katalogu repozytorium NanoVNA-DipStick
   (tego, w ktorym znajduja sie katalogi NANOVNA_V2 i vna_modules).
3. Zgodzi sie na nadpisanie obu plikow.
4. Otworz Git Bash i przejdz do NANOVNA_V2.
5. Uruchom:
      make clean
      make

Uwagi:
- Tlumaczenie uzywa polszczyzny bez znakow diakrytycznych, aby uniknac
  problemow z czcionka firmware.
- Nazwy standardow, zakresow, pasm, protokolow i elementow kalibracyjnych
  (OPEN/SHORT/LOAD/THRU) pozostawiono tam, gdzie pomagaja uniknac pomylek.
- To jest wersja zrodlowa do kompilacji, nie gotowy plik BIN.
- Po kompilacji nalezy sprawdzic napisy na urzadzeniu; niektore dluzsze
  etykiety moga wymagac dalszego skrocenia.
