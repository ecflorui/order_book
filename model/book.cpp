#include "book.hpp"

// TODO: implement each function. These stubs only make the project compile.

bool OrderBook::add(uint64_t, Side, uint32_t, uint32_t) { return false; }

bool OrderBook::reduce(uint64_t, uint32_t) { return false; }

bool OrderBook::remove(uint64_t) { return false; }

bool OrderBook::replace(uint64_t, uint64_t, uint32_t, uint32_t) { return false; }

std::optional<Level> OrderBook::best_bid() const { return std::nullopt; }

std::optional<Level> OrderBook::best_ask() const { return std::nullopt; }

std::size_t OrderBook::live_orders() const { return 0; }

std::size_t OrderBook::peak_orders() const { return 0; }
