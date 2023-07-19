#include <iostream>
#include <thread>
#include <vector>
#include <cmath>
#include <iomanip>
#include <typeinfo>

double g_thr_res[1024];

// using namespace std;
void sum(int from, int to, int idx) {
    double numerator, denominator, fraction;
    for (int i = from; i <= to; ++i) {
        numerator = std::sqrt(i+1) + i;
        denominator = std::sqrt((double)i*i + i + 1);
        fraction = numerator / denominator;
        if (std::isnan(fraction)) {
            std::cout << i << " MORE " << fraction << " = " << numerator << " / " << denominator << std::endl;
            exit(0);
        }
        // std::cout << "i:" << i << ", " << "fraction: " << fraction << " = " << numerator << "/" << denominator << std::endl;
        g_thr_res[idx] += fraction;
    }
}

int main ( void ) {
    int sum_lim, thr_numb;
    std::cout << "sum limit:" << std::endl;
    std::cin >> sum_lim;
    std::cout << "number of threads:" << std::endl;
    std::cin >> thr_numb;

    double sum_res = 0;
    int from = 0, chunk = sum_lim / thr_numb, to = chunk;
    std::vector<std::thread> thrs;

    for (int i=0; i < thr_numb; ++i) {
        thrs.push_back(std::thread(sum, from, to, i));
        from = to+1;
        i == thr_numb-2 ? to = sum_lim - 1 : to += chunk;
    }

    for (auto&thr : thrs) {
        thr.join();
    }

    for (auto thr_res : g_thr_res) {
        if (thr_res)
            sum_res = sum_res + thr_res;
    }

    std::cout << "The result is " << std::setprecision(10) << sum_res << std::endl;
    return 0;
}