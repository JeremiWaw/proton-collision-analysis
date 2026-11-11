# Symulacja i analiza zderzeń proton-proton przy √s = 13,6 TeV

## Opis projektu

Projekt obejmuje symulację zderzeń proton-proton przy energii środka masy **13,6 TeV** w programie **PYTHIA 8** oraz analizę cząstek końcowych za pomocą **ROOT 6** i C++17.

Pipeline składa się z trzech etapów:

1. `generator.cpp` - generuje 100 000 poprawnych zdarzeń i zapisuje informacje o cząstkach końcowych do `events.csv`.
2. `analizator.cpp` - odczytuje CSV i zapisuje 32 histogramy w `analysis.root`.
3. `draw_plots.C` - odczytuje histogramy i eksportuje każdy z nich jako PNG i PDF.

Analiza obejmuje cząstki naładowane, piony π⁺ i π⁻, kaony K⁺ i K⁻, protony i antyprotony, a także wszystkie cząstki końcowe (również neutralne).

## Wymagania

- Kompilator zgodny z **C++17** (np. GCC).
- **PYTHIA 8** - użyto wersji **8.312**.
- **ROOT 6** - użyto wersji **6.40.04**.

Przed kompilacją należy skonfigurować środowisko tak, aby polecenia `pythia8-config`, `root-config` i `root` były dostępne w terminalu, a biblioteki współdzielone mogły zostać załadowane. W zależności od sposobu instalacji ROOT może to wymagać uruchomienia skryptu `thisroot.sh`.

## Kompilacja

Po skonfigurowaniu środowiska ROOT i PYTHIA w katalogu projektu uruchom:

```bash
make
```

`Makefile` kompiluje `generator.cpp` i `analizator.cpp` w standardzie C++17, z ostrzeżeniami `-Wall -Wextra`. Wykorzystuje polecenia `pythia8-config` i `root-config` do pobrania odpowiednich flag i bibliotek. Dostępne są również `make generator` i `make analizator` do kompilacji pojedynczych programów oraz `make clean` do usunięcia tylko plików wykonywalnych.

Alternatywnie programy można skompilować ręcznie:

```bash
g++ -std=c++17 -Wall -Wextra $(pythia8-config --cxxflags) generator.cpp $(pythia8-config --libs) -o generator
g++ -std=c++17 -Wall -Wextra $(root-config --cflags) analizator.cpp $(root-config --libs) -o analizator
```

## Uruchomienie

```bash
./generator
./analizator
root -l -b -q draw_plots.C
```

Pliki wyjściowe:

- `events.csv` - pośredni zbiór danych (kolumny `event,id,charge,pt,eta,phi`).
- `analysis.root` - 32 histogramy ROOT.
- `h*.png`, `h*.pdf` - wykresy poszczególnych histogramów.

`events.csv` jest dużym plikiem pośrednim i nie musi być przechowywany w repozytorium: można go odtworzyć, uruchamiając generator. Do ponownego wykonania **samej wizualizacji** wystarczy dostarczony plik `analysis.root`.

## Prezentacja

[`Symulacja_i_analiza_zderzen_pp_13.6_TeV.pdf`](Symulacja_i_analiza_zderzen_pp_13.6_TeV.pdf) - prezentacja z opisem metodologii, wyników i ograniczeń analizy oraz kompletem 32 histogramów w dodatku.

## Konfiguracja symulacji

- Układ: **pp** (proton-proton).
- Energia środka masy: **√s = 13,6 TeV** (`Beams:eCM = 13600`, w GeV).
- Liczba pomyślnie wygenerowanych zdarzeń: **100 000**.
- Proces: **`SoftQCD:nonDiffractive = on`**.
- Ziarno generatora liczb pseudolosowych: **12345**.
- Selekcja: tylko cząstki końcowe (`isFinal()`).

Wybrany proces odpowiada **niedyfrakcyjnym zdarzeniom nieelastycznym**. Nie obejmuje całej próbki nieelastycznej, w szczególności zdarzeń dyfrakcyjnych. Stałe ziarno ułatwia odtwarzanie wyników przy tej samej wersji i konfiguracji oprogramowania.

## Histogramy

Dla ośmiu kategorii cząstek zapisano po cztery histogramy:

| Wielkość | Prefiks | Liczba binów | Zakres |
|---|---|---:|---|
| Krotność cząstek na zdarzenie, N | `hN_` | 400 | 0-400 |
| Pęd poprzeczny, p<sub>T</sub> | `hPt_` | 100 | 0-10 GeV/c |
| Pseudorapidity, η | `hEta_` | 100 | −5 do 5 |
| Bezwzględny kąt azymutalny, \|φ\| | `hPhi_` | 64 | 0-π |

Sufiksy: `ch` (wszystkie cząstki naładowane), `pip` (π⁺), `pim` (π⁻), `Kp` (K⁺), `Km` (K⁻), `p` (protony), `pbar` (antyprotony), `all` (wszystkie cząstki końcowe).

Kąt azymutalny jest zapisywany na histogramie jako `abs(phi)`, co odwzorowuje wartości z przedziału od −π do π na wymagany zakres od 0 do π. Histogramy zawierają **surowe liczności**, bez normalizacji. Na wykresach p<sub>T</sub> i N zastosowano **logarytmiczną skalę osi Y** - same wartości w binach nie są logarytmowane.

## Wyniki i ograniczenia

Dla otrzymanej próbki:

- **100 000** poprawnych zdarzeń.
- **23 927 596** cząstek końcowych.
- **11 426 670** cząstek naładowanych.

Wartości spoza zakresu osi trafiają do specjalnych binów ROOT: **underflow** i **overflow**, które nie są domyślnie widoczne na wykresach.

- W histogramie `hN_all` **17 100 zdarzeń (17,1%)** ma krotność co najmniej 400 i trafia do overflow.
- **24,63%** wszystkich cząstek końcowych (dla samych cząstek naładowanych: **25,63%**) ma pseudorapidity poza zakresem od −5 do 5.
- Histogramy pędu poprzecznego nie stosują dodatkowej selekcji względem η.

Wyniki należy interpretować z uwzględnieniem ograniczeń zakresów histogramów oraz wyboru procesu niedyfrakcyjnego.
