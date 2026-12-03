#pragma once
// Per-chip Wi-Fi MAC register table.
// ESP32 values are the reverse engineered ones this project always used.
// ESP32-S3 / ESP32-C3 values come from blob MMIO scans; see notes per register.
#include <stdint.h>
#include "sdkconfig.h"
#include "hardware.h"

#if CONFIG_IDF_TARGET_ESP32
#define WIFI_MAC_BASE 0x3ff73000
#elif CONFIG_IDF_TARGET_ESP32S3 || CONFIG_IDF_TARGET_ESP32C3
#define WIFI_MAC_BASE 0x60033000
#else
#error "No Wi-Fi MAC register table for this target"
#endif

#define MAC_REG(offset) _MMIO_DWORD(WIFI_MAC_BASE + (offset))

// Same offsets on ESP32, S3 and C3
#define WIFI_BSSID_FILTER_ADDR_SLOT_0 _MMIO_ADDR(WIFI_MAC_BASE + 0x000)
#define WIFI_MAC_ADDR_SLOT_0 (WIFI_MAC_BASE + 0x040)
#define WIFI_MAC_ADDR_ACK_ENABLE_SLOT_0 (WIFI_MAC_BASE + 0x064)
#define WIFI_MAC_BITMASK_084 MAC_REG(0x084)
#define WIFI_BASE_RX_DSCR MAC_REG(0x088)
#define WIFI_NEXT_RX_DSCR MAC_REG(0x08c)
#define WIFI_LAST_RX_DSCR MAC_REG(0x090)
#define WIFI_RX_POLICY_SLOT_0 (WIFI_MAC_BASE + 0x0d8)

#if CONFIG_IDF_TARGET_ESP32
// RX list pointer value meaning "end of list"
#define WIFI_RX_DSCR_END 0x3ff00000

#define WIFI_DMA_INT_STATUS MAC_REG(0xc48)
#define WIFI_DMA_INT_CLR MAC_REG(0xc4c)

#define MAC_CTRL_REG MAC_REG(0xcb8)

#define WIFI_TXQ_GET_STATE_COMPLETE MAC_REG(0xcc8)
#define WIFI_TXQ_CLR_STATE_COMPLETE MAC_REG(0xcc4)

// there are 5 TX slots
// format: _BASE addresses are the base addresses
//         _OS amounts is the amount of 4-byte words in the offset between slots
// So for example, if the MAC_TX_PLCP0 for slot 0 is at 0x3ff73d20
// then the MAC_TX_PLCP0 for slot 1 will be at 0x3ff73d20 - 2 * 4 = 0x3ff73d18
#define MAC_TX_PLCP0_BASE _MMIO_ADDR(WIFI_MAC_BASE + 0xd20)
#define MAC_TX_PLCP0_OS (-2)
#define WIFI_TX_CONFIG_BASE _MMIO_ADDR(WIFI_MAC_BASE + 0xd1c)
#define WIFI_TX_CONFIG_OS (-2)
#define MAC_TX_PLCP1_BASE _MMIO_ADDR(WIFI_MAC_BASE + 0x1258)
#define MAC_TX_PLCP1_OS (-0xf)
#define MAC_TX_PLCP2_BASE _MMIO_ADDR(WIFI_MAC_BASE + 0x125c)
#define MAC_TX_PLCP2_OS (-0xf)
#define MAC_TX_DURATION_BASE _MMIO_ADDR(WIFI_MAC_BASE + 0x1268)
#define MAC_TX_DURATION_OS (-0xf)
#define MAC_TX_HT_SIG_BASE _MMIO_ADDR(WIFI_MAC_BASE + 0x1260)
#define MAC_TX_HT_SIG_OS (-0xf)
#define MAC_TX_HT_UNKNOWN_BASE _MMIO_ADDR(WIFI_MAC_BASE + 0x1264)
#define MAC_TX_HT_UNKNOWN_OS (-0xf)

#else // ESP32-S3 / ESP32-C3
// shortcut: assumed same as ESP32 (DRAM top-of-window), unverified; confirm when RX recycling is exercised
#define WIFI_RX_DSCR_END 0x3ff00000

// hal_mac_interrupt_get_event reads +0xc3c (masked), clear is +0xc40; raw +0xc38, enable +0xc34
#define WIFI_DMA_INT_STATUS MAC_REG(0xc3c)
#define WIFI_DMA_INT_CLR MAC_REG(0xc40)

// No MAC_CTRL_REG: the ESP32 +0xcb8 MAC reset equivalent is not identified
// (+0xc00 bit4 only resets the RX list); the blob ic_mac_init/ic_mac_deinit are used instead.

// hal_mac_get_txq_state / hal_mac_clr_txq_state; completion bits are 23:16
#define WIFI_TXQ_GET_STATE_COMPLETE MAC_REG(0xca8)
#define WIFI_TXQ_CLR_STATE_COMPLETE MAC_REG(0xca4)

// Two words per TX slot, ascending by 8 bytes; trigger is bit21 of the 2nd word.
// PLCP1/PLCP2/duration/HT-SIG page not identified yet.
#define MAC_TX_PLCP0_BASE _MMIO_ADDR(WIFI_MAC_BASE + 0xcd0)
#define MAC_TX_PLCP0_OS 2
#define WIFI_TX_CONFIG_BASE _MMIO_ADDR(WIFI_MAC_BASE + 0xccc)
#define WIFI_TX_CONFIG_OS 2
#endif
