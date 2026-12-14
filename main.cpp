/**
 * @file main.cpp
 * @brief Wielowątkowe obliczanie przybliżonej wartości liczby PI metodą całkowania numerycznego.
 * @details Wykorzystuje bibliotekę standardową std::thread (POSIX Threads / Win32) oraz wyrażenia lambda.
 * @author Michał Tokarz
 * @date 2026
 */

#include <iostream>
#include <iomanip>
#include <vector>
#include <thread>
#include <chrono>
#include <cmath>
#include <string>
#include <stdexcept>

/**
 * @brief Funkcja podcałkowa f(x) = 4 / (1 + x^2) na przedziale [0, 1].
 * @param x Punkt z przedziału [0, 1].
 * @return Wartość funkcji podcałkowej w punkcie x.
 */
inline double f(double x) noexcept {
    return 4.0 / (1.0 + x * x);
}

/**
 * @brief Oblicza przybliżenie liczby PI metodą prostokątów (punkt środkowy) z użyciem wielu wątków.
 * @param num_intervals Liczba podprzedziałów całkowania na przedziale [0, 1].
 * @param num_threads Liczba wątków roboczych std::thread.
 * @return Przybliżona wartość liczby PI.
 */
double compute_pi_parallel(unsigned long long num_intervals, unsigned int num_threads) {
    if (num_intervals == 0) {
        throw std::invalid_argument("Liczba podprzedzialow musi byc wieksza od zera.");
    }
    if (num_threads == 0) {
        throw std::invalid_argument("Liczba watkow musi byc wieksza od zera.");
    }
    if (num_threads > num_intervals) {
        num_threads = static_cast<unsigned int>(num_intervals);
    }

    const double step = 1.0 / static_cast<double>(num_intervals);
    std::vector<double> partial_sums(num_threads, 0.0);
    std::vector<std::thread> workers;
    workers.reserve(num_threads);

    const unsigned long long base_chunk = num_intervals / num_threads;
    const unsigned long long remainder = num_intervals % num_threads;

    // Wyrażenie lambda wykonywane przez każdy wątek roboczy
    auto worker_task = [step, &partial_sums](unsigned int thread_id,
                                             unsigned long long start_idx,
                                             unsigned long long end_idx) {
        double local_sum = 0.0;
        for (unsigned long long i = start_idx; i < end_idx; ++i) {
            const double x = (static_cast<double>(i) + 0.5) * step;
            local_sum += 4.0 / (1.0 + x * x);
        }
        partial_sums[thread_id] = local_sum * step;
    };

    unsigned long long current_start = 0;
    for (unsigned int t = 0; t < num_threads; ++t) {
        const unsigned long long chunk_size = base_chunk + (t < remainder ? 1ULL : 0ULL);
        const unsigned long long current_end = current_start + chunk_size;
        workers.emplace_back(worker_task, t, current_start, current_end);
        current_start = current_end;
    }

    for (auto& worker : workers) {
        if (worker.joinable()) {
            worker.join();
        }
    }

    double total_pi = 0.0;
    for (double part : partial_sums) {
        total_pi += part;
    }
    return total_pi;
}

int main(int argc, char* argv[]) {
    unsigned long long intervals = 100000000ULL;
    unsigned int threads = 4;

    if (argc == 3) {
        try {
            intervals = std::stoull(argv[1]);
            threads = static_cast<unsigned int>(std::stoul(argv[2]));
        } catch (const std::exception& ex) {
            std::cerr << "Blad argumentow wiersza polecen: " << ex.what() << "\n";
            return 1;
        }
    } else if (argc == 1) {
        std::cout << "Podaj liczbe podprzedzialow calkowania (np. 100000000): ";
        if (!(std::cin >> intervals)) {
            std::cerr << "Nieprawidlowa liczba podprzedzialow.\n";
            return 1;
        }
        std::cout << "Podaj liczbe watkow (np. 1..50): ";
        if (!(std::cin >> threads)) {
            std::cerr << "Nieprawidlowa liczba watkow.\n";
            return 1;
        }
    } else {
        std::cerr << "Uzycie: " << argv[0] << " [liczba_podprzedzialow liczba_watkow]\n";
        return 1;
    }

    try {
        const auto t_start = std::chrono::high_resolution_clock::now();
        const double pi_approx = compute_pi_parallel(intervals, threads);
        const auto t_end = std::chrono::high_resolution_clock::now();

        const std::chrono::duration<double> elapsed = t_end - t_start;
        constexpr double pi_ref = 3.14159265358979323846;
        const double abs_error = std::abs(pi_approx - pi_ref);

        std::cout << std::fixed << std::setprecision(15);
        std::cout << "Podprzedzialy : " << intervals << "\n";
        std::cout << "Liczba watkow : " << threads << "\n";
        std::cout << "Obliczone PI   : " << pi_approx << "\n";
        std::cout << "Blad bezwzgl. : " << std::scientific << std::setprecision(3) << abs_error << "\n";
        std::cout << std::fixed << std::setprecision(6);
        std::cout << "Czas obliczen : " << elapsed.count() << " s\n";
    } catch (const std::exception& ex) {
        std::cerr << "Wyjatek podczas obliczen: " << ex.what() << "\n";
        return 1;
    }

    return 0;
}
