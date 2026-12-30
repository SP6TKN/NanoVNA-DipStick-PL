# NanoVNA-DipStick PL – polska wersja dla NanoVNA V2_2 / SAA-2N

**Polskie tłumaczenie i dostosowanie firmware DipStick dla NanoVNA V2_2 z ekranem 4 cale, w tym Zeenko SAA-2N.**

Projekt udostępnia wygodny, pionowy interfejs analizatora antenowego z czytelnymi pomiarami SWR, narzędziami do strojenia anten oraz obsługą pomiarów przewodów koncentrycznych.

> **Ważne:** ta wersja jest przeznaczona dla NanoVNA V2_2 / SAA-2N z ekranem 4 cale. Nie wgrywaj jej do NanoVNA-H4, NanoVNA-H, NanoVNA-F, urządzeń z ekranem 2,8 cala ani innych wersji sprzętowych.

## Pobieranie

Najnowsze przygotowane wydanie znajdziesz w sekcji **Releases**:

- **Firmware BIN** – plik do wgrania bezpośrednio do kompatybilnego urządzenia.
- **ZIP projektu** – archiwum z kodem źródłowym i plikami projektu.

➡️ **[Przejdź do pobierania – Releases](../../releases)**

Wybierz odpowiednie wydanie, a następnie pobierz plik `.bin` albo archiwum ZIP z załączników danego wydania. Automatyczne archiwa „Source code” na GitHubie mogą nie zawierać zawartości podmodułów; do pracy ze źródłami zalecane jest klonowanie repozytorium z podmodułami.

## Co zawiera polska wersja?

- Polski interfejs użytkownika z zachowaniem standardowych oznaczeń technicznych, takich jak OPEN, SHORT, LOAD, THRU, RG-58 i SWR.
- Ekrany pomiarowe i funkcje strojenia anten.
- Czytelne wskazania SWR z progami kolorów:
  - **zielony** – SWR do 1,5,
  - **żółty** – SWR powyżej 1,5 do 2,0,
  - **czerwony** – SWR powyżej 2,0.
- Obsługę pomiarów i parametrów przewodów koncentrycznych.
- Dostosowanie interfejsu do ekranu 4 cale urządzenia NanoVNA V2_2 / SAA-2N.

## Instalacja firmware

1. Pobierz plik BIN z sekcji [Releases](../../releases).
2. Upewnij się, że masz urządzenie **NanoVNA V2_2 / SAA-2N z ekranem 4 cale**.
3. Uruchom tryb bootloadera zgodnie z instrukcją dla swojego urządzenia.
4. Wgraj pobrany plik firmware odpowiednim narzędziem.
5. Po uruchomieniu sprawdź orientację ekranu i działanie dotyku.

Przed aktualizacją zalecamy zachowanie kopii zapasowej danych i ustawień urządzenia. Nie przerywaj procesu programowania.

## Kod źródłowy i kompilacja

Repozytorium zawiera kod projektu oraz podmoduł `libopencm3`. Po sklonowaniu projektu należy pobrać podmoduły:

```bash
git clone --recurse-submodules https://github.com/SP6TKN/NanoVNA-DipStick-PL.git
```

Jeżeli repozytorium zostało już sklonowane bez podmodułów:

```bash
git submodule update --init --recursive
```

Szczegóły budowania firmware znajdują się w pliku [NANOVNA_V2/README.md](NANOVNA_V2/README.md).

## Pochodzenie projektu i podziękowania

Polska wersja bazuje na projekcie **NanoVNA-DipStick** oraz porcie dla NanoVNA V2_2. Zachowujemy informacje o autorach oryginalnego kodu i licencjach w plikach źródłowych.

- Oryginalny projekt DipStick: [HamRadioDude/NanoVNA-DipStick](https://github.com/HamRadioDude/NanoVNA-DipStick)
- Port NanoVNA V2_2: [ukbodypilot/NanoVNA-V2-DipStick](https://github.com/ukbodypilot/NanoVNA-V2-DipStick)
- Firmware NanoVNA V2: [nanovna-v2/NanoVNA2-firmware](https://github.com/nanovna-v2/NanoVNA2-firmware)

**Tłumaczenie i polskie dostosowanie:** Hubert SP6TKN.

## Zgłaszanie problemów

Uwagi dotyczące polskiego tłumaczenia lub działania tej wersji można zgłaszać w sekcji [Issues](../../issues). W zgłoszeniu podaj model urządzenia, wersję firmware oraz opis problemu. Przy problemach z pomiarem pomocne będą również zdjęcia ekranu.

## Licencja

Projekt bazuje na oprogramowaniu udostępnianym na licencjach wskazanych w plikach źródłowych. Przed dalszym rozpowszechnianiem lub modyfikacją należy zapoznać się z plikiem [LICENSE](LICENSE) oraz informacjami licencyjnymi poszczególnych komponentów.

---

**NanoVNA-DipStick PL** · 73!
