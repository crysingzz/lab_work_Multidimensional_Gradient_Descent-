/* Bounded formatting for the two Eco console demonstrations. */
#ifndef ECO_DEMO_TEXT_H
#define ECO_DEMO_TEXT_H
#include "IEcoBase1.h"
#define DEMO_TEXT_CAPACITY 8192
typedef struct DemoText {
    char_t data[DEMO_TEXT_CAPACITY];
    uint32_t length;
    bool_t failed;
} DemoText;

static void AppendChar(DemoText* pText, char_t value) {
    if (pText->length + 1 >= DEMO_TEXT_CAPACITY) {
        pText->failed = 1;
        return;
    }
    pText->data[pText->length] = value;
    ++pText->length;
}

static void AppendText(DemoText* pText, const char_t* value) {
    uint32_t index;
    for (index = 0; value[index] != 0; ++index) {
        AppendChar(pText, value[index]);
    }
}

static void AppendUnsigned(DemoText* pText, uint32_t value) {
    char_t reversed[10];
    uint32_t count;
    count = 0;
    do {
        reversed[count] = (char_t)('0' + value % 10);
        value /= 10;
        ++count;
    } while (value != 0);
    while (count != 0) {
        --count;
        AppendChar(pText, reversed[count]);
    }
}

/* The fixed examples stay in a small range; six decimals are for display only. */
static void AppendFixed6(DemoText* pText, double_t value) {
    uint32_t scaled;
    uint32_t fraction;
    uint32_t divisor;
    if (value < 0.0) {
        AppendChar(pText, '-');
        value = -value;
    }
    if (value > 4000.0) {
        pText->failed = 1;
        return;
    }
    scaled = (uint32_t)(value * 1000000.0 + 0.5);
    AppendUnsigned(pText, scaled / 1000000);
    AppendChar(pText, '.');
    fraction = scaled % 1000000;
    divisor = 100000;
    while (divisor != 0) {
        AppendChar(pText, (char_t)('0' + fraction / divisor));
        fraction %= divisor;
        divisor /= 10;
    }
}

#endif
