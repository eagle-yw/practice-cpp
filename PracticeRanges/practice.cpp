#include <array>
#include <vector>
#include <print>
#include <algorithm>
#include <ranges>

int main(int argc, char* argv[]){
    std::println("practice ranges");

    auto arr = std::array{5, 7, 4, 2, 8, 6, 1, 9, 0, 3};
    std::ranges::sort(arr);
    std::println("{}", arr);

    auto transformed = std::views::transform(arr, [](int it) { return it + 1; });
    std::println("{}", arr);
    std::println("{}", transformed);

    auto vec = std::vector<int>();
    std::ranges::copy(std::views::transform(arr, [](int it) { return it + 1; }), std::back_inserter(vec));
    std::println("{}", vec);
 
    return 0;
}