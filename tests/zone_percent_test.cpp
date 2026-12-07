#include "core/zone_percent.h"

#include <cstdio>

static int failures = 0;

static void expect(const char *name, unsigned expected) {
	const unsigned got = zone_percent_from_name(name);
	if (got != expected) {
		std::printf("FAIL: \"%s\" -> %u, expected %u\n", name ? name : "(null)", got, expected);
		failures++;
	}
}

int main() {
	expect("(90) Front lawn 12.5", 90);
	expect("<90> Front lawn 12.5", 90);
	expect("(100) Zone", 100);
	expect("(50)Zone", 50);
	expect("(150) Shrubs", 150);
	expect("<250> Max", 250);
	expect("(0) Off", 0);
	expect("  (80) Leading spaces", 80);
	expect("(080) Leading zero", 80);
	// no prefix or malformed prefix -> 100%
	expect("Front lawn 12.5", 100);
	expect("", 100);
	expect(nullptr, 100);
	expect("(90> Mismatched", 100);
	expect("<90) Mismatched", 100);
	expect("(9.5) Decimal", 100);
	expect("(-10) Negative", 100);
	expect("(+10) Sign", 100);
	expect("() Empty", 100);
	expect("(251) Too high", 100);
	expect("(1000) Too many digits", 100);
	expect("(90 Unclosed", 100);
	expect("Zone (90)", 100);
	expect("[90] Square", 100);
	if (failures) return 1;
	std::printf("zone_percent_test: OK\n");
	return 0;
}
