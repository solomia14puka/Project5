#include "work.h"
#include <future>
#include <chrono>
#include <thread>
#include <syncstream>
#include <iostream>

using namespace std;
using namespace std::chrono;

static inline void sleep_and_print(seconds dur, const std::string& name) {
    this_thread::sleep_for(dur);
    osyncstream(cout) << name << '\n';
}

void slow(const std::string& name) { sleep_and_print(7s, name); }
void quick(const std::string& name) { sleep_and_print(1s, name); }

void work() {
    osyncstream(cout) << "Calculation starts.\n";

    const auto t0 = steady_clock::now();

    // Ëàíöþæîê A: A1(quick) -> A2(slow) -> A3(quick)
    auto futA = std::async(std::launch::async, [] {
        quick("A1");
        slow("A2");
        quick("A3");
        return true; 
        });

    // Ëàíöþæîê B: B1(quick) -> B2(slow) -> B3(quick)
    auto futB = std::async(std::launch::async, [] {
        quick("B1");
        slow("B2");
        quick("B3");
        return true;
        });

    futA.get();
    futB.get();

    auto futC = std::async(std::launch::async, [] {
        quick("C");
        return true;
        });
    futC.get();

    const auto t1 = steady_clock::now();
    const auto total_s = duration_cast<seconds>(t1 - t0).count();

    osyncstream(cout) << "Total time: " << total_s << " s\n";
    osyncstream(cout) << "Work is done!\n";
}
