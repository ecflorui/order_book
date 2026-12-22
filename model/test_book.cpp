// Tests for OrderBook, roughly in the order worth making them pass.
#include <cstdio>

#include "book.hpp"

static bool ok;  // result of the current test

#define CHECK(cond)                                              \
    do {                                                         \
        if (!(cond)) {                                           \
            std::printf("    line %d: %s\n", __LINE__, #cond);   \
            ok = false;                                          \
        }                                                        \
    } while (0)

static bool is(std::optional<Level> level, uint32_t price, uint64_t shares) {
    return level && level->price == price && level->shares == shares;
}

// The example book: bids 300 @ $10.01, 800 @ $10.00; asks 200 @ $10.02, 500 @ $10.03.
static OrderBook example() {
    OrderBook b;
    CHECK(b.add(1, Side::Buy, 100100, 300));
    CHECK(b.add(2, Side::Buy, 100000, 800));
    CHECK(b.add(3, Side::Sell, 100200, 200));
    CHECK(b.add(4, Side::Sell, 100300, 500));
    return b;
}

static void empty_book() {
    OrderBook b;
    CHECK(!b.best_bid());
    CHECK(!b.best_ask());
    CHECK(b.live_orders() == 0);
}

static void add_sets_best_prices() {
    OrderBook b = example();
    CHECK(is(b.best_bid(), 100100, 300));
    CHECK(is(b.best_ask(), 100200, 200));
    CHECK(b.live_orders() == 4);
}

static void orders_share_a_level() {
    OrderBook b = example();
    CHECK(b.add(5, Side::Sell, 100200, 100));
    CHECK(is(b.best_ask(), 100200, 300));
    CHECK(b.reduce(3, 200));  // the original order is used up
    CHECK(is(b.best_ask(), 100200, 100));
    CHECK(b.live_orders() == 4);
}

static void partial_reduce() {
    OrderBook b = example();
    CHECK(b.reduce(1, 100));
    CHECK(is(b.best_bid(), 100100, 200));
    CHECK(b.live_orders() == 4);
}

static void emptied_level_moves_best() {
    OrderBook b = example();
    CHECK(b.reduce(3, 200));
    CHECK(is(b.best_ask(), 100300, 500));
    CHECK(b.remove(1));
    CHECK(is(b.best_bid(), 100000, 800));
    CHECK(b.live_orders() == 2);
}

static void remove_uses_remaining_shares() {
    OrderBook b = example();
    CHECK(b.add(5, Side::Buy, 100100, 50));
    CHECK(b.reduce(1, 100));
    CHECK(b.remove(1));
    CHECK(is(b.best_bid(), 100100, 50));
}

static void replace_keeps_side() {
    OrderBook b = example();
    CHECK(b.replace(1, 5, 100150, 400));
    CHECK(is(b.best_bid(), 100150, 400));
    CHECK(is(b.best_ask(), 100200, 200));
    CHECK(!b.remove(1));  // the old ID is gone
    CHECK(b.remove(5));
    CHECK(is(b.best_bid(), 100000, 800));
}

static void invalid_calls_change_nothing() {
    OrderBook b = example();
    CHECK(!b.add(1, Side::Buy, 100190, 10));      // ID already live
    CHECK(!b.add(9, Side::Buy, 100190, 0));       // zero shares
    CHECK(!b.reduce(99, 10));                     // unknown ID
    CHECK(!b.reduce(1, 0));                       // zero shares
    CHECK(!b.reduce(1, 301));                     // more than remain
    CHECK(!b.remove(99));                         // unknown ID
    CHECK(!b.replace(99, 9, 100190, 10));         // unknown old ID
    CHECK(!b.replace(1, 2, 100190, 10));          // new ID already live
    CHECK(!b.replace(1, 1, 100190, 10));          // new ID is the old ID
    CHECK(!b.replace(1, 9, 100190, 0));           // zero shares
    CHECK(is(b.best_bid(), 100100, 300));
    CHECK(is(b.best_ask(), 100200, 200));
    CHECK(b.live_orders() == 4);
}

static void peak_is_a_high_water_mark() {
    OrderBook b = example();
    CHECK(b.replace(1, 5, 100100, 300));
    CHECK(b.peak_orders() == 4);  // a replace never raises it
    CHECK(b.remove(5));
    CHECK(b.remove(2));
    CHECK(b.live_orders() == 2);
    CHECK(b.peak_orders() == 4);
}

static void emptied_book() {
    OrderBook b = example();
    for (uint64_t id = 1; id <= 4; ++id) CHECK(b.remove(id));
    CHECK(!b.best_bid());
    CHECK(!b.best_ask());
    CHECK(b.live_orders() == 0);
}

int main() {
    int failed = 0;
#define RUN(test)                                             \
    do {                                                      \
        ok = true;                                            \
        std::printf("%s\n", #test);                           \
        test();                                               \
        std::printf("    %s\n", ok ? "pass" : "FAIL");        \
        failed += !ok;                                        \
    } while (0)

    RUN(empty_book);
    RUN(add_sets_best_prices);
    RUN(orders_share_a_level);
    RUN(partial_reduce);
    RUN(emptied_level_moves_best);
    RUN(remove_uses_remaining_shares);
    RUN(replace_keeps_side);
    RUN(invalid_calls_change_nothing);
    RUN(peak_is_a_high_water_mark);
    RUN(emptied_book);

    std::printf("\n%d failed\n", failed);
    return failed != 0;
}
