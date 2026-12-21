import subprocess
import csv
import re
import matplotlib.pyplot as plt

# Konfiguracja eksperymentu
PROGRAM = "./cmake-build-release/pi_monte_carlo_integral"

PODZIALY = [
    100000000,
    1000000000,
    3000000000
]

LICZBA_WATKOW = range(1, 51)

# Plik z wynikami
PLIK_CSV = "wyniki.csv"

wyniki = {
    podzial: [] for podzial in PODZIALY
}

# Wykonywanie pomiarów
for podzial in PODZIALY:
    print(f"\nTest dla liczby podprzedzialow: {podzial}")

    for watki in LICZBA_WATKOW:
        print(f"  Liczba watkow: {watki}")

        try:
            # Uruchomienie programu C++
            rezultat = subprocess.run(
                [PROGRAM, str(podzial), str(watki)],
                capture_output=True,
                text=True,
                check=True
            )

            output = rezultat.stdout

            # Odczyt czasu z wyjścia programu
            # Dopasowanie np.:
            # Czas obliczen : 0.000722 s
            dopasowanie = re.search(
                r"Czas obliczen\s*:\s*([\d.]+)\s*s?",
                output,
                re.IGNORECASE
            )

            if dopasowanie:
                czas = float(dopasowanie.group(1))
                wyniki[podzial].append(czas)
                print(f"    Czas: {czas:.6f} s")
            else:
                print("    Nie znaleziono czasu w wyjściu programu.")
                wyniki[podzial].append(None)

        except subprocess.CalledProcessError as e:
            print(f"    Blad uruchomienia programu: {e}")
            print(e.stderr)
            wyniki[podzial].append(None)

        except FileNotFoundError:
            print(f"Nie znaleziono programu: {PROGRAM}")
            raise

# Zapis wyników do CSV
with open(PLIK_CSV, "w", newline="", encoding="utf-8") as plik:
    writer = csv.writer(plik)

    writer.writerow([
        "liczba_podprzedzialow",
        "liczba_watkow",
        "czas_wykonania_s"
    ])

    for podzial in PODZIALY:
        for watki, czas in enumerate(wyniki[podzial], start=1):
            writer.writerow([
                podzial,
                watki,
                czas if czas is not None else ""
            ])

print(f"\nWyniki zapisano do pliku: {PLIK_CSV}")

# Generowanie wykresu
plt.figure(figsize=(12, 7))

for podzial in PODZIALY:
    czasy = wyniki[podzial]

    plt.plot(
        list(LICZBA_WATKOW),
        czasy,
        marker="o",
        markersize=3,
        linewidth=1.5,
        label=f"N = {podzial:,}".replace(",", " ")
    )

plt.xlabel("Liczba wątków", fontsize=12)
plt.ylabel("Czas wykonania [s]", fontsize=12)
plt.title("Wydajność programu pi_monte_carlo_integral", fontsize=14)

plt.xticks(range(1, 51, 2))
plt.grid(True, linestyle="--", alpha=0.6)
plt.legend()
plt.tight_layout()

plt.savefig("wykres_wydajnosci.png", dpi=300)
plt.show()

print("Wykres zapisano jako: wykres_wydajnosci.png")