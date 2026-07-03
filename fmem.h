/**
 * @file fmem.h
 * @brief POSIX-like I/O library to stream into memory (Hardware-Agnostic)
 *
 * A library to stream into a memory, using POSIX-like file functions.
 * The design is hardware-agnostic, requiring an external adaptation layer
 * for hardware interaction.
 *
 * **Conventions:**
 * C89, Linux kernel style, MISRA, rule of 10, No hardware specific code,
 * only generic C and some binding layer. Be extra specific about types.
 *
 * Naming Convention Standard:
 * Use scientific units with short qualifier prefixes where possible:
 * Pattern: [property_description]_[qualifier][scale][unit]_[offset]_[type]
 * Examples:
 * - timer_r10ms_u8        (Resolution: 10ms/bit, Type: uint8_t)
 * - power_r150w           (Resolution: 150W/bit or 0.15kwt/bit)
 * - soc_r0p1pct_u16       (Resolution: 0.1%/bit, Type: uint16_t)
 * - carbon_q5mol_u32      (Quantity:   5mol/unit, Type: uint32_t)
 * - speed_r0p5kmh_offn500 (Resolution: 0.5km/h, Offset: -500)
 * - prescaler_r1div7      (Resolution: 1/7 or 0,142857...)
 *
 * ```LICENSE
 * Copyright (c) 2025 furdog <https://github.com/furdog>
 *
 * SPDX-License-Identifier: 0BSD
 * ```
 *
 * Be free, be wise and take care of yourself!
 * With best wishes and respect, furdog
 */

#include <assert.h>
#include <stdint.h>
#include <stdio.h>

#ifndef FMEM_LOG
#define FMEM_LOG (void)
#endif

/* RFC1071 Used to calculate checksums in real time.
   It's planned to be a part of any fmem buffer. */
uint16_t fmem_csum_region(const uint8_t *src, const uint32_t len)
{
	uint32_t i;

	/* Compute Internet Checksum for "count" bytes
	 *         beginning at location "addr". */
	register uint32_t sum = 0u;

	FMEM_LOG("\"Normal\"\n Order\n");

	for (i = 0; i < (len - 1); i+=2) {
		const uint16_t word = ((uint16_t)src[i] << 8u) |
				       (uint16_t)src[i + 1u];

		FMEM_LOG("%04x\n", word);

		sum += word;
	}

	/*  Add left-over byte, if any */
	if (i < len) {
		sum += src[i];
	}

	/*  Fold 32-bit sum to 16 bits */
	while ((sum >> 16u) > 0u) {
		sum = (sum & 0xFFFFu) + (sum >> 16u);
	}

	FMEM_LOG("-----\n%04x\n\n", (uint16_t)sum);

	return ~sum;
}

void fmem_test_csum_region(void)
{
	uint8_t buf[] = {0x00, 0x01, 0xf2, 0x03, 0xf4,
			 0xf5, 0xf6, 0xf7, 0x00, 0x00};

	/*uint8_t buf[] = {
	    0x13, 0x37, 0xC0, 0xDE,
	    0x15, 0x4A, 0xD0, 0x6E
	};*/

	uint16_t complement = fmem_csum_region(buf, 8u);
	buf[8]		    = (complement >> 8u) & 0xFFu;
	buf[9]		    = (complement >> 0u) & 0xFFu;

	/* 0, or 1's complement: ~FFFF */
	assert(fmem_csum_region(buf, 10u) == 0u);
}