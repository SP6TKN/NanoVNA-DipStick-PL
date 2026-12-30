NanoVNA SAA-2N / DipStick saa2n-2.0 - polskie tlumaczenie

Archiwum zawiera przetlumaczone pliki:
  vna_modules/dt_ui.c
  vna_modules/dt_screens.c

Instalacja:
1. Zamknij edytory plikow projektu.
2. Wypakuj zawartosc ZIP do glownego folderu repozytorium NanoVNA-DipStick,
   tak aby pliki trafily do folderu vna_modules.
3. Potwierdz zastapienie obu plikow.
4. W Git Bash przejdz do NANOVNA_V2 i wykonaj:
     make clean
     make
5. Nowy plik BIN powinien pojawic sie w NANOVNA_V2/build/.

Uwaga:
- Zachowaj kopie oryginalnego firmware i plikow zrodlowych.
- To tlumaczenie bez polskich znakow diakrytycznych, ze wzgledu na ograniczenia
  czcionki firmware.
- Przed wgraniem sprawdz rozmiar i poprawnosc nowego pliku BIN oraz zgodnosc
  z modelem SAA-2N i ekranem 4 cale.
