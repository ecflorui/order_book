# order_book

A hardware market data engine: decode NASDAQ ITCH messages and keep a live limit
order book on an FPGA, checked against a C++ model.

| Layer | What | Status |
|---|---|---|
| 1 | C++ order book, then replay of real ITCH files | in progress |
| 2 | SystemVerilog ITCH parser | |
| 3 | Order book A: fewest cycles | |
| 4 | Random tests, assertions, coverage | |
| 5 | Running on a Basys 3 with a latency histogram | |
| 6 | Order book B: highest clock, compared with A | |

## Layer 1

Read [docs/spec.md](docs/spec.md), implement `model/book.cpp`, then run:

```bash
make test
```
