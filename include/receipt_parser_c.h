#pragma once

// C API — for Swift/Kotlin FFI when bridging into EasyOut mobile app.

#ifdef __cplusplus
extern "C" {
#endif

#define RECEIPT_MAX_ITEMS 64
#define RECEIPT_NAME_MAX  256

typedef struct {
    char   name[RECEIPT_NAME_MAX];
    double price;
    int    quantity;
} receipt_item_c_t;

typedef struct {
    receipt_item_c_t items[RECEIPT_MAX_ITEMS];
    int    item_count;
    double subtotal;
    double tax;
    double tip;
    double total;
} receipt_c_t;

receipt_c_t receipt_parse(const char* ocr_text);

#ifdef __cplusplus
}
#endif
