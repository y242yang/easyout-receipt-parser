# easyout-receipt-parser

C++ library that parses raw OCR text from a receipt photo into structured data (line items, subtotal, tax, tip, total).

Part of the [EasyOut](https://github.com/y242yang/EasyOut) project.

## What it handles

- Line items with names and prices
- Optional quantity prefixes (`2x`, `3@`)
- Subtotal, tax, tip, total — case-insensitive, common keyword variants
- Dollar signs, comma-separated thousands
- Noisy lines (restaurant name, address, table number, dividers) — ignored if no price
- Missing subtotal — inferred by summing line items
- C API for Swift/Kotlin FFI

## API

### C++ (recommended)

```cpp
#include "receipt_parser.h"

std::string ocr_text = /* text from your OCR model */;
receipt_parser::Receipt r = receipt_parser::parse(ocr_text);

for (auto& item : r.items) {
    // item.name, item.price, item.quantity
}
// r.subtotal, r.tax, r.tip, r.total
```

### C (for Swift/Kotlin FFI)

```c
#include "receipt_parser_c.h"

receipt_c_t r = receipt_parse(ocr_text);
// r.items[i].name, r.items[i].price, r.items[i].quantity
// r.subtotal, r.tax, r.tip, r.total, r.item_count
```

## Build

```bash
cmake -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Limitations

- Assumes equal split when quantity is present (price is total, not unit price)
- Does not handle prices on a separate line from item names
- Does not handle multi-currency receipts

These can be added as the need arises.
