#include "receipt_parser_c.h"
#include "receipt_parser.h"

#include <algorithm>
#include <cstring>

extern "C" {

receipt_c_t receipt_parse(const char* ocr_text) {
    receipt_c_t result = {};
    if (!ocr_text) return result;

    auto r = receipt_parser::parse(ocr_text);

    result.subtotal   = r.subtotal;
    result.tax        = r.tax;
    result.tip        = r.tip;
    result.total      = r.total;
    result.item_count = static_cast<int>(
        std::min(r.items.size(), static_cast<size_t>(RECEIPT_MAX_ITEMS)));

    for (int i = 0; i < result.item_count; ++i) {
        std::strncpy(result.items[i].name, r.items[i].name.c_str(), RECEIPT_NAME_MAX - 1);
        result.items[i].name[RECEIPT_NAME_MAX - 1] = '\0';
        result.items[i].price    = r.items[i].price;
        result.items[i].quantity = r.items[i].quantity;
    }

    return result;
}

} // extern "C"
