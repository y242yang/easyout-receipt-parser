#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include "receipt_parser.h"
#include "receipt_parser_c.h"

using namespace receipt_parser;
using Catch::Matchers::WithinAbs;

static constexpr double EPS = 0.005; // half a cent tolerance

// ── Simple receipts ───────────────────────────────────────────────────────────

TEST_CASE("Simple receipt with all fields", "[parse]") {
    const std::string text = R"(
Burger         12.00
Fries           4.00
Soda            3.00
Subtotal       19.00
Tax             1.52
Total          20.52
)";
    auto r = parse(text);
    REQUIRE(r.items.size() == 3);
    REQUIRE(r.items[0].name == "Burger");
    REQUIRE_THAT(r.items[0].price, WithinAbs(12.00, EPS));
    REQUIRE(r.items[1].name == "Fries");
    REQUIRE(r.items[2].name == "Soda");
    REQUIRE_THAT(r.subtotal, WithinAbs(19.00, EPS));
    REQUIRE_THAT(r.tax,      WithinAbs(1.52,  EPS));
    REQUIRE_THAT(r.total,    WithinAbs(20.52, EPS));
}

TEST_CASE("Receipt with tip", "[parse]") {
    const std::string text = R"(
Pizza          18.00
Salad           8.00
Subtotal       26.00
Tax             2.08
Tip             5.00
Total          33.08
)";
    auto r = parse(text);
    REQUIRE(r.items.size() == 2);
    REQUIRE_THAT(r.tip,   WithinAbs(5.00,  EPS));
    REQUIRE_THAT(r.total, WithinAbs(33.08, EPS));
}

TEST_CASE("Dollar signs in receipt", "[parse]") {
    const std::string text = R"(
Pasta          $14.99
Wine            $9.00
Subtotal       $23.99
Tax             $1.92
Total          $25.91
)";
    auto r = parse(text);
    REQUIRE(r.items.size() == 2);
    REQUIRE_THAT(r.items[0].price, WithinAbs(14.99, EPS));
    REQUIRE_THAT(r.subtotal,       WithinAbs(23.99, EPS));
    REQUIRE_THAT(r.total,          WithinAbs(25.91, EPS));
}

// ── Keyword variations ────────────────────────────────────────────────────────

TEST_CASE("Uppercase keywords", "[parse]") {
    const std::string text = R"(
Coffee          4.50
Croissant       3.50
SUBTOTAL        8.00
TAX             0.64
TOTAL           8.64
)";
    auto r = parse(text);
    REQUIRE_THAT(r.subtotal, WithinAbs(8.00, EPS));
    REQUIRE_THAT(r.tax,      WithinAbs(0.64, EPS));
    REQUIRE_THAT(r.total,    WithinAbs(8.64, EPS));
}

TEST_CASE("'Amount due' treated as total", "[parse]") {
    const std::string text = R"(
Latte           5.50
Tax             0.44
Amount Due      5.94
)";
    auto r = parse(text);
    REQUIRE_THAT(r.total, WithinAbs(5.94, EPS));
}

TEST_CASE("Gratuity keyword treated as tip", "[parse]") {
    const std::string text = R"(
Steak          45.00
Subtotal       45.00
Tax             3.60
Gratuity        9.00
Total          57.60
)";
    auto r = parse(text);
    REQUIRE_THAT(r.tip, WithinAbs(9.00, EPS));
}

// ── Subtotal inference ────────────────────────────────────────────────────────

TEST_CASE("Subtotal inferred when missing", "[parse]") {
    const std::string text = R"(
Ramen          14.00
Gyoza           7.00
Tax             1.68
Total          22.68
)";
    auto r = parse(text);
    REQUIRE_THAT(r.subtotal, WithinAbs(21.00, EPS)); // inferred from items
    REQUIRE_THAT(r.tax,      WithinAbs(1.68,  EPS));
    REQUIRE_THAT(r.total,    WithinAbs(22.68, EPS));
}

// ── Quantities ────────────────────────────────────────────────────────────────

TEST_CASE("Quantity prefix 'Nx' is parsed", "[parse]") {
    const std::string text = R"(
2x Burger      24.00
Fries           4.00
Subtotal       28.00
Tax             2.24
Total          30.24
)";
    auto r = parse(text);
    REQUIRE(r.items[0].quantity == 2);
    REQUIRE(r.items[0].name == "Burger");
    REQUIRE_THAT(r.items[0].price, WithinAbs(24.00, EPS));
    REQUIRE(r.items[1].quantity == 1);
}

TEST_CASE("Quantity prefix '3@' is parsed", "[parse]") {
    const std::string text = R"(
3@ Taco        12.00
Subtotal       12.00
Total          12.00
)";
    auto r = parse(text);
    REQUIRE(r.items[0].quantity == 3);
    REQUIRE(r.items[0].name == "Taco");
}

// ── Noisy receipts ────────────────────────────────────────────────────────────

TEST_CASE("Header and footer lines are ignored", "[parse]") {
    const std::string text = R"(
THE BURGER JOINT
123 Main St, San Francisco CA
Table 5   Server: Alex
--------------------------------
Cheeseburger   13.00
Onion Rings     5.00
Diet Coke       3.00
--------------------------------
Subtotal       21.00
Tax             1.68
Total          22.68
--------------------------------
Thank you! Visit us again.
)";
    auto r = parse(text);
    REQUIRE(r.items.size() == 3);
    REQUIRE_THAT(r.subtotal, WithinAbs(21.00, EPS));
    REQUIRE_THAT(r.total,    WithinAbs(22.68, EPS));
}

TEST_CASE("Empty input returns empty receipt", "[parse]") {
    auto r = parse("");
    REQUIRE(r.items.empty());
    REQUIRE_THAT(r.subtotal, WithinAbs(0.0, EPS));
    REQUIRE_THAT(r.total,    WithinAbs(0.0, EPS));
}

TEST_CASE("Lines without prices are skipped", "[parse]") {
    const std::string text = R"(
Welcome to Cafe Lune
Order #4821
Matcha Latte    6.50
Tax             0.52
Total           7.02
)";
    auto r = parse(text);
    REQUIRE(r.items.size() == 1);
    REQUIRE(r.items[0].name == "Matcha Latte");
}

// ── C API ─────────────────────────────────────────────────────────────────────

TEST_CASE("C API returns correct values", "[c_api]") {
    const char* text =
        "Burger    12.00\n"
        "Fries      4.00\n"
        "Subtotal  16.00\n"
        "Tax        1.28\n"
        "Total     17.28\n";

    receipt_c_t r = receipt_parse(text);

    REQUIRE(r.item_count == 2);
    REQUIRE(std::string(r.items[0].name) == "Burger");
    REQUIRE_THAT(r.items[0].price, WithinAbs(12.00, EPS));
    REQUIRE_THAT(r.subtotal,       WithinAbs(16.00, EPS));
    REQUIRE_THAT(r.tax,            WithinAbs(1.28,  EPS));
    REQUIRE_THAT(r.total,          WithinAbs(17.28, EPS));
}

TEST_CASE("C API handles null input", "[c_api]") {
    receipt_c_t r = receipt_parse(nullptr);
    REQUIRE(r.item_count == 0);
    REQUIRE_THAT(r.total, WithinAbs(0.0, EPS));
}
