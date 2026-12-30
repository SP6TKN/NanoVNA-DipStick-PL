# DipStick PL 2.1 na NanoVNA V2_2 / Zeenko SAA-2N (4 cale)

Wydanie PL 2.1 jest wariantem źródłowym dla **NanoVNA V2_2 / Zeenko SAA-2N z ekranem 4 cale**. Nie jest przeznaczona dla NanoVNA-H4, NanoVNA-H, S-A-A-2 2.8", V2 Plus ani V2 Plus4.

## Wersja 2.1

Wydanie 2.1 porządkuje identyfikację wersji: ekran „O programie”, rejestry wersji firmware odczytywane przez USB i nazwa pliku wynikowego wskazują teraz 2.1. Nie zmienia to protokołu USB ani układu pamięci NanoVNA V2_2. Wariant SAA-2N compact wyłącza moduł kwarców (pomiar, listę i kalkulator filtra drabinkowego), aby ograniczyć zajętość pamięci Flash.

## Co zostało włączone

Dodatkowe moduły z dostarczonego przez autora źródła PL 1.3 są włączone do wspólnego interfejsu DipStick przez `vna_modules/dt_ui.c` (`dt_pl_ui.c`) i `vna_modules/dt_screens.c` (`dt_pl_screens.c`). Port V2_2 korzysta z tych samych modułów UI, więc nie trzeba emulować peryferiów H4 ani przenosić binarnego pliku H4.

Dostępne dodatkowe funkcje:

- **Ekran startowy SP6TKN** wyświetlany po uruchomieniu przez około 2 sekundy oraz dopasowane nagłówki ekranów.
- **Miernik L/C**: pomiar indukcyjności i pojemności z reaktancji, rezystancji szeregowej, dobroci Q i częstotliwości rezonansu. Własny zakres częstotliwości przydatny m.in. dla cewek w mH i kondensatorów o większej pojemności.
- **Kwarce**: moduł pomiaru i doboru kwarców został wyłączony w wariancie SAA-2N compact, aby ograniczyć zajętość pamięci Flash.
- **Baluny i transformatory**: pomiar SWR oraz strat transformatorów z użyciem PORT 2 i kalibracji THRU, dla wspólnej masy i poprawnie podłączonego obciążenia.
- **Kalkulatory antenowe i RF**: dipol, GP, EFHW, end-fed z cewką, pętla, odcinek kabla, straty kabla, VF, obwód LC, trap, przekładnia baluna, cewka powietrzna, toroid i dopasowanie LC.
- **Baza kabli koncentrycznych**: 17 typów kabla z typowym VF, impedancją i modelem tłumienia.
- **Wykresy pomocnicze** miernika L/C i balunów/transformatorów.

## Zmiany naprawcze dla V2_2

1. `NANOVNA_V2/Makefile` ustawia `-fexec-charset=ISO-8859-2`. Moduł grafiki mapuje polskie znaki z kodowania wykonawczego ISO-8859-2 do slotów fontu. Bez tej opcji poprawne wyświetlanie polskich znaków nie jest gwarantowane.
2. W `vna_modules/dt_ui.c` poprawiono wybór wiersza **„Tylko to pasmo”**. V2_2 ma cztery kalibracje presetowe, więc kalibracja własnego pasma jest piątą pozycją. Stary indeks wskazywał preset 1–3 GHz.
3. Uporządkowano identyfikator wariantu SAA-2N i tekst ekranu „O programie”.

## Budowanie pliku BIN

Do kompilacji potrzebne są:

- GNU Arm Embedded Toolchain z `arm-none-eabi-gcc`, `arm-none-eabi-g++`, `arm-none-eabi-objcopy`, `arm-none-eabi-nm` i `arm-none-eabi-size`;
- `make`, Python 3 oraz Git;
- biblioteka `libopencm3-gd32f3` używana jako submoduł.

Jeżeli korzystasz z pełnego klonu Git, pobierz submoduł poleceniem:

```bash
git submodule update --init --recursive
```

Jeżeli korzystasz z tej paczki ZIP (bez metadanych Git), z głównego katalogu projektu pobierz bibliotekę bezpośrednio:

```bash
git clone --depth 1 https://github.com/nanovna/libopencm3-gd32f3.git NANOVNA_V2/libopencm3
```

Następnie z głównego katalogu projektu:

```bash
make -C NANOVNA_V2 clean
make -C NANOVNA_V2
```

Oczekiwany plik:

```text
NANOVNA_V2/build/NanoVNA-V2_2-4inch_DipStick-V2.1-PL2.1-SAA2N.bin
```

Makefile i skrypt linkera kontrolują, czy tablica wektorów zaczyna się pod `0x08004000` (za bootloaderem urządzenia) oraz czy program mieści się w obszarze aplikacji. Nie zmieniaj adresów pamięci ani pliku linkera na wariant H4.

## Testy wykonane na hoście

Testy symulatora PL zostały świeżo skompilowane i uruchomione dla obu konfiguracji:

- H4 / wspólny UI: `WSZYSTKO OK: 0`;
- V2_2 4 cale z flagami funkcji z Makefile: `WSZYSTKO OK: 0`.

W teście V2_2 sprawdzany jest także pomiar cewki 1 mH na własnym zakresie po wykonaniu właściwej kalibracji. Wcześniejszy błąd testu ujawnił niewłaściwy indeks wiersza kalibracji; został poprawiony.

## Ważne ograniczenia i bezpieczeństwo

- **Nie wygenerowano tutaj pliku BIN**: w środowisku roboczym nie ma kompilatora `arm-none-eabi-*`, a katalog submodułu `libopencm3` jest pusty. Ta paczka zawiera poprawione źródła i testy hostowe, nie gotowy firmware do flashowania.
- Testy symulatora nie zastępują testów na fizycznym egzemplarzu SAA-2N. Po zbudowaniu należy sprawdzić pierwszy start, obrót ekranu, dotyk, jog, PORT 1/2, kalibrację OSL i THRU oraz wskazania pomiarowe.
- SAA-2N nie ma karty SD obsługiwanej przez ten port V2_2, więc **zrzuty ekranów na kartę SD z PL 1.3 nie są dostępne w tym wariancie**. Symulator hostowy może testować zapis zrzutów, lecz nie oznacza to obsługi karty SD przez sprzęt.
- Przed aktualizacją zachowaj kopię oryginalnego firmware i kalibracji. Używaj wyłącznie pliku `.bin` zbudowanego dla V2_2 4 cale. **Nie wgrywaj pliku H4 `.hex` ani H4 `.dfu`.**
- Instaluj przez bootloader i procedurę opisaną dla portu NanoVNA V2_2 / SAA-2N. Nie używaj adresu `0x08000000`; aplikacja zaczyna się za bootloaderem pod `0x08004000`.

## Autorstwo i licencja

Zachowaj informacje o autorach i licencjach oryginalnego DipStick, NanoVNA-D, portu V2_2 oraz polskich dodatków. Główna licencja projektu znajduje się w `LICENSE`; szczegóły komponentów i autorów opisano również w plikach README i w kodzie źródłowym. Nie usuwaj informacji o pochodzeniu kodu przy dalszym rozpowszechnianiu.
