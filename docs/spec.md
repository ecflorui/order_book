# Layer 1 spec: the order book model

The model tracks **one stock**. It takes messages that are already decoded and
always knows the best bid and best ask.

## State

- **Live orders:** order ID -> side, price, shares left.
- **Price levels:** for each side, price -> total shares at that price.

Prices are integers in units of $0.0001, as in ITCH: $10.02 is `100200`.

## Operations

| Call | ITCH messages | Effect |
|---|---|---|
| `add` | A, F | Store the order; add its shares to its level |
| `reduce` | E, C, X | Subtract shares from the order and its level |
| `remove` | D | Subtract all remaining shares; forget the order |
| `replace` | U | Remove the old order; add a new ID on the **same side** |

## Rules

1. An order with no shares left is no longer live.
2. A level with no shares left no longer exists, so it cannot be the best price.
3. Best bid is the highest buy price. Best ask is the lowest sell price.
4. An invalid call returns `false` and changes **nothing**. Invalid means:
   - an unknown order ID, or adding an ID that is already live
   - zero shares, or reducing by more shares than the order has left
   - replacing with a new ID that is already live (including the old ID)
5. `peak_orders` is the most orders that were ever live at once. It will size the
   hardware order table. A replace never raises it.

## ITCH 5.0 layouts (for the file reader, after the book works)

All integers are big-endian. Offsets are in bytes. Every message starts with:
type (0, 1 byte), stock locate (1, 2 bytes), tracking number (3, 2 bytes),
timestamp in ns since midnight (5, 6 bytes).

| Type | Length | Fields after the header, as name @offset:size |
|---|---|---|
| A Add | 36 | order @11:8, side `B`/`S` @19:1, shares @20:4, stock @24:8, price @32:4 |
| F Add with MPID | 40 | same as A, then MPID @36:4 |
| E Executed | 31 | order @11:8, shares @19:4, match number @23:8 |
| C Executed with price | 36 | order @11:8, shares @19:4, match number @23:8, printable @31:1, price @32:4 |
| X Cancel | 23 | order @11:8, shares cancelled @19:4 |
| D Delete | 19 | order @11:8 |
| U Replace | 35 | old order @11:8, new order @19:8, shares @27:4, price @31:4 |

The price in C is the execution price. The shares still come off the level where
the order was **resting**, which is why `reduce` takes no price.

Check these against NASDAQ's TotalView-ITCH 5.0 document before writing the reader.

## Questions to answer before layer 2

- Which operations need a lookup by order ID? What would that be in hardware?
- When the best level empties, how does your model find the next one? How many
  memory reads would that take?
- What if two messages in a row change the same order?
