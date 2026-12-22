// Limit order book for one stock. The rules are in docs/spec.md.
#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>

enum class Side { Buy, Sell };

struct Level {
    uint32_t price;   // units of $0.0001
    uint64_t shares;  // total over all orders at this price
};

class OrderBook {
public:
    // Each returns false, leaving the book unchanged, if the call is invalid.
    bool add(uint64_t id, Side side, uint32_t price, uint32_t shares);
    bool reduce(uint64_t id, uint32_t shares);
    bool remove(uint64_t id);
    bool replace(uint64_t old_id, uint64_t new_id, uint32_t price, uint32_t shares);

    // Empty if that side has no orders.
    std::optional<Level> best_bid() const;
    std::optional<Level> best_ask() const;

    std::size_t live_orders() const;
    std::size_t peak_orders() const;

private:
    // TODO: choose your containers. See "State" in docs/spec.md.
};
