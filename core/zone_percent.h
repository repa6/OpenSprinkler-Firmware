#ifndef ZONE_PERCENT_H
#define ZONE_PERCENT_H

#include <stdint.h>

// RTurnquist: per-zone watering percentage, taken from a prefix of the station name.
// The prefix is "(N)" or "<N>" at the very start of the name, where N is a whole number
// of 1 to 3 digits, e.g. "(80) Front lawn 12.5" or "<150> Shrubs". Leading spaces are
// allowed; the closing bracket must match the opening one. N may be 0 (zone skipped)
// up to ZONE_PERCENT_MAX. Anything else (no prefix, decimals, signs, mismatched
// brackets, values above the maximum) means 100%, so a typo never changes run times.
// The flow setpoint parser reads the last five characters of the name, so both can
// coexist: "(80) Front lawn 12.5".
#define ZONE_PERCENT_DEFAULT 100
#define ZONE_PERCENT_MAX     250 // same ceiling as the global watering level

inline uint8_t zone_percent_from_name(const char *name) {
	if (!name) return ZONE_PERCENT_DEFAULT;
	while (*name == ' ') name++;
	char close;
	if (*name == '(') close = ')';
	else if (*name == '<') close = '>';
	else return ZONE_PERCENT_DEFAULT;
	name++;
	unsigned int value = 0;
	uint8_t digits = 0;
	while (*name >= '0' && *name <= '9') {
		if (++digits > 3) return ZONE_PERCENT_DEFAULT;
		value = value * 10 + (unsigned int)(*name - '0');
		name++;
	}
	if (!digits || *name != close || value > ZONE_PERCENT_MAX) return ZONE_PERCENT_DEFAULT;
	return (uint8_t)value;
}

#endif
